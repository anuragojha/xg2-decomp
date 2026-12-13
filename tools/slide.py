"""slide.py FILE: slide single `x = expr;` statements up/down through neighbouring simple statements
(including calls) and keep the best-scoring position. This is how 800FE40C's last diff fell
(`r = 1` belongs after the call). Safety: x must be a plain identifier not mentioned on the lines it
crosses; expr may only use literals and plain identifiers not assigned on those lines; when expr reads
any identifier (not just literals) it may not cross calls. VT_TOOL selects the metric (default adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
L = open(path, encoding="utf-8").read().split("\n")
tmp = f[:-2] + "__tmpl%d.c" % os.getpid()
AS = re.compile(r"^(\s+)([a-z_]\w*) = ([^;{}]+);\s*$")
KW = {"if", "else", "for", "while", "do", "switch", "case", "default", "return", "break", "continue", "goto"}


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def simple(line, ind):
    if not line.startswith(ind) or line[len(ind):len(ind) + 1].isspace():
        return False
    t = line.strip()
    if not t.endswith(";") or "{" in t or "}" in t or t.endswith(":"):
        return False
    w = re.match(r"[A-Za-z_]\w*", t)
    return not (w and w.group(0) in KW)


def ok_cross(line, lhs, ids, pure):
    if re.search(r"(?<![.>\w])%s\b" % re.escape(lhs), line):
        return False
    for v in ids:
        if re.search(r"\b%s\s*([-+*/|&^]?=(?!=)|\+\+|--)" % re.escape(v), line) or re.search(r"(\+\+|--)%s\b" % re.escape(v), line):
            return False
    if not pure and re.search(r"\w\s*\(", line):
        return False
    return True


best = score(L)
print("base", best, flush=True)
improved = True
while improved and best > 0:
    improved = False
    for i in range(len(L)):
        m = AS.match(L[i])
        if not m:
            continue
        ind, lhs, rhs = m.groups()
        pm = re.match(r"^-?(func_8007B5A8|func_80079DB8|func_8007B768|func_80079F28|sqrtf)\(([^()]*)\)( \* [\d.e+-]+f?)?$", rhs.strip())
        if pm:
            if re.search(r"->|\[|\.(?!\d)", pm.group(2)):
                continue
            ids = [x for x in re.findall(r"\b[A-Za-z_]\w*\b", pm.group(2))]
            pure = True  # pure math callee: may cross other statements/calls that leave its args alone
        else:
            if re.search(r"->|\[|\(|\.|\*\s*\w", rhs):
                continue
            ids = [x for x in re.findall(r"\b[A-Za-z_]\w*\b", rhs) if not re.match(r"^\d", x)]
            pure = not ids
        cands = []
        k = i
        while k - 1 >= 0 and simple(L[k - 1], ind) and ok_cross(L[k - 1], lhs, ids, pure):
            k -= 1
            cands.append(k)
        k = i
        while k + 1 < len(L) and simple(L[k + 1], ind) and ok_cross(L[k + 1], lhs, ids, pure):
            k += 1
            cands.append(k)
        bestc = None
        for c in cands:
            t = L[:i] + L[i + 1:]
            t.insert(c, L[i])
            s = score(t)
            if s < best and (bestc is None or s < bestc[0]):
                bestc = (s, t)
        if bestc:
            best, L, improved = bestc[0], bestc[1], True
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
            print(best, "moved", lhs, flush=True)
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
