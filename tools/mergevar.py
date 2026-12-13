"""mergevar.py FILE: 800A69B4 matched when `dx = x + a; dy = y + b;` became `x += a; y += b;` (x/y dead after,
so the original reused them and the target computes into the source variable's register). Single merges were
WORSE (3 -> 9); only the pair hit 0, so this tries every subset of up to MV_MAX (default 3) merges.
A merge of d into v at line k (`d = v OP e;`, or `d = e OP v;` for commutative OP) is taken only when:
  - d and v are plain locals of the same declared type, d is not mentioned before line k (outside its
    declaration) and e does not mention d,
  - v is not mentioned after line k, and for every loop enclosing line k, v's first mention in that loop's body
    is a top-level plain assignment `v = ...;` whose right side doesn't read v (no value round a back edge),
  - neither name appears in a #define.
After the merge every later `d` is spelled `v`. Value-preserving. Best result on VT_TOOL (default adiff.py)."""
import itertools, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
MAXK = int(os.environ.get("MV_MAX", "3"))
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpmv%d.c" % os.getpid()
DEF = re.compile(r"^(\s+)([a-z_]\w*) = (.+);\s*$")
TYPES = r"(?:unsigned\s+|signed\s+)?(?:f32|f64|s32|u32|s16|u16|s8|u8|int|float|short|char|long)"


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def mentions(line, v):
    return re.search(r"(?<![\w.>])%s\b" % re.escape(v), line) is not None


def is_decl(line):
    return re.match(r"^\s+%s\b[^=;(]*;\s*$" % TYPES, line) is not None


def decl_type(ls, start, v):
    for x in ls[start + 1:]:
        if is_decl(x) and mentions(x, v):
            m = re.match(r"^\s+(%s)\s*(.*);" % TYPES, x)
            for part in m.group(2).split(","):
                if part.strip() == v:          # plain scalar only (no pointer / array declarators)
                    return m.group(1)
            return None
    return None


def loops_of(ls, k, start):
    out = []
    for h in range(start + 1, k):
        if re.match(r"^\s*(for|while|do)\b", ls[h]) and ls[h].rstrip().endswith("{"):
            d = 0
            for j in range(h, len(ls)):
                d += ls[j].count("{") - ls[j].count("}")
                if d <= 0 and j > h:
                    break
            if h < k <= j:
                out.append((h, h + 1, j))
    return out


def candidates(ls):
    start = next((k for k, x in enumerate(ls) if re.match(r"^\S.*\)\s*\{\s*$", x) and not x.startswith(("typedef", "struct"))), None)
    if start is None:
        return []
    macros = " ".join(x for x in ls if x.startswith("#define"))
    out = []
    for k in range(start + 1, len(ls)):
        m = DEF.match(ls[k])
        if not m:
            continue
        ind, d, rhs = m.groups()
        cands = []
        mm = re.match(r"^([a-z_]\w*) ([-+*|&^]) (.+)$", rhs)
        if mm:
            cands.append((mm.group(1), mm.group(2), mm.group(3)))
        mm2 = re.match(r"^(.+) ([+*|&^]) ([a-z_]\w*)$", rhs)
        if mm2:
            cands.append((mm2.group(3), mm2.group(2), mm2.group(1)))
        for v, op, e in cands:
            if v == d or re.search(r"\b(%s|%s)\b" % (d, v), macros) or mentions(e, d):
                continue
            td, tv = decl_type(ls, start, d), decl_type(ls, start, v)
            if td is None or td != tv:
                continue
            if any(mentions(x, d) and not is_decl(x) for x in ls[start + 1:k]):
                continue
            if any(mentions(x, v) for x in ls[k + 1:]):
                continue
            ok = True
            for h, b0, b1 in loops_of(ls, k, start):
                body_ind = None
                first = next((j for j in range(b0, b1) if mentions(ls[j], v)), None)
                if first is None or first >= k:
                    continue
                fm = re.match(r"^(\s+)%s = (.+);\s*$" % re.escape(v), ls[first])
                body_ind = re.match(r"^(\s*)", ls[b0]).group(1) if ls[b0].strip() else None
                if not fm or mentions(fm.group(2), v) or (body_ind is not None and fm.group(1) != body_ind):
                    ok = False
                    break
            if ok:
                out.append((k, d, v, op, e))
    return out


def apply(ls, cs):
    t = list(ls)
    for k, d, v, op, e in sorted(cs, reverse=True):
        ind = re.match(r"^(\s*)", t[k]).group(1)
        t[k] = "%s%s %s= %s;" % (ind, v, op, e) if op != "-" or True else None
        for j in range(k + 1, len(t)):
            t[j] = re.sub(r"(?<![\w.>])%s\b" % re.escape(d), v, t[j])
    return t


L = open(path, encoding="utf-8").read().split("\n")
best = score(L)
print("base", best, flush=True)
cs = candidates(L)
print("candidates", [(c[1], c[2]) for c in cs], flush=True)
bestt = None
for r in range(1, min(MAXK, len(cs)) + 1):
    for sub in itertools.combinations(cs, r):
        if len({c[1] for c in sub}) < r or len({c[2] for c in sub}) < r:
            continue
        t = apply(L, sub)
        s = score(t)
        if s < best:
            best, bestt = s, t
            print(best, [(c[1], c[2]) for c in sub], flush=True)
            if s == 0:
                break
    if best == 0:
        break
if bestt:
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(bestt))
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
