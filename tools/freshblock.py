"""freshblock.py FILE: give a `{ ... }` block its OWN fresh locals for function-level scalars that the
block kills (first mention inside is a plain `v = expr;` not reading v at block depth) and that are dead
after it (next mention after the block is such an assignment, and inside every enclosing loop the first
mention before the block is too). 800AE674: an inlined transform macro `{ x = ..; y = ..; z = ..; ... }`
reused function-level y/z; declaring `s32 xx, yy, zz;` inside each block took it 127 -> 14.
Tries all killable vars of a block together, then each alone; greedy; writes FILE back on improvement.
Metric VT_TOOL (default tools/adiff.py)."""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpk%d.c" % os.getpid()
TYPES = r"(?:unsigned |signed )?(?:s8|u8|s16|u16|s32|u32|f32|f64|int|short|char|float|double|long)"

def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    env = dict(os.environ, CC_TAG="_fb%d" % os.getpid())
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9

def func_bounds(L):
    out = []
    i = 0
    while i < len(L):
        if re.match(r"^[A-Za-z_].*\)\s*\{\s*$", L[i]) and not L[i].startswith(("typedef", "struct", "#")):
            d = 0
            for j in range(i, len(L)):
                d += L[j].count("{") - L[j].count("}")
                if d == 0 and j > i:
                    out.append((i, j)); i = j; break
        i += 1
    return out

def scalars(L, a, b):
    t = {}
    for k in range(a + 1, b):
        m = re.match(r"^\s+(%s)\s+([^;(){}=]+);\s*$" % TYPES, L[k])
        if m:
            for nm in m.group(2).split(","):
                nm = nm.strip()
                if re.fullmatch(r"[A-Za-z_]\w*", nm):
                    t[nm] = m.group(1)
    return t

def blocks(L, a, b):
    st, out = [], []
    for k in range(a + 1, b):
        for ch in L[k]:
            pass
        o, c = L[k].count("{"), L[k].count("}")
        if c and st and not o:
            for _ in range(c):
                if st:
                    s0 = st.pop(); out.append((s0, k))
        elif o and not c:
            st.append(k)
        elif o and c:  # "} else {"
            if st:
                s0 = st.pop(); out.append((s0, k))
            st.append(k)
    return out

def is_kill(line, v):
    m = re.match(r"^\s*%s = (.*);\s*$" % re.escape(v), line)
    return bool(m) and not re.search(r"(?<![.>\w])%s\b" % re.escape(v), m.group(1))

def loops_around(L, a, s, e):
    res = []
    for (bs, be) in blocks(L, a, len(L) - 1):
        if bs < s and be >= e and re.search(r"\b(for|while|do)\b", L[bs]):
            res.append((bs, be))
    return res

from liveness import kill_stmt, chain_kills, dead_after  # shared, fixed liveness (see liveness.py)

def killable(L, fa, fb, s, e, v):
    mentions = [k for k in range(fa + 1, fb) if re.search(r"(?<![.>\w])%s\b" % re.escape(v), L[k])]
    inside = [k for k in mentions if s < k < e]
    if not inside:
        return False
    d0 = len(re.match(r"^(\s*)", L[inside[0]]).group(1))
    din = len(re.match(r"^(\s*)", L[s + 1]).group(1)) if s + 1 < e else -1
    if not is_kill(L[inside[0]], v) or d0 != din:
        return False
    if not dead_after(L, mentions, s, e, v):
        return False
    for (ls, le) in loops_around(L, fa, s, e):
        before = [k for k in mentions if ls <= k <= s]
        if before and not is_kill(L[before[0]], v):
            return False
        if not before and [k for k in mentions if e <= k <= le] and not is_kill(L[[k for k in mentions if e <= k <= le][0]], v):
            return False
    return True

def apply(L, s, e, vs, types):
    t = list(L)
    for v in vs:
        for k in range(s + 1, e):
            t[k] = re.sub(r"(?<![.>\w])%s\b" % re.escape(v), v + "_b", t[k])
    ind = re.match(r"^(\s*)", t[s + 1]).group(1)
    decl = [ind + "%s %s_b;" % (types[v], v) for v in vs]
    return t[:s + 1] + decl + t[s + 1:]

src = open(path, encoding="utf-8").read()
L = src.split("\n")
base = sc(src)
best = base

def cands(L):
    out = []
    for (fa, fb) in func_bounds(L):
        types = scalars(L, fa, fb)
        for (s, e) in sorted(blocks(L, fa, fb)):
            if e - s < 3 or re.search(r"\bswitch\b", L[s]):
                continue
            ks = [v for v in types if killable(L, fa, fb, s, e, v) and not re.search(r"\b%s_b\b" % v, "\n".join(L[s:e]))]
            if ks:
                out.append((s, e, ks, types))
    return out

# pairs of blocks together (two copies of one inlined macro only pay off together)
C = cands(L)
if 2 <= len(C) <= 40:
    for i in range(len(C)):
        for j in range(i + 1, len(C)):
            (s1, e1, k1, ty), (s2, e2, k2, _) = C[i], C[j]
            if not (e1 < s2 or e2 < s1):
                continue
            hi, lo = (C[j], C[i]) if s2 > s1 else (C[i], C[j])
            t = apply(L, hi[0], hi[1], hi[2], ty)
            t = apply(t, lo[0], lo[1], lo[2], ty)
            v = sc("\n".join(t))
            if v < best:
                print(f"  pair @{lo[0]+1},@{hi[0]+1}: {best} -> {v}", flush=True)
                best, bestL = v, t
    if best < base:
        L = bestL
changed = True
rounds = 0
while changed and rounds < 6:
    changed = False
    rounds += 1
    for (fa, fb) in func_bounds(L):
        types = scalars(L, fa, fb)
        for (s, e) in sorted(blocks(L, fa, fb)):
            if e - s < 3 or re.search(r"\bswitch\b", L[s]):
                continue
            ks = [v for v in types if killable(L, fa, fb, s, e, v) and not re.search(r"\b%s_b\b" % v, "\n".join(L[s:e]))]
            if not ks:
                continue
            tries = [ks] + ([[v] for v in ks] if len(ks) > 1 else [])
            for vs in tries:
                t = apply(L, s, e, vs, types)
                v = sc("\n".join(t))
                if v < best:
                    print(f"  block@{s+1} {vs}: {best} -> {v}", flush=True)
                    best, L, changed = v, t, True
                    break
            if changed:
                break
        if changed:
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print(f"{f}: {base} -> {best}")
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
