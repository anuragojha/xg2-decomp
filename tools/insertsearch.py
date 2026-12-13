"""insertsearch.py FILE: hill-climb by moving one statement group to any other slot in its run of
simple assignments (same grouping/independence rules as permsearch.py). Stronger than adjswap.py's
adjacent swaps: a store that has to travel several slots past others (8013FC48 tail stores) is one move.
VT_TOOL selects the metric (default tools/adiffn.py; tools/adiff.py for the register-aware count)."""
import os, shutil, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SP = os.path.dirname(os.path.abspath(__file__))
f = sys.argv[1]
path = os.path.join(ROOT, f)
shutil.copy(path, path + ".is_orig")
ns = {"__file__": os.path.join(SP, "permsearch.py"), "__name__": "permsearch_lib"}
src = open(os.path.join(SP, "permsearch.py"), encoding="utf-8").read()
code = src.split("best = score(lines)")[0]
code = code.replace("f = sys.argv[1]\nmaxg = int(sys.argv[2]) if len(sys.argv) > 2 else 5", "f = %r\nmaxg = 99" % f)
code = code.replace('shutil.copy(path, path + ".ps_orig")', "")
code = code.replace('tmp = base + "__tmpp%d" % os.getpid() + ext', 'tmp = base + "__tmpi%d" % os.getpid() + ext')
exec(code, ns)
lines = ns["lines"]
score, runs, groups, independent = ns["score"], ns["runs"], ns["groups"], ns["independent"]

best = score(lines)
print("base", best, flush=True)
improved = True
while improved and best > 0:
    improved = False
    for (i, j) in runs(lines):
        gs = groups(lines, i, j)
        n = len(gs)
        if n < 3:
            continue
        cand = None
        for k in range(n):
            for m in range(n):
                if m == k or m == k + 1:
                    continue
                lo, hi = (m, k) if m < k else (k + 1, m)
                if not all(independent(lines, [gs[k], gs[x]]) for x in range(lo, hi)):
                    continue
                order = [x for x in range(n) if x != k]
                order.insert(m if m < k else m - 1, k)
                ls = lines[:i] + [lines[x] for p in order for x in gs[p]] + lines[j:]
                s = score(ls)
                if s < best and (cand is None or s < cand[0]):
                    cand = (s, ls, k, m)
        if cand:
            best, lines = cand[0], cand[1]
            improved = True
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
            print(best, "run@%d move %d -> %d" % (i + 1, cand[2], cand[3]), flush=True)
            break
try:
    os.remove(os.path.join(ROOT, ns["tmp"]))
except OSError:
    pass
print("final", best)
