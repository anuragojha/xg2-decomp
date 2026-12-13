"""tripperm.py FILE BASE OP INDENT : exhaustive permutation of the 6 triplets BASE[i].{x,y,z} OP d{x,y,z}; applies best."""
import itertools, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f, base, op, ind = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
tool = os.environ.get("VT_TOOL", "tools/adiffn.py")
path = os.path.join(ROOT, f)
src = open(path, encoding="utf-8").read()
def trip(i):
    return "".join(" " * ind + "%s[%d].%s %s d%s;\n" % (base, i, c, op, c) for c in "xyz")
import re as _re
# find current order
pat = "".join(" " * ind + _re.escape(base) + r"\[(\d)\]\.x " + _re.escape(op) + r" dx;\n" + " " * ind + _re.escape(base) + r"\[\%d\]\.y " % (_ + 1) + r"" + _re.escape(op) + r" dy;\n" + " " * ind + _re.escape(base) + r"\[\%d\]\.z " % (_ + 1) + r"" + _re.escape(op) + r" dz;\n" for _ in range(6))
m = _re.search(pat, src)
assert m, "block not found"
cur = tuple(int(g) for g in m.groups())
old = m.group(0)
tmp = os.path.splitext(f)[0] + "__tmpt%d.c" % os.getpid()
def score(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    mm = re.findall(r"aligned diff count: (\d+)", r.stdout + r.stderr)
    return int(mm[-1]) if mm else 99999
best = score(src); bp = cur
print("base", best, cur, flush=True)
for perm in itertools.permutations(range(6)):
    if perm == cur:
        continue
    s = score(src.replace(old, "".join(trip(i) for i in perm)))
    if s < best:
        best, bp = s, perm
        print(best, perm, flush=True)
if bp != cur:
    open(path, "w", encoding="utf-8", newline="\n").write(src.replace(old, "".join(trip(i) for i in bp)))
os.remove(os.path.join(ROOT, tmp))
print("final", best, bp)
