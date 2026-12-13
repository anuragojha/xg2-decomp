"""postinc.py FILE: for each 'for (...; ...; v++[, ...])' loop, try moving 'v++' out of the increment list and into
the LAST '[v]' in the loop body ('f(&a[v]);' -> 'f(&a[v++]);'). Also tries the same for a trailing 'v++;' statement
at the end of a loop body. Behaviour is identical as long as nothing after that last use reads v (checked
textually: the last '[v]' must be in the body's final statement). 80134C30 went 42 -> 34 with
'func_800EED20(&D_8016B850[vol++])': GCC then schedules the pointer-giv increments before the call.
Writes FILE back on improvement. Metric VT_TOOL (default tools/adiff.py)."""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmppi%d.c" % os.getpid()


def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, CC_TAG="_pi%d" % os.getpid()))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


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


def match_paren(s, i):
    d = 0
    for j in range(i, len(s)):
        if s[j] == "(":
            d += 1
        elif s[j] == ")":
            d -= 1
            if d == 0:
                return j
    return -1


def last_stmt_start(body):
    """index in body where the final top-level statement begins (after the previous ';' or '}' at depth 0)."""
    b = body.rstrip()
    d = 0
    for j in range(len(b) - 2, -1, -1):
        c = b[j]
        if c in ")]}":
            if c == "}" and d == 0:
                return j + 1
            d += 1
        elif c in "([{":
            d -= 1
        elif c == ";" and d == 0:
            return j + 1
    return 0


def candidates(s):
    out = []
    for m in re.finditer(r"\bfor\s*\(", s):
        p0 = m.end() - 1
        p1 = match_paren(s, p0)
        if p1 < 0:
            continue
        hdr = s[p0 + 1:p1]
        parts = hdr.split(";")
        if len(parts) != 3:
            continue
        incs = [x.strip() for x in parts[2].split(",")]
        bo = s.find("{", p1)
        if bo < 0 or s[p1 + 1:bo].strip():
            continue
        bc = match_brace(s, bo)
        body = s[bo + 1:bc]
        if re.search(r"\bcontinue\b", body):
            continue
        ls = last_stmt_start(body)
        last = body[ls:]
        for k, inc in enumerate(incs):
            im = re.fullmatch(r"(\w+)\+\+", inc)
            if not im:
                continue
            v = im.group(1)
            hits = [h for h in re.finditer(r"\[\s*%s\s*\]" % re.escape(v), last)]
            if not hits:
                continue
            # v must not appear in last statement after that use
            h = hits[-1]
            if re.search(r"\b%s\b" % re.escape(v), last[h.end():]):
                continue
            new_last = last[:h.start()] + "[%s++]" % v + last[h.end():]
            new_incs = incs[:k] + incs[k + 1:]
            new_hdr = parts[0] + ";" + parts[1] + "; " + ", ".join(new_incs)
            t = s[:p0 + 1] + new_hdr + s[p1:bo + 1] + body[:ls] + new_last + s[bc:]
            out.append(("for:%s@%d" % (v, m.start()), t))
    # trailing 'v++;' as last statement of a loop body
    for m in re.finditer(r"\n(\s*)(\w+)\+\+;\n(\s*)\}", s):
        v = m.group(2)
        before = s[:m.start()]
        b2 = before.rstrip()
        if not b2.endswith(";"):
            continue
        seg_start = max(b2.rfind(";", 0, len(b2) - 1), b2.rfind("{"), b2.rfind("}")) + 1
        before = b2
        seg = before[seg_start:]
        hits = list(re.finditer(r"\[\s*%s\s*\]" % re.escape(v), seg))
        if not hits:
            continue
        h = hits[-1]
        if re.search(r"\b%s\b" % re.escape(v), seg[h.end():]):
            continue
        t = before[:seg_start] + seg[:h.start()] + "[%s++]" % v + seg[h.end():] + "\n" + m.group(3) + "}" + s[m.end():]
        out.append(("stmt:%s@%d" % (v, m.start()), t))
    return out


s = open(path, encoding="utf-8").read()
base = sc(s)
best, best_s, tag = base, s, None
improved = True
while improved:
    improved = False
    for name, t in candidates(best_s):
        v = sc(t)
        if v < best:
            best, best_s, tag, improved = v, t, name, True
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("%s: %d -> %d%s" % (f, base, best, " (%s)" % tag if tag else ""))
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write(best_s)
