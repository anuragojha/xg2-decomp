"""beam2.py FILE: depth-2 beam search over the single edits of EVERY value-preserving rewrite family:
pairsearch (commute / operand swap / comparison flip / slide / adjacent swap / declaration swap), sinkstmt,
retshape, ternif, loopform, elseret, mergevar. Scores all singles, keeps the best B2_K (default 12) within
base+B2_SLACK (default 10), regenerates all singles on each of those and scores them too; takes the best strict
improvement and repeats. Meant for near-misses (cost ~ K x singles compiles per round).
Metric VT_TOOL (default tools/adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
K = int(os.environ.get("B2_K", "12"))
SLACK = int(os.environ.get("B2_SLACK", "10"))
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpb2%d.c" % os.getpid()
cache = {}


def score(ls):
    key = "\n".join(ls)
    if key in cache:
        return cache[key]
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(key)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    cache[key] = int(m.group(1)) if m else 99999
    return cache[key]


def load(name):
    src = open(os.path.join(ROOT, "tools", name), encoding="utf-8").read()
    head = src.split("\nL = open(path")[0]
    ns = {"__file__": os.path.join(ROOT, "tools", name), "__name__": "beam2_" + name}
    old = sys.argv
    sys.argv = [name, f]
    try:
        exec(compile(head, name, "exec"), ns)
    finally:
        sys.argv = old
    return ns


PS = load("pairsearch.py")
SK = load("sinkstmt.py")
RS = load("retshape.py")
TE = load("ternif.py")
LF = load("loopform.py")
ER = load("elseret.py")
MV = load("mergevar.py")


def singles(ls):
    out = []
    for e in PS["edits_commute"](ls) + PS["edits_gencommute"](ls) + PS["edits_slide"](ls) + PS["edits_adjswap"](ls) + PS["edits_decl"](ls):
        t = PS["apply"](ls, e)
        if t is not None:
            out.append(("ps", t))
    for ns in (SK, TE, LF, ER):
        try:
            for tag, t in ns["variants"](ls):
                out.append((tag, t))
        except Exception:
            pass
    try:
        for s in RS["sites"](ls):
            out.append(("rs", RS["apply"](ls, (s,))))
    except Exception:
        pass
    try:
        for c in MV["candidates"](ls):
            out.append(("mv", MV["apply"](ls, [c])))
    except Exception:
        pass
    seen, uniq = set(), []
    for tag, t in out:
        k = "\n".join(t)
        if k not in seen and t != ls:
            seen.add(k)
            uniq.append((tag, t))
    return uniq


L = open(path, encoding="utf-8").read().split("\n")
best = score(L)
print("base", best, flush=True)
while best > 0:
    s1 = [(score(t), tag, t) for tag, t in singles(L)]
    s1.sort(key=lambda x: x[0])
    cand = s1[0] if s1 and s1[0][0] < best else None
    keep = [x for x in s1 if x[0] <= best + SLACK][:K]
    print("singles %d keep %d best-single %s" % (len(s1), len(keep), s1[0][0] if s1 else "-"), flush=True)
    for sc1, tag1, t1 in keep:
        for tag2, t2 in singles(t1):
            s = score(t2)
            if s < best and (cand is None or s < cand[0]):
                cand = (s, tag1 + "+" + tag2, t2)
                print("pair", s, tag1, tag2, flush=True)
        if cand and cand[0] == 0:
            break
    if not cand:
        break
    best, L = cand[0], cand[2]
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
    print("->", best, cand[1], flush=True)
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
