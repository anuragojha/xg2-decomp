"""ivptr.py FILE: for each `for (i = 0; i < N; i++) { ... ARR[i].f ... }` loop, try rewriting the ARR[i]
accesses through a pointer induction variable (`{ __typeof__(&ARR[0]) _pN = &ARR[0]; for (...; i++, _pN++)`)
and keep the rewrite when the metric improves. The reverse also matters (80138620 improved by indexing
instead of v++), so a loop that already walks a pointer is left for manual work.
Semantics: skipped when the body assigns i or uses `continue` before ... (continue is fine: the
increment lives in the for header). VT_TOOL selects the metric (default tools/adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
src = open(path, encoding="utf-8").read()
tmp = f[:-2] + "__tmpv%d.c" % os.getpid()


def score(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def loops(s):
    for m in re.finditer(r"for \((\w+) = 0; \1 < ([^;]+); \1\+\+\) \{", s):
        v = m.group(1)
        depth, k = 1, m.end()
        while k < len(s) and depth:
            if s[k] == "{": depth += 1
            elif s[k] == "}": depth -= 1
            k += 1
        yield m.start(), m.end(), k, v, m.group(2)


best = score(src)
print("base", best, flush=True)
n = 0
changed = True
while changed:
    changed = False
    for st, hb, end, v, lim in list(loops(src)):
        body = src[hb:end]
        if re.search(r"\b%s\s*(=(?!=)|\+=|-=|\+\+|--)" % v, body) or re.search(r"(\+\+|--)%s\b" % v, body):
            continue
        arrs = {}
        for a in re.findall(r"([A-Za-z_][\w]*(?:(?:->|\.)[A-Za-z_]\w*)*)\[%s\]" % v, body):
            arrs[a] = arrs.get(a, 0) + 1
        for a, cnt in sorted(arrs.items(), key=lambda x: -x[1]):
            if cnt < 2:
                continue
            n += 1
            p = "_p%d" % n
            nb = re.sub(r"(?<![\w>.])%s\[%s\]\." % (re.escape(a), v), p + "->", body)
            nb = re.sub(r"(?<![\w>.])%s\[%s\]" % (re.escape(a), v), "(*%s)" % p, nb)
            head = "for (%s = 0; %s < %s; %s++, %s++) {" % (v, v, lim, v, p)
            new = "{ __typeof__(&%s[0]) %s = &%s[0]; %s%s }" % (a, p, a, head, nb)
            cand = src[:st] + new + src[end:]
            s = score(cand)
            print("  loop@%d %s[%s] x%d -> %d" % (src[:st].count("\n") + 1, a, v, cnt, s), flush=True)
            if s < best:
                best, src, changed = s, cand, True
                open(path, "w", encoding="utf-8").write(src)
                break
        if changed:
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
