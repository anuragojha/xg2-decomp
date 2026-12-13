"""dowhile.py FILE: try wrapping single statements, runs of 2 consecutive statements, and whole if-blocks in
'do { ... } while (0);' (the shape a function-like macro leaves behind). Behaviour is identical; the extra block
changes GCC 2.8's block/line-note structure and so scheduling and register choice. Matched or improved:
8004D1C8 (match), 8005FCB8 25->17, 800C5C9C 43->37. Skips declarations, labels, case/default and break/continue (they would bind to the do-while)
and anything containing them; return/goto are allowed.
Greedy: applies the first improving wrap, rescans. Writes FILE back on improvement. Metric VT_TOOL."""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpdw%d.c" % os.getpid()
MAXTRY = int(os.environ.get("DW_MAX", "400"))


def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, CC_TAG="_dw%d" % os.getpid()))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


# return/goto are fine inside do-while(0) (80072340 15->13 wrapped one); break/continue would bind to it.
BAD = re.compile(r"\b(break|continue|case|default)\b|^\s*\w+\s*:(?!:)")
DECL = re.compile(r"^\s*(?:static\s+|extern\s+|const\s+|volatile\s+|register\s+|unsigned\s+|signed\s+|struct\s+\w+\s*\**|"
                  r"u8|s8|u16|s16|u32|s32|u64|s64|f32|f64|int|char|short|long|float|double|void|[A-Z][A-Za-z0-9_]*)"
                  r"[\s\*]+\w+\s*(\[[^\]]*\])*\s*(=|;|,)")


def match_brace(s, i):
    d = 0
    for j in range(i, len(s)):
        if s[j] == "{":
            d += 1
        elif s[j] == "}":
            d -= 1
            if d == 0:
                return j
    return -1


def body_range(s):
    m = re.search(r"\bfunc_[0-9A-Fa-f]{8}\s*\([^;{]*\)\s*\{", s)
    if not m:
        return None
    b = m.end() - 1
    return b, match_brace(s, b)


def units(s):
    """(start, end) spans of whole-line statements / if-blocks inside the function body."""
    br = body_range(s)
    if not br:
        return []
    b0, b1 = br
    out = []
    pos = s.index("\n", b0) + 1
    lines = []
    while pos < b1:
        e = s.find("\n", pos)
        if e < 0 or e > b1:
            break
        lines.append((pos, e + 1))
        pos = e + 1
    for (a, e) in lines:
        line = s[a:e]
        st = line.strip()
        if not st or BAD.search(st) or DECL.match(line):
            continue
        if st.endswith(";") and st.count(";") == 1 and "{" not in st and "}" not in st and not st.startswith(("for", "while", "do", "else", "if")):
            out.append((a, e))
        elif re.match(r"if\s*\(", st) and st.endswith("{"):
            ob = s.index("{", a)
            cb = match_brace(s, ob)
            if cb < 0 or cb > b1:
                continue
            ce = s.find("\n", cb) + 1
            rest = s[cb + 1:ce].strip()
            nxt = s[ce:s.find("\n", ce)].strip() if ce < b1 else ""
            if rest or nxt.startswith("else") or BAD.search(s[a:ce]):
                continue
            out.append((a, ce))
    return out


def wrap(s, a, e):
    ind = re.match(r"[ \t]*", s[a:e]).group(0)
    inner = s[a:e]
    inner = "".join("    " + l if l.strip() else l for l in inner.splitlines(True))
    return s[:a] + "%sdo {\n%s%s} while (0);\n" % (ind, inner, ind) + s[e:]


def enclosing_ctrl(s, pos, kinds):
    """start of the '{' of the nearest enclosing construct in kinds that owns pos, or -1."""
    d = 0
    for j in range(pos - 1, -1, -1):
        c = s[j]
        if c == "}":
            d += 1
        elif c == "{":
            if d == 0:
                head = s[max(0, j - 300):j].rstrip()
                if head.endswith("do"):
                    kw = "do"
                else:
                    m = re.search(r"\b(switch|for|while|if|else)\s*(\([^{};]*\))?\s*$", head, re.S)
                    kw = m.group(1) if m else None
                if kw in kinds:
                    return j
                # any other block (if/else/plain/function body): keep scanning outward
            else:
                d -= 1
    return -1


def safe_region(s, a, e):
    for m in re.finditer(r"\b(break|continue)\b", s[a:e]):
        pos = a + m.start()
        kinds = ("switch", "for", "while", "do") if m.group(1) == "break" else ("for", "while", "do")
        o = enclosing_ctrl(s, pos, kinds)
        if o < a:
            return False
    if re.search(r"^\s*(case\b|default\s*:)", s[a:e], re.M):
        # case labels must stay directly inside their switch
        for m in re.finditer(r"^\s*(case\b|default\s*:)", s[a:e], re.M):
            if enclosing_ctrl(s, a + m.start(), ("switch",)) < a:
                return False
    return True


def block_end(s, a):
    """start of the line holding the '}' that closes the block containing line a."""
    d = 0
    for j in range(a, len(s)):
        if s[j] == "{":
            d += 1
        elif s[j] == "}":
            if d == 0:
                return s.rfind("\n", 0, j) + 1
            d -= 1
    return -1


def candidates(s):
    us = units(s)
    if os.environ.get("DW_RANGE", "1") == "1":
        # 800C5C9C 26->14: one do-while(0) around everything from a statement to the end of its block
        for (a, e) in us:
            be = block_end(s, a)
            if be > e and s[be:].lstrip().startswith("}") and safe_region(s, a, be):
                yield wrap(s, a, be)
    if os.environ.get("DW_SINGLE", "1") != "1":
        return
    for i, (a, e) in enumerate(us):
        yield wrap(s, a, e)
        if i + 1 < len(us) and us[i + 1][0] == e:
            yield wrap(s, a, us[i + 1][1])


s = open(path, encoding="utf-8").read()
base = sc(s)
best, best_s, n = base, s, 0
improved = True
tried = 0
while improved and tried < MAXTRY:
    improved = False
    for t in candidates(best_s):
        tried += 1
        if tried > MAXTRY:
            break
        v = sc(t)
        if v < best:
            best, best_s, improved = v, t, True
            n += 1
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("%s: %d -> %d (%d wraps, %d tries)" % (f, base, best, n, tried))
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write(best_s)
