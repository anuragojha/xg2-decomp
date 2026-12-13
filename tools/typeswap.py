"""typeswap.py FILE: greedy search over the declared types of integer locals (s32/u32/s16/u16/s8/u8).
Each candidate moves one variable out of its declaration line into its own `TYPE v;` line.
Types change semantics (truncation, signedness), so only a full byte match vindicates a result;
intermediate drafts are a search state, not trusted C. Metric: VT_TOOL (default adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
L = open(path, encoding="utf-8").read().split("\n")
tmp = f[:-2] + "__tmpy%d.c" % os.getpid()
TYPES = ["s32", "u32", "s16", "u16", "s8", "u8"]
DL = re.compile(r"^(    )(s32|u32|s16|u16|s8|u8|int)\s+([^;=()\[\]{}]+);\s*$")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


RANGE = {"s8": (-128, 127), "u8": (0, 255), "s16": (-32768, 32767), "u16": (0, 65535)}


def too_narrow(text, v, t):
    """t can't hold v: v is cast to a pointer, or masked/compared with a constant outside t's range
    (8004F4AC: typeswap made 's16 p' of a model pointer used as 'p & 0x80000000', '(u8 *)p + r * 6')."""
    if t not in RANGE:
        return False
    lo, hi = RANGE[t]
    if re.search(r"\(\s*[\w ]+\*\s*\)\s*%s\b" % re.escape(v), text):
        return True
    for cm in re.finditer(r"(?<![.>\w])%s\s*(?:[&|^]=?|[<>]=?|[!=]=)\s*(0x[0-9A-Fa-f]+|\d+)\b" % re.escape(v), text):
        c = int(cm.group(1), 0)
        if c > hi * (2 if t[0] == "s" else 1) + 1 or c < lo:
            return True
    # plain constant assignment that does not fit (800CD200 's16 k125_7 = 359999', 800C6EB8 'u16 col = 0xFFA08000')
    for cm in re.finditer(r"(?<![.>\w])%s\s*=(?!=)\s*(-?)(0x[0-9A-Fa-f]+|\d+)\s*;" % re.escape(v), text):
        c = int(cm.group(2), 0) * (-1 if cm.group(1) else 1)
        if c > hi or c < lo:
            return True
    # address taken: the callee may store a full word through it (800C6EB8 '&col')
    if re.search(r"&\s*%s\b" % re.escape(v), text):
        return True
    return False


def variants(ls):
    start = next((k for k, x in enumerate(ls) if re.match(r"^\S.*\)\s*\{\s*$", x) and not x.startswith(("typedef", "struct"))), None)
    if start is None:
        return
    for k in range(start + 1, len(ls)):
        m = DL.match(ls[k])
        if not m:
            continue
        names = [v.strip() for v in m.group(3).split(",")]
        if not all(re.match(r"^[a-z_]\w*$", v) for v in names):
            continue
        for v in names:
            for t in TYPES:
                if t == m.group(2) or too_narrow("\n".join(ls[start:]), v, t):
                    continue
                rest = [x for x in names if x != v]
                new = []
                if rest:
                    new.append("%s%s %s;" % (m.group(1), m.group(2), ", ".join(rest)))
                new.append("%s%s %s;" % (m.group(1), t, v))
                yield "%s:%s->%s" % (v, m.group(2), t), ls[:k] + new + ls[k + 1:]


best = score(L)
print("base", best, flush=True)
improved = True
while improved and best > 0:
    improved = False
    cand = None
    for tag, t in variants(L):
        s = score(t)
        if s < best and (cand is None or s < cand[0]):
            cand = (s, tag, t)
    if cand:
        best, L, improved = cand[0], cand[2], True
        open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
        print(best, cand[1], flush=True)
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
