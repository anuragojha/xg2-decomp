"""ifswap.py FILE: greedy search that inverts if/else statements: `if (C) {A} else {B}` -> `if (!(C)) {B} else {A}`.
Only plain else blocks (not else-if chains) whose braces sit at the same indentation. Writes FILE back (FILE.is_orig)."""
import os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiffn.py")
path = os.path.join(ROOT, f)
shutil.copy(path, path + ".is_orig")
lines = open(path, encoding="utf-8").read().split("\n")
tmp = os.path.splitext(f)[0] + "__tmpi%d.c" % os.getpid()


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    mm = re.findall(r"aligned diff count: (\d+)", r.stdout + r.stderr)
    return int(mm[-1]) if mm else 99999


def find_ifs(ls):
    out = []
    for i, l in enumerate(ls):
        m = re.match(r"^(\s*)(?:\} else )?if \((.*)\) \{$", l)
        if not m:
            continue
        ind = m.group(1)
        # find else at same indent
        def closer(x):
            return ls[x].startswith(ind + "}") and (len(ls[x]) == len(ind) + 1 or ls[x][len(ind) + 1] in " ;")
        j = i + 1
        while j < len(ls) and not closer(j):
            j += 1
        if j >= len(ls) or ls[j] != ind + "} else {":
            continue
        k = j + 1
        while k < len(ls) and not closer(k):
            k += 1
        if k >= len(ls) or ls[k] != ind + "}":
            continue
        out.append((i, j, k, m.group(2), l.startswith(ind + "} else if")))
    return out


def invert(c):
    c = c.strip()
    m = re.match(r"^(.*?) (==|!=|<|>|<=|>=) (.*)$", c)
    if m and "&&" not in c and "||" not in c and "?" not in c:
        op = {"==": "!=", "!=": "==", "<": ">=", ">": "<=", "<=": ">", ">=": "<"}[m.group(2)]
        if "f" in m.group(3) or "." in m.group(3):  # float compare: keep ! form (NaN semantics differ)
            return "!(%s)" % c
        return "%s %s %s" % (m.group(1), op, m.group(3))
    if c.startswith("!(") and c.endswith(")"):
        return c[2:-1]
    return "!(%s)" % c


best = score(lines)
print("base", best, flush=True)
changed = True
while changed:
    changed = False
    for (i, j, k, c, eif) in find_ifs(lines):
        ind = re.match(r"^(\s*)", lines[j]).group(1)
        head = lines[i][: lines[i].index("if (")]
        A = lines[i + 1:j]
        B = lines[j + 1:k]
        ls = lines[:i] + [head + "if (%s) {" % invert(c)] + B + [ind + "} else {"] + A + lines[k:]
        s = score(ls)
        if s < best:
            best, lines, changed = s, ls, True
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
            print(best, "line", i + 1, flush=True)
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
