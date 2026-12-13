"""externfix.py [FILE...]: compare each draft's `extern T D_XXXXXXXX;` declarations with how matched src/
files declare the same global (most common spelling), and try the src type when it differs (signedness,
width, pointer vs array). Keeps a change if adiff does not get worse. Twin of protofix.py."""
import collections, glob, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
ONE = re.compile(r"^extern\s+([A-Za-z_][\w ]*?)\s*(\**)\s*(D_[0-9A-F]{8})\s*(\[[^\]]*\])?\s*;", re.M)
BASIC = {"s8", "u8", "s16", "u16", "s32", "u32", "f32", "f64", "s64", "u64", "char", "int", "short", "float"}

seen = collections.defaultdict(collections.Counter)
for f in glob.glob("src/**/*.c", recursive=True):
    for m in ONE.finditer(open(f, encoding="utf-8", errors="ignore").read()):
        if m.group(1).strip() in BASIC:
            seen[m.group(3)][(m.group(1).strip(), m.group(2), m.group(4) or "")] += 1
want = {k: c.most_common(1)[0][0] for k, c in seen.items() if c.most_common(1)[0][1] >= 1}

def score(path, tag):
    env = dict(os.environ, CC_TAG="_xf%d_%d" % (os.getpid(), tag))
    r = subprocess.run([sys.executable, "tools/adiff.py", path], capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9

def split_multi(s):
    """turn `extern T a, b[], *c;` lines into one declaration per line so ONE can see them."""
    out = []
    for line in s.split("\n"):
        m = re.match(r"^extern\s+([A-Za-z_]\w*)\s+(.*,.*);\s*$", line)
        if m and "(" not in line and m.group(1) in BASIC:
            for part in m.group(2).split(","):
                out.append("extern %s %s;" % (m.group(1), part.strip()))
        else:
            out.append(line)
    return "\n".join(out)

files = sys.argv[1:]
if not files:
    for f in glob.glob("drafts/**/*.c", recursive=True):
        rel = os.path.relpath(f, "drafts").replace("\\", "/")
        if os.path.exists("build/" + rel):
            files.append("build/" + rel)
for f in files:
    s0 = open(f, encoding="utf-8").read()
    s = split_multi(s0)
    cands = []
    for m in ONE.finditer(s):
        name = m.group(3)
        if name not in want or m.group(1).strip() not in BASIC:
            continue
        mine = (m.group(1).strip(), m.group(2), m.group(4) or "")
        if mine != want[name]:
            cands.append((m.group(0), "extern %s %s%s%s;" % (want[name][0], want[name][1], name, want[name][2])))
    if not cands:
        continue
    base = score(f, 0)
    cur, best = s, base
    for old, new in cands:
        if old not in cur:
            continue
        t = cur.replace(old, new, 1)
        tmp = f[:-2] + "__tmpx%d.c" % os.getpid()
        open(tmp, "w", encoding="utf-8", newline="\n").write(t)
        v = score(tmp, 1)
        os.remove(tmp)
        print(f"{f}: {old} -> {new}: {best} -> {v}", flush=True)
        if v < best:
            cur, best = t, v
    if best < base:
        open(f, "w", encoding="utf-8", newline="\n").write(cur)
    print(f"{f}: {base} -> {best}")
