"""pairsearch.py FILE: two-edit search. 8010DFF8 matched only with TWO edits that were each neutral or worse
alone (`c[2] = t2 * r + o->pos[2]` -> `o->pos[2] + t2 * r`, 4 -> 7; `rr = r * r;` moved below `dd = ...`,
4 -> 4; together 0). Greedy single-edit tools can never find that. This tool:
  1. generates value-preserving single edits:
     - commute: a two-operand top-level `A + B` / `A * B` right-hand side (or a two-factor `A * B` term of
       a top-level sum) swapped. IEEE + and * are commutative, integer ones wrap identically.
     - slide: a simple `x = expr;` moved up/down 1..PS_SLIDE lines across simple same-indent statements
       that don't mention x nor assign anything expr reads; if expr reads memory, the crossed lines must not
       store to memory or call; if expr calls, it doesn't move.
  2. scores every single edit, keeps the PS_KEEP best (default 40) within base+PS_SLACK (default 8),
  3. tries every pair of kept edits; accepts the best strict improvement (single or pair), repeats.
Metric VT_TOOL (default tools/adiff.py). Writes FILE back only on improvement."""
import os, re, subprocess, sys, itertools
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
KEEP = int(os.environ.get("PS_KEEP", "40"))
SLACK = int(os.environ.get("PS_SLACK", "8"))
SLIDE = int(os.environ.get("PS_SLIDE", "4"))
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpp%d.c" % os.getpid()
KW = {"if", "else", "for", "while", "do", "switch", "case", "default", "return", "break", "continue", "goto", "sizeof"}
AS = re.compile(r"^(\s+)([A-Za-z_][\w\[\]\.>\-]*?) = ([^;{}]+);\s*$")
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


def split_top(e, ops):
    """split e at top-level binary operators in ops; returns (parts, operators) or None if a
    top-level operator outside ops (or ?: , = etc.) is present."""
    depth, parts, opl, cur, i = 0, [], [], "", 0
    while i < len(e):
        c = e[i]
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        if depth == 0:
            two = e[i:i + 2]
            if two == "->":
                cur += two
                i += 2
                continue
            if two in ("<<", ">>", "<=", ">=", "==", "!=", "&&", "||", "++", "--") or c in "?:,=<>|&^!~":
                return None
            binary = cur.strip() and not cur.rstrip().endswith(("(", "*", "+", "-", "/", "%"))
            if c in "+-*/%" and binary:
                additive = c in "+-"
                if ops == "+":
                    if c == "-":
                        return None
                    if not additive:
                        cur += c
                        i += 1
                        continue
                else:
                    if c != "*":
                        return None
                parts.append(cur)
                opl.append(c)
                cur = ""
                i += 1
                continue
        cur += c
        i += 1
    parts.append(cur)
    return parts, opl


def edits_commute(L):
    out = []
    for k, x in enumerate(L):
        m = AS.match(x)
        if not m or re.search(r"\w\s*\(", m.group(3).replace("sizeof(", "")):
            continue
        ind, lhs, rhs = m.groups()
        for op in "+*":
            sp = split_top(rhs, op)
            if sp and len(sp[0]) == 2:
                a, b = (p.strip() for p in sp[0])
                out.append(("c", k, x, "%s%s = %s %s %s;" % (ind, lhs, b, op, a)))
        sp = split_top(rhs, "+")
        if sp and len(sp[0]) >= 2:
            for ti, t in enumerate(sp[0]):
                s2 = split_top(t.strip(), "*")
                if s2 and len(s2[0]) == 2:
                    a, b = (p.strip() for p in s2[0])
                    parts = [p.strip() for p in sp[0]]
                    parts[ti] = "%s * %s" % (b, a)
                    out.append(("c", k, x, "%s%s = %s;" % (ind, lhs, " + ".join(parts))))
    return out


def ids(s):
    return set(re.findall(r"\b[A-Za-z_]\w*\b", s)) - KW


def is_simple(line, ind):
    if not line.startswith(ind) or line[len(ind):len(ind) + 1].isspace():
        return False
    t = line.strip()
    if not t.endswith(";") or "{" in t or "}" in t:
        return False
    w = re.match(r"[A-Za-z_]\w*", t)
    return not (w and w.group(0) in KW)


def assigns(line):
    m = re.match(r"^\s*(.+?)\s*([-+*/|&^]|<<|>>)?=(?!=)", line)
    return m.group(1) if m else None


