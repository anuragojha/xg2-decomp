"""retshape.py FILE: cross-jumping only merges blocks that END IN A JUMP, so `if (c) { A; return X; } return X;` and
`if (c) { A; } return X;` compile differently even though they are the same C (800C0C24: 21 -> 13). For every
site where a block's last statement `return X;` is directly followed (after its `}`) by the same `return X;`,
the inner return can go; for every block ending in a plain statement directly followed by `}` and `return X;`,
an inner `return X;` can be added. Tries every subset of up to RS_MAX (default 4) toggles (all of them first if
there are more), keeps the best strict improvement on VT_TOOL (default tools/adiff.py)."""
import itertools, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
MAXK = int(os.environ.get("RS_MAX", "4"))
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmprs%d.c" % os.getpid()


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def opener(ls, i):
    """line that opens the block closed by the `}` on line i."""
    d = 0
    for j in range(i, -1, -1):
        d += ls[j].count("}") - ls[j].count("{")
        if d <= 0:
            return ls[j]
    return ""


def sites(ls):
    out = []
    for i in range(1, len(ls) - 1):
        c = re.match(r"^(\s*)\}\s*$", ls[i])
        if not c:
            continue
        op = opener(ls, i).strip()
        if not re.match(r"^(\}\s*)?(if\b|else\b)", op):
            continue                                  # only if/else blocks: a loop body would change meaning
        ind = c.group(1)
        r = re.match(r"^%s(return\b[^;]*;)\s*$" % re.escape(ind), ls[i + 1])
        if not r:
            continue
        ret = r.group(1)
        prev = ls[i - 1]
        pin = re.match(r"^(\s*)", prev).group(1)
        if len(pin) <= len(ind):
            continue
        if prev.strip() == ret:
            out.append(("del", i - 1, prev))
        elif prev.strip().endswith(";") and not prev.strip().startswith(("return", "break", "continue", "goto")):
            out.append(("add", i, pin + ret))
    return out


def apply(ls, sub):
    t = list(ls)
    for kind, i, x in sorted(sub, key=lambda s: s[1], reverse=True):
        if kind == "del":
            del t[i]
        else:
            t.insert(i, x)
    return t


L = open(path, encoding="utf-8").read().split("\n")
best = score(L)
print("base", best, flush=True)
S = sites(L)
print("sites", len(S), flush=True)
bestt = None
subsets = []
if len(S) > MAXK:
    subsets.append(tuple(S))
    subsets.append(tuple(s for s in S if s[0] == "del"))
CAP = int(os.environ.get("RS_CAP", "300"))
for r in range(1, min(MAXK, len(S)) + 1):
    for sub in itertools.combinations(S, r):
        if len(subsets) >= CAP:
            break
        subsets.append(sub)
for sub in subsets:
    t = apply(L, sub)
    s = score(t)
    if s < best:
        best, bestt = s, t
        print(best, [(k, i) for k, i, _ in sub], flush=True)
        if s == 0:
            break
if bestt:
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(bestt))
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
