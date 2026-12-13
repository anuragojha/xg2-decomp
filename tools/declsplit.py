"""declsplit.py FILE: turn leading `TYPE name = expr;` declarations of the function body into
`TYPE name;` plus `name = expr;` statements (same order), so the statement tools can move them.
Keeps the result only when the metric does not get worse. VT_TOOL selects it (default adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
src = open(path, encoding="utf-8").read()
L = src.split("\n")
DI = re.compile(r"^(\s+)((?:const |volatile |unsigned |signed |struct \w+ )*[A-Za-z_]\w*(?:\s*\*+\s*|\s+))(\w+)\s*=\s*(.+);\s*$")


def score(s):
    t = f[:-2] + "__tmps%d.c" % os.getpid()
    open(os.path.join(ROOT, t), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, t], cwd=ROOT, capture_output=True, text=True)
    os.remove(os.path.join(ROOT, t))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


out, i, changed = [], 0, False
while i < len(L):
    out.append(L[i])
    if re.match(r"^\S.*\)\s*\{\s*$", L[i]) and "(" in L[i] and not L[i].startswith(("typedef", "#", "static inline")):
        j = i + 1
        decls, inits = [], []
        while j < len(L):
            m = DI.match(L[j])
            if m and m.group(2).strip() not in ("return",) and "(" not in m.group(2):
                decls.append("%s%s%s;" % (m.group(1), m.group(2), m.group(3)))
                inits.append("%s%s = %s;" % (m.group(1), m.group(3), m.group(4)))
                j += 1
                continue
            if re.match(r"^\s+[A-Za-z_][\w ]*\**\s*\**\s*\w+(\[\w+\])*(,\s*\**\w+(\[\w+\])*)*;\s*$", L[j]) and not re.match(r"^\s+return\b", L[j]):
                decls.append(L[j]); j += 1; continue
            break
        if inits:
            out += decls + [""] + inits
            changed = True
            i = j
            continue
    i += 1
if changed:
    new = "\n".join(out)
    a, b = score(src), score(new)
    print(f, a, "->", b)
    if b <= a:
        open(path, "w", encoding="utf-8", newline="\n").write(new)
else:
    print(f, "no init decls")