def edits_slide(L):
    out = []
    for k, x in enumerate(L):
        m = AS.match(x)
        if not m:
            continue
        ind, lhs, rhs = m.groups()
        if not re.match(r"^[A-Za-z_]\w*$", lhs) or re.search(r"\w\s*\(", rhs) or "++" in rhs or "--" in rhs:
            continue
        rd = ids(rhs)
        mem = bool(re.search(r"->|\[|(?:^|[=(,+\-*/&|!~<>?:])\s*\*\s*[A-Za-z_(]", rhs.strip())) or any(re.match(r"^D_", v) for v in rd)
        for d in (-1, 1):
            j = k
            for step in range(1, SLIDE + 1):
                j = k + d * step
                if j < 0 or j >= len(L) or not is_simple(L[j], ind):
                    break
                y = L[j]
                if re.search(r"(?<![.>\w])%s\b" % re.escape(lhs), y):
                    break
                a = assigns(y)
                if a is not None and (ids(a) & rd):
                    break
                if re.search(r"(\+\+|--)", y) and (ids(y) & rd):
                    break
                if mem and (re.search(r"\w\s*\(", y) or (a is not None and not re.match(r"^[A-Za-z_]\w*$", a.strip()))):
                    break
                t = L[:k] + L[k + 1:]
                t.insert(j if d < 0 else j, x)
                out.append(("s", k, x, j))
    return out


OPND = r"(?:-?\d+(?:\.\d*)?(?:e-?\d+)?f?|[A-Za-z_]\w*(?:(?:\.|->)\w+|\[[^\[\]]*\])*)"
LOWCTX_L = ("(", ",", "=", "?", ":", "&&", "||", "return", "")
GEN = re.compile(r"(?<![\w.\]>])(%s)\s*(\+|\*|==|!=|&|\||\^)\s*(%s)(?![\w(\[])" % (OPND, OPND))
CMP = re.compile(r"(?<![\w.\]>])(%s)\s*(<=|>=|<|>)\s*(%s)(?![\w(\[])" % (OPND, OPND))
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
HIGHER = {"+": "*/%", "*": "", "==": "+-*/%<>&|^", "!=": "+-*/%<>&|^", "&": "+-*/%<>=!", "|": "+-*/%<>=!&^", "^": "+-*/%<>=!&"}


LEVEL = {"*": 13, "/": 13, "%": 13, "+": 12, "-": 12, "<<": 11, ">>": 11, "<": 10, "<=": 10, ">": 10, ">=": 10,
         "==": 9, "!=": 9, "&": 8, "^": 7, "|": 6, "&&": 5, "||": 4, "?": 3, ":": 3,
         "=": 2, "+=": 2, "-=": 2, "*=": 2, "/=": 2, "%=": 2, "&=": 2, "|=": 2, "^=": 2, "<<=": 2, ">>=": 2, ",": 1}
OPS = sorted(LEVEL, key=len, reverse=True)


def ctx_ok(line, a, b, op):
    """operands line[a:b] of binary `op` really bind to it: the operator to the left binds strictly
    looser, the one to the right no tighter; casts, unary/deref/address and calls on either side refuse."""
    P = LEVEL[op]
    left = line[:a].rstrip()
    right = line[b:].lstrip()
    if left.endswith(("(", ";", "{")) or left == "" or re.search(r"\breturn$", left):
        pass
    else:
        lt = next((o for o in OPS if left.endswith(o)), None)
        if lt is None or LEVEL[lt] >= P:
            return False
        before = left[:-len(lt)].rstrip()
        if lt in ("*", "&", "-", "+") and (before == "" or before[-1] in "=(,?:!~<>&|^+-*/%"):
            return False                      # unary use of the left operator
    if right.startswith((")", ";", "]")) or right == "":
        return True
    rt = next((o for o in OPS if right.startswith(o)), None)
    if rt is not None and LEVEL[rt] == 2 and not right.startswith("=="):
        return False                          # `T *x = ...` is a declaration, not a product
    return rt is not None and LEVEL[rt] <= P


def edits_gencommute(L):
    """swap the operands of any simple two-operand +, *, ==, !=, &, |, ^ (or flip a comparison) whose
    neighbours bind less tightly; only on statement / condition lines, never in declarations or macros."""
    out = []
    for k, x in enumerate(L):
        t = x.strip()
        if not t or t.startswith(("#", "//", "/*", "typedef", "extern", "case ")) or DECL.match(x) or not x.startswith((" ", "\t")):
            continue
        for rx, flip in ((GEN, False), (CMP, True)):
            for m in rx.finditer(x):
                a, op, b = m.group(1), m.group(2), m.group(3)
                if a == b or (op == "&" and x[m.start() - 1:m.start()] == "&"):
                    continue
                if not ctx_ok(x, m.start(), m.end(), op):
                    continue
                nop = FLIP[op] if flip else op
                nx = x[:m.start()] + "%s %s %s" % (b, nop, a) + x[m.end():]
                if nx != x:
                    out.append(("c", k, x, nx))
    return out


