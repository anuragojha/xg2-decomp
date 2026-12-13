"""xyzorder.py FILE: find runs of 2-3 consecutive statements that differ only in the vector component (.x/.y/.z,
[0]/[1]/[2]) and try every order of each run (greedy, one run at a time). Earlier statement-order searches left
some runs in z,y,x order; 80132C60 went 23 -> 19 just by restoring 'pos.x/.y/.z += u.* * 120.0f' to x,y,z.
Only reorders statements that do not read what the others in the run write (checked textually).
Writes FILE back on improvement. Metric VT_TOOL (default tools/adiff.py)."""
import itertools, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpxyz%d.c" % os.getpid()


def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, CC_TAG="_xyz%d" % os.getpid()))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


COMP = re.compile(r"\.([xyz])\b|\[([012])\]")


def key(line):
    """line with every component replaced by a placeholder, plus the list of components used"""
    comps = [m.group(1) or "xyz"[int(m.group(2))] for m in COMP.finditer(line)]
    norm = COMP.sub(lambda m: ".#" if m.group(1) else "[#]", line)
    return norm, comps


def lhs(line):
    m = re.match(r"^\s*([^=;]+?)\s*(?:[-+*/]?=)(?!=)", line)
    return m.group(1).strip() if m else None


def runs(L):
    i = 0
    while i < len(L):
        n0, c0 = key(L[i])
        if not c0 or not L[i].strip().endswith(";") or len(set(c0)) != 1:
            i += 1
            continue
        j = i + 1
        while j < len(L) and j - i < 3:
            n, c = key(L[j])
            if n != n0 or not c or len(set(c)) != 1 or c[0] in [key(L[k])[1][0] for k in range(i, j)]:
                break
            j += 1
        if j - i >= 2:
            block = L[i:j]
            targets = [lhs(x) for x in block]
            # a statement must not read another statement's target
            ok = all(t and not any(re.search(r"(?<![\w.>])%s(?!\w)" % re.escape(t), b.split("=", 1)[1])
                                   for b in block) for t in targets)
            if ok:
                yield i, j
        i = j if j > i + 1 else i + 1


L = open(path, encoding="utf-8").read().split("\n")
base = sc("\n".join(L))
best = base
improved = True
while improved:
    improved = False
    for i, j in list(runs(L)):
        cur = L[i:j]
        for p in itertools.permutations(range(j - i)):
            if list(p) == list(range(j - i)):
                continue
            nl = L[:i] + [cur[k] for k in p] + L[j:]
            v = sc("\n".join(nl))
            if v < best:
                print("  lines %d-%d -> %s: %d -> %d" % (i + 1, j, p, best, v), flush=True)
                best, L, improved = v, nl, True
                break
        if improved:
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("%s: %d -> %d" % (f, base, best))
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
