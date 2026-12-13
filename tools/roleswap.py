"""roleswap.py FILE: for each simple copy `a = b;` (both plain identifiers) and each m2c param copy
`T *a = b;`, swap the names a<->b in everything after the copy and score. 800A6F58: the target keeps
the PARAMETER in the first callee-saved register and the copy in a later one; the draft had the roles
reversed, which shows as `addu sX, a1` / `addu sY, sX` with X/Y swapped. Writes FILE back on improvement.
Metric VT_TOOL (default tools/adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpr%d.c" % os.getpid()

def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    env = dict(os.environ, CC_TAG="_rs%d" % os.getpid())
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9

s0 = open(path, encoding="utf-8").read()
base = sc(s0)
best, bs = base, s0
pat = re.compile(r"(?m)^([ \t]*(?:[A-Za-z_]\w*\s*\*+\s*)?)([A-Za-z_]\w*) = ([A-Za-z_]\w*);")
pat2 = re.compile(r"\{ ([A-Za-z_]\w*) \* ([A-Za-z_]\w*) = ([A-Za-z_]\w*);")
seen = set()
for m in list(pat.finditer(s0)) + list(pat2.finditer(s0)):
    if m.re is pat2:
        a, b = m.group(2), m.group(3)
    else:
        a, b = m.group(2), m.group(3)
    if a == b or (a, b) in seen or b in ("NULL",) or re.fullmatch(r"D_[0-9A-F]+|func_\w+", b):
        continue
    seen.add((a, b))
    head, body = s0[:m.end()], s0[m.end():]
    body2 = re.sub(r"\b(%s|%s)\b" % (re.escape(a), re.escape(b)), lambda x: b if x.group(1) == a else a, body)
    v = sc(head + body2)
    print(f"  {a}<->{b}: {v}", flush=True)
    if v < best:
        best, bs = v, head + body2
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print(f"{f}: {base} -> {best}")
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write(bs)
