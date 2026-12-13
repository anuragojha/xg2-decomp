"""layout64.py: check that the 64-bit PC build keeps the game's data layouts (docs/PORT_64BIT.md).

The 64-bit build keeps every pointer the game stores at 4 bytes (P32, include/common.h). A stored pointer
left unmarked makes its struct bigger in the 64-bit build. This compiles every game C file (matched code and
pinned drafts) twice, as the 32-bit and as the 64-bit PC build compiles it, with a probe that records the size
of every struct type the file declares (as communal symbols, read back with dumpbin), and lists every type
whose size differs. It also lists pointer globals (`extern T *D_...`) not marked P32, which no size shows.

usage: py tools/layout64.py [FILE ...]      (default: all game C files)
"""
import glob, os, re, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VS = r"C:\Program Files\Microsoft Visual Studio\18\Community"
OUT = os.path.join(ROOT, "port", "build64", "layout")
sys.path.insert(0, os.path.join(ROOT, "tools"))
from ptr_scan import strip, bodies  # noqa: E402

FLAGS = ["/nologo", "/c", "/TC", "/std:c17", "/w", "/bigobj", "/J", "/DTARGET_PC=1", "/DAVOID_UB=1",
         "/FI" + os.path.join(ROOT, "port", "include", "pc_compat.h"), "/FI" + os.path.join(ROOT, "include", "common.h"),
         "/I" + os.path.join(ROOT, "include")]


def game_files():
    drafts = sorted(glob.glob(os.path.join(ROOT, "port", "drafts", "*.c")))
    names = {os.path.basename(f) for f in drafts}
    src = [f for f in sorted(glob.glob(os.path.join(ROOT, "src", "*", "*.c")))  # as port/gen_sources.py
           if os.path.basename(f) not in names]
    return src + drafts


def type_names(path):
    """typedef names of the struct/union types a file declares"""
    s = strip(open(path, encoding="utf-8", errors="replace").read())
    out = []
    for a, b in bodies(s):
        if not re.search(r"\btypedef\s+(struct|union)\b[^;{}()]*$", s[max(0, a - 200):a - 1]):
            continue
        m = re.match(r"\s*([A-Za-z_]\w*)\s*[;,\[]", s[b + 1:])
        if m:
            out.append(m.group(1))
    return sorted(set(out))


def env_for(bits):
    bat = os.path.join(VS, "VC", "Auxiliary", "Build", "vcvars%d.bat" % bits)
    o = subprocess.run('"%s" >nul && set' % bat, shell=True, capture_output=True, text=True).stdout
    env = dict(l.split("=", 1) for l in o.splitlines() if "=" in l)
    for tool in ("cl", "dumpbin"):  # full paths: CreateProcess looks tools up in our PATH, not env's
        env["XG2_" + tool.upper()] = shutil.which(tool, path=env.get("PATH") or env.get("Path"))
    return env


def probe(path, names, d):
    key = os.path.relpath(path, ROOT).replace("\\", "_").replace("/", "_").replace(".", "_")
    p = os.path.join(d, key + ".c")
    with open(p, "w") as o:
        o.write('#include "%s"\n' % path.replace("\\", "/"))
        for n in names:
            o.write("char xg2lay_%s[sizeof(%s)];\n" % (n, n))
    return key, p


def sizes(env, obj):
    o = subprocess.run([env["XG2_DUMPBIN"], "/symbols", obj], capture_output=True, text=True, env=env).stdout
    return {m.group(2): int(m.group(1), 16)
            for m in re.finditer(r"\s([0-9A-F]{8}) UNDEF\s+notype\s+External\s+\|\s+_?xg2lay_(\w+)", o)}


def build(bits, probes, env):
    d = os.path.join(OUT, str(bits))
    os.makedirs(d, exist_ok=True)

    def one(kp):
        key, p = kp
        obj = os.path.join(d, key + ".obj")
        r = subprocess.run([env["XG2_CL"]] + FLAGS + [p, "/Fo" + obj], capture_output=True, text=True, env=env)
        if r.returncode:
            return key, None, (r.stdout + r.stderr).strip().splitlines()[-3:]
        return key, sizes(env, obj), None
    with ThreadPoolExecutor(max_workers=os.cpu_count()) as ex:
        return {k: (s, e) for k, s, e in ex.map(one, probes)}


def unmarked_globals(path):
    s = strip(open(path, encoding="utf-8", errors="replace").read())
    out = []
    for m in re.finditer(r"(?m)^\s*extern\b[^;(]*;", s):
        for g in re.finditer(r"\*\s*(?!P32\b)(D_[0-9A-Fa-f]{8}\w*)", m.group(0)):
            out.append(g.group(1))
    return out


def main():
    files = [os.path.abspath(f) for f in sys.argv[1:]] or game_files()
    d = os.path.join(OUT, "probes")
    os.makedirs(d, exist_ok=True)
    probes = [probe(f, type_names(f), d) for f in files]
    r32 = build(32, probes, env_for(32))
    r64 = build(64, probes, env_for(64))
    bad, fail = [], []
    for (key, _), f in zip(probes, files):
        (a, ea), (b, eb) = r32[key], r64[key]
        if a is None or b is None:
            fail.append((os.path.relpath(f, ROOT), ea or eb))
            continue
        diff = ["%s %d->%d" % (n, a[n], b.get(n, -1)) for n in sorted(a) if a[n] != b.get(n)]
        g = unmarked_globals(f)
        if diff or g:
            bad.append((os.path.relpath(f, ROOT), diff, g))
    for f, diff, g in bad:
        print("%s:%s%s" % (f, (" types " + ", ".join(diff)) if diff else "", (" globals " + ", ".join(g)) if g else ""))
    for f, e in fail:
        print("%s: did not compile: %s" % (f, " / ".join(e or [])))
    print("layout64: %d files, %d with a 64-bit layout difference or unmarked pointer global, %d did not compile"
          % (len(files), len(bad), len(fail)))
    return 1 if bad or fail else 0


if __name__ == "__main__":
    sys.exit(main())
