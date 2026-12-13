"""splitsum.py FILE: for each statement 'v = T1 + T2 + T3;' (v a plain local, three top-level '+' terms, v not used in
the terms), try computing one term into v first:
    v = T1; v = v + T2 + T3;        v = T2; v = T1 + v + T3;        v = T3; v = T1 + T2 + v;
Same value and same evaluation order of the additions (float '+' is only reordered by commutation, never
reassociated), but GCC allocates the partial result to v's pseudo, which moves registers around.
80126450 159->153 and 8010E9EC 31->20 came from permuter outputs of exactly this shape.
Writes FILE back on improvement (greedy, one statement at a time). Metric VT_TOOL (default tools/adiff.py)."""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpss%d.c" % os.getpid()


def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, CC_TAG="_ss%d" % os.getpid()))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


def split_top(expr, op="+"):
    parts, d, cur = [], 0, ""
    i = 0
    while i < len(expr):
        c = expr[i]
        if c in "([":
            d += 1
        elif c in ")]":
            d -= 1
        if d == 0 and c == op and expr[i - 1:i] not in ("+", "-", "e", "E") and expr[i + 1:i + 2] not in ("+", "="):
            parts.append(cur)
            cur = ""
        else:
            cur += c
        i += 1
    parts.append(cur)
    return [p.strip() for p in parts]


STMT = re.compile(r"^([ \t]*)(\w+) = ([^;{}?:]+);[ \t]*$", re.M)


def candidates(s):
    for m in STMT.finditer(s):
        ind, v, e = m.group(1), m.group(2), m.group(3)
        if "-" in re.sub(r"->", "", e) or "," in e:
            continue
        terms = split_top(e)
        if len(terms) != 3 or any(not t for t in terms):
            continue
        if any(re.search(r"\b%s\b" % re.escape(v), t) for t in terms):
            continue
        # only full-width types: a narrow v would truncate the partial sum
        if not re.search(r"\b(f32|float|s32|u32|int)\b[^;(){}]*[\s,*]%s\s*[,;=]" % re.escape(v), s):
            continue
        for k in range(3):
            rest = [("%s" % v if j == k else terms[j]) for j in range(3)]
            new = "%s%s = %s;\n%s%s = %s;" % (ind, v, terms[k], ind, v, " + ".join(rest))
            yield "%s@%d/%d" % (v, m.start(), k), s[:m.start()] + new + s[m.end():]


s = open(path, encoding="utf-8").read()
base = sc(s)
best, best_s, tags = base, s, []
improved = True
while improved:
    improved = False
    for name, t in candidates(best_s):
        v = sc(t)
        if v < best:
            best, best_s, improved = v, t, True
            tags.append(name)
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("%s: %d -> %d%s" % (f, base, best, " (%s)" % ", ".join(tags) if tags else ""))
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write(best_s)
