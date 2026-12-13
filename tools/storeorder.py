"""storeorder.py FILE: reorder runs of simple assignments to follow the target's store order.
For every run (permsearch.py rules) it finds which store(s) each statement group emits (compile
with that group removed, diff the store multiset), looks up where those stores first appear in the
target, and tries the groups sorted by that position. Keeps the change when the metric improves.
Found by hand on 8013FC48 (24 -> 0) and 800FC410. VT_TOOL selects the metric (default adiff.py)."""
import os, re, shutil, subprocess, sys
from collections import Counter
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SP = os.path.dirname(os.path.abspath(__file__))
f = sys.argv[1]
os.environ.setdefault("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
shutil.copy(path, path + ".so_orig")
ns = {"__file__": os.path.join(SP, "permsearch.py"), "__name__": "permsearch_lib"}
src = open(os.path.join(SP, "permsearch.py"), encoding="utf-8").read()
code = src.split("best = score(lines)")[0]
code = code.replace("f = sys.argv[1]\nmaxg = int(sys.argv[2]) if len(sys.argv) > 2 else 5", "f = %r\nmaxg = 99" % f)
code = code.replace('shutil.copy(path, path + ".ps_orig")', "")
code = code.replace('tmp = base + "__tmpp%d" % os.getpid() + ext', 'tmp = base + "__tmpo%d" % os.getpid() + ext')
exec(code, ns)
lines = ns["lines"]
score, runs, groups, independent, tmp = ns["score"], ns["runs"], ns["groups"], ns["independent"], ns["tmp"]
STORE = re.compile(r"^(sw|sh|sb|swc1|sdc1)\s+\$\w+,\s*(-?\d+)\(\$(\w+)\)")


def cols(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, "tools/cc.py", tmp, "--diff"], cwd=ROOT, capture_output=True, text=True)
    T, M = [], []
    for ln in r.stdout.splitlines():
        m = re.match(r"([0-9A-F]{8}) (.{40}) ([ |]) ?(.*)$", ln)
        if m:
            T.append(m.group(2).strip()); M.append(m.group(4).strip())
    return T, M


def stores(L):
    out = []
    for x in L:
        m = STORE.match(x)
        if m and m.group(3) != "sp":
            out.append((m.group(1), int(m.group(2))))
    return out


best = score(lines)
print("base", best, flush=True)
T0, M0 = cols(lines)
tseq = stores(T0)
changed = True
while changed and best > 0:
    changed = False
    for (i, j) in runs(lines):
        gs = groups(lines, i, j)
        if len(gs) < 3:
            continue
        dep = {(a, b) for a in range(len(gs)) for b in range(a + 1, len(gs)) if not independent(lines, [gs[a], gs[b]])}
        base_m = Counter(stores(cols(lines)[1]))
        keys = []
        for g in gs:
            ls = lines[:g[0]] + lines[g[-1] + 1:]
            sig = base_m - Counter(stores(cols(ls)[1]))
            pos = [k for k, s in enumerate(tseq) if s in sig]
            keys.append(min(pos) if pos else None)
        if sum(k is not None for k in keys) < 2:
            continue
        last = -1
        filled = []
        for k in keys:
            last = k if k is not None else last + 0.5
            filled.append(last)
        order, left = [], list(range(len(gs)))
        while left:
            ready = [x for x in left if not any((a, x) in dep for a in left if a != x)]
            x = min(ready, key=lambda y: (filled[y], y))
            order.append(x); left.remove(x)
        if order == list(range(len(gs))):
            continue
        ls = lines[:i] + [lines[x] for p in order for x in gs[p]] + lines[j:]
        s = score(ls)
        print("  run@%d n=%d -> %d" % (i + 1, len(gs), s), flush=True)
        if s < best:
            best, lines, changed = s, ls, True
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
