"""adjswap.py FILE: greedy adjacent swaps of independent statement groups inside runs of simple assignments
(same grouping/independence rules as permsearch.py, but works on runs of any length)."""
import os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SP = os.path.dirname(os.path.abspath(__file__))  # tools/ (needs permsearch.py beside it)
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiffn.py")
path = os.path.join(ROOT, f)
shutil.copy(path, path + ".as_orig")
ns = {"__file__": os.path.join(os.path.dirname(os.path.abspath(__file__)), "permsearch.py"), "__name__": "permsearch_lib"}
src = open(os.path.join(SP, "permsearch.py"), encoding="utf-8").read()
code = src.split("best = score(lines)")[0]
code = code.replace("f = sys.argv[1]\nmaxg = int(sys.argv[2]) if len(sys.argv) > 2 else 5", "f = %r\nmaxg = 99" % f)
code = code.replace('shutil.copy(path, path + ".ps_orig")', "")
code = code.replace('tmp = base + "__tmpp%d" % os.getpid() + ext', 'tmp = base + "__tmpa%d" % os.getpid() + ext')
exec(code, ns)
lines = ns["lines"]
score, runs, groups, independent = ns["score"], ns["runs"], ns["groups"], ns["independent"]


def indep2(ls, g1, g2):
    return independent(ls, [g1, g2])


best = score(lines)
print("base", best, flush=True)
improved = True
while improved:
    improved = False
    for (i, j) in runs(lines):
        gs = groups(lines, i, j)
        if len(gs) < 2:
            continue
        for k in range(len(gs) - 1):
            if not indep2(lines, gs[k], gs[k + 1]):
                continue
            order = list(range(len(gs)))
            order[k], order[k + 1] = order[k + 1], order[k]
            ls = lines[:i] + [lines[x] for p in order for x in gs[p]] + lines[j:]
            s = score(ls)
            if s < best:
                best, lines, improved = s, ls, True
                open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
                print(best, "run@%d swap %d" % (i + 1, k), flush=True)
                break
        if improved:
            break
try:
    os.remove(os.path.join(ROOT, ns["tmp"]))
except OSError:
    pass
print("final", best)