def stmt_info(line):
    t = line.strip()
    lhs = assigns(line)
    call = bool(re.search(r"\b(?!if\b|while\b|for\b|switch\b|return\b|sizeof\b)[A-Za-z_]\w*\s*\(", t))
    memw = lhs is not None and not re.match(r"^[A-Za-z_]\w*$", lhs.strip())
    rhs = t[t.index("=") + 1:] if lhs is not None and "=" in t else t
    memr = bool(re.search(r"->|\[|\bD_[0-9A-F]{8}\b", rhs)) or bool(re.search(r"(?:^|[=(,+\-*/&|!~<>?:])\s*\*\s*[A-Za-z_(]", rhs))
    w = ids(lhs) if lhs is not None and not memw else set()
    if re.search(r"(\+\+|--)", t):
        w |= ids(t)
    return call, memw, memr, w, ids(t)


def edits_adjswap(L):
    """swap two adjacent simple statements at the same indent when independent: no calls, no shared
    written variable, and not two memory accesses where one is a write."""
    out = []
    for k in range(len(L) - 1):
        a, b = L[k], L[k + 1]
        ind = re.match(r"^(\s*)", a).group(1)
        if not ind or not is_simple(a, ind) or not is_simple(b, ind) or DECL.match(a) or DECL.match(b):
            continue
        ca, wa, ra, Wa, Ia = stmt_info(a)
        cb, wb, rb, Wb, Ib = stmt_info(b)
        if ca or cb or (Wa & Ib) or (Wb & Ia):
            continue
        if (wa and (wb or rb)) or (wb and ra):
            continue
        out.append(("s", k, a, k + 1))
    return out


DECL = re.compile(r"^\s+(?:(?:unsigned|signed|const|volatile|struct)\s+)*[A-Za-z_]\w*[\s\*]+[A-Za-z_]\w*(\[\w*\])?(\s*,\s*\**\s*[A-Za-z_]\w*(\[\w*\])?)*;\s*$")


def edits_decl(L):
    """swap adjacent declaration lines (no initialisers): changes pseudo numbering / register ties."""
    out = []
    for k in range(len(L) - 1):
        a, b = L[k], L[k + 1]
        if DECL.match(a) and DECL.match(b) and a != b and not a.strip().startswith(("return", "goto")) and not b.strip().startswith(("return", "goto")):
            out.append(("s", k, a, k + 1))
    return out


def apply(L, e):
    kind, k, orig, arg = e
    if k >= len(L) or L[k] != orig or (kind == "c" and arg.strip() == orig.strip()):
        return None
    t = list(L)
    if kind == "c":
        t[k] = arg
    else:
        del t[k]
        t.insert(arg, orig)
    return t


def apply2(L, e1, e2):
    # commutes first (line-count preserving), then slides; slides adjust for each other
    if e1[0] == "s" and e2[0] == "c":
        e1, e2 = e2, e1
    t = apply(L, e1)
    if t is None:
        return None
    if e2[0] == "c":
        return apply(t, e2)
    if e1[0] == "s":
        # re-locate e2's line after e1's move
        _, k, orig, j = e2
        if t.count(orig) != 1:
            return None
        k2 = t.index(orig)
        j2 = j + (k2 - k)
        if j2 < 0 or j2 >= len(t) or abs(j2 - k2) > SLIDE:
            return None
        return apply(t, ("s", k2, orig, j2))
    return apply(t, e2)


L = open(path, encoding="utf-8").read().split("\n")
best = score(L)
print("base", best, flush=True)
while best > 0:
    eds = edits_commute(L) + edits_gencommute(L) + edits_slide(L) + edits_adjswap(L) + (edits_decl(L) if os.environ.get("PS_DECL", "1") == "1" else [])
    seen, uniq = set(), []
    for e in eds:
        key = (e[0], e[1], e[3])
        if key not in seen:
            seen.add(key)
            uniq.append(e)
    eds = uniq
    singles = []
    for e in eds:
        t = apply(L, e)
        if t is not None:
            singles.append((score(t), e, t))
    singles.sort(key=lambda x: x[0])
    cand = singles[0] if singles and singles[0][0] < best else None
    keep = [x for x in singles if x[0] <= best + SLACK][:KEEP]
    print("singles %d keep %d best-single %s" % (len(singles), len(keep), singles[0][0] if singles else "-"), flush=True)
    for (s1, e1, _), (s2, e2, _) in itertools.combinations(keep, 2):
        if e1[1] == e2[1]:
            continue
        t = apply2(L, e1, e2)
        if t is None:
            continue
        s = score(t)
        if s < best and (cand is None or s < cand[0]):
            cand = (s, (e1, e2), t)
            print("pair", s, e1[2].strip()[:40], "|", e2[2].strip()[:40], flush=True)
            if s == 0:
                break
    if not cand:
        break
    best, L = cand[0], cand[2]
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
    print("->", best, flush=True)
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
