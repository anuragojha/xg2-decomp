"""globptr.py FILE: 800A69B4_b went 10 -> 3 with `pr = &D_8018D640;` placed a few statements BEFORE the
`*pr = r;` store inside the loop. loop.c only hoists an invariant (here the lui of the global's address) when
savings * lifetime clears its threshold, so the target's address register was born early in the loop body and
got hoisted into an s-register across the call, while our `D_8018D640 = r;` rematerialised it on the spot.
For every scalar/array global referenced inside a loop and every statement line between the loop start and
that reference (same or enclosing block), try `T *gN = &NAME;` (or `= NAME` for arrays) inserted there and the
references from there on (up to the end of that block) rewritten through gN. Value-preserving.
Greedy best-improvement on VT_TOOL (default tools/adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpgp%d.c" % os.getpid()
LOOP = re.compile(r"^(\s*)(for|while|do)\b")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def globals_(ls):
    g = {}
    for x in ls:
        m = re.match(r"^extern\s+(?:volatile\s+)?(.*?)\s*(\**)\s*(D_[0-9A-F]{8}.*);\s*$", x)
        if not m or "(" in x:
            continue
        base = m.group(1).strip()
        for i, part in enumerate(m.group(3).split(",")):
            pm = re.match(r"^(\**)\s*(D_[0-9A-F]{8})(\[\w*\])?$", part.strip())
            if pm:
                stars = (m.group(2) if i == 0 else "") + pm.group(1)
                g[pm.group(2)] = (base + (" " + stars if stars else ""), bool(pm.group(3)))
    return g


def depth_at(ls, k):
    d = 0
    for x in ls[:k]:
        d += x.count("{") - x.count("}")
    return d


def block_end(ls, k):
    """last line index still inside the block that line k sits in."""
    d = 0
    for j in range(k, len(ls)):
        d += ls[j].count("{") - ls[j].count("}")
        if d < 0:
            return j - 1
    return len(ls) - 1


def variants(ls):
    start = next((k for k, x in enumerate(ls) if re.match(r"^\S.*\)\s*\{\s*$", x) and not x.startswith(("typedef", "struct"))), None)
    if start is None:
        return
    G = globals_(ls)
    n = 0
    for h in range(start + 1, len(ls)):
        m = LOOP.match(ls[h])
        if not m or not ls[h].rstrip().endswith("{"):
            continue
        d0 = depth_at(ls, h + 1)
        e = block_end(ls, h + 1)
        for u in range(h + 1, e + 1):
            for name in sorted(set(re.findall(r"\bD_[0-9A-F]{8}\b", ls[u]))):
                if name not in G:
                    continue
                t, arr = G[name]
                rx = re.compile(r"(?<!&)\b%s\b" % name)
                for pos in range(max(h + 1, u - int(os.environ.get("GP_SPAN", "20"))), u + 1):
                    px = ls[pos]
                    st = px.strip()
                    if not st or st.startswith(("}", "else", "case", "default", "#")) or st.endswith(":"):
                        continue
                    dp = depth_at(ls, pos)
                    if dp < d0:
                        continue
                    be = block_end(ls, pos)
                    if u > be:
                        continue
                    n += 1
                    v = "gp%d" % n
                    ind = re.match(r"^(\s*)", px).group(1)
                    init = "%s%s = %s%s;" % (ind, v, "" if arr else "&", name)
                    rep = v if arr else "(*%s)" % v
                    body = [rx.sub(rep, x) for x in ls[pos:be + 1]]
                    if body == ls[pos:be + 1]:
                        continue
                    out = ls[:start + 1] + ["    %s *%s;" % (t, v)] + ls[start + 1:pos] + [init] + body + ls[be + 1:]
                    yield "%s@%d->%d" % (name, pos, u), out


L = open(path, encoding="utf-8").read().split("\n")
best = score(L)
print("base", best, flush=True)
seen = set()
improved = True
while improved and best > 0:
    improved = False
    cand = None
    for tag, t in variants(L):
        key = "\n".join(t)
        if key in seen:
            continue
        seen.add(key)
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
