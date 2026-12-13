"""protofix.py [FILE...]: fix callee prototypes in drafts whose RETURN TYPE disagrees with the matched
definition in src/ (800AD138 matched once `void func_800F3840(...)` became `s32 ...`: a void callee lets
GCC reuse v0 freely around the call, which shifts allocation far away). Only the return type is changed.
With no FILE: every tracked draft. Keeps a change only if adiff does not get worse; reports all."""
import glob, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
DEF = re.compile(r"^((?:static\s+)?[A-Za-z_][\w\s\*]*?)\s*\b(func_[0-9A-F]{8})\s*\(([^;{]*)\)\s*\{", re.M)
PROTO = re.compile(r"^([A-Za-z_][\w \*]*?)\s*\b(func_[0-9A-F]{8})\s*\(([^;{}]*)\)\s*;", re.M)

def norm(t):
    t = re.sub(r"\bstatic\b", "", t)
    return re.sub(r"\s+", " ", t.replace("*", " * ")).strip()

PARAMS = os.environ.get("PF_PARAMS") == "1"  # also take the definition's parameter list
real = {}
realp = {}
for f in glob.glob("src/**/*.c", recursive=True):
    s = open(f, encoding="utf-8", errors="ignore").read()
    for m in DEF.finditer(s):
        real[m.group(2)] = norm(m.group(1))
        realp[m.group(2)] = re.sub(r"\s+", " ", m.group(3)).strip()

def score(path, tag):
    env = dict(os.environ, CC_TAG="_pf%d_%d" % (os.getpid(), tag))
    r = subprocess.run([sys.executable, "tools/adiff.py", path], capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9

files = sys.argv[1:]
if not files:
    for f in glob.glob("drafts/**/*.c", recursive=True):
        rel = os.path.relpath(f, "drafts").replace("\\", "/")
        if os.path.exists("build/" + rel):
            files.append("build/" + rel)
for f in files:
    s = open(f, encoding="utf-8").read()
    fixes = []
    for m in PROTO.finditer(s):
        name = m.group(2)
        if name not in real:
            continue
        mine, want = norm(m.group(1)), real[name]
        if re.search(r"\btypedef\b", m.group(1)):
            continue
        if PARAMS:
            if re.sub(r"\s+", " ", m.group(3)).strip() != realp[name] and realp[name] not in ("", "void"):
                fixes.append((m, want))
        elif mine != want:
            fixes.append((m, want))
    if not fixes:
        continue
    base = score(f, 0)
    cur = s
    best = base
    for m, want in fixes:
        line = m.group(0)
        new = want.replace(" * ", " *").replace(" *", " *") + " " + line[line.index(m.group(2)):]
        new = re.sub(r"\* (func_)", r"*\1", new)
        if PARAMS:
            new = "%s %s(%s);" % (norm(m.group(1)).replace(" *", "*").replace("*", " *").replace("  ", " "), m.group(2), realp[m.group(2)])
            new = re.sub(r"\* (func_)", r"*\1", new)
        if line not in cur:
            continue
        t = cur.replace(line, new, 1)
        tmp = f[:-2] + "__tmpp%d.c" % os.getpid()
        open(tmp, "w", encoding="utf-8", newline="\n").write(t)
        v = score(tmp, 1)
        os.remove(tmp)
        print(f"{f}: {m.group(2)} '{norm(m.group(1))}' -> '{want}': {best} -> {v}", flush=True)
        if v <= best:
            cur, best = t, v
    if cur != s:
        open(f, "w", encoding="utf-8", newline="\n").write(cur)
    print(f"{f}: {base} -> {best}")
