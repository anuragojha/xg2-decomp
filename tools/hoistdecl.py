"""hoistdecl.py FILE: move scalar/pointer declarations from nested blocks (`T v;` / `T v = e;`) to the
function's top-level declarations, turning initialisers into `v = e;` statements, so the web/copy/
inline tools (which only see function-scope locals) can work on them. Only names declared once
in the function are moved. Keeps the result if the metric (VT_TOOL, default adiff.py) does not get
worse; pass --force to keep it regardless."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
force = "--force" in sys.argv
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
src = open(path, encoding="utf-8").read()
L = src.split("\n")
TY = r"(?:(?:const |volatile |unsigned |signed |struct \w+ )*(?:s8|u8|s16|u16|s32|u32|s64|u64|f32|f64|int|char|[A-Z]\w*)\s*\**)"
ND = re.compile(r"^(\s+)(%s)(?<=[\s\*])([a-z_]\w*)\s*(?:=\s*(.+))?;\s*$" % TY)


def score(s):
    t = f[:-2] + "__tmph%d.c" % os.getpid()
    open(os.path.join(ROOT, t), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, t], cwd=ROOT, capture_output=True, text=True)
    os.remove(os.path.join(ROOT, t))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


start = next((k for k, x in enumerate(L) if re.match(r"^\S.*\)\s*\{\s*$", x) and not x.startswith(("typedef", "struct"))), None)
if start is None:
    print("no function"); sys.exit(0)
# end of top-level declarations
top = start + 1
while top < len(L) and (ND.match(L[top]) and len(ND.match(L[top]).group(1)) == 4 or not L[top].strip() or re.match(r"^    \w[\w\s\*,\[\]]*;\s*$", L[top])):
    top += 1
names = {}
for k in range(start + 1, len(L)):
    m = ND.match(L[k])
    if m:
        names.setdefault(m.group(3), []).append(k)
def movable(k):
    m = ND.match(L[k])
    if not m or len(m.group(1)) <= 4 or len(names.get(m.group(3), [])) != 1:
        return None
    if re.search(r"(?<![.>\w])%s\b" % re.escape(m.group(3)), " ".join(L[start + 1:top])):
        return None
    return m


# C89: declarations sit at the start of a block, so a run of declarations is moved all-or-nothing
# (turning one into a statement would leave the rest after a statement)
moves = []
k = top
while k < len(L):
    m0 = ND.match(L[k])
    isdecl = lambda x: ND.match(x) or re.match(r"^\s+\w[\w\s\*,\[\]]*;\s*$", x) and not re.match(r"^\s+(return|break|continue|goto)\b", x)
    if m0 and len(m0.group(1)) > 4:
        j = k
        while j < len(L) and isdecl(L[j]) and len(L[j]) - len(L[j].lstrip()) == len(m0.group(1)):
            j += 1
        run = [(q, movable(q)) for q in range(k, j)]
        if all(mm is not None for _, mm in run):
            moves.extend(run)
        k = j
        continue
    k += 1
if not moves:
    print(f, "nothing to hoist"); sys.exit(0)
out = list(L)
decls = []
for k, m in reversed(moves):
    decls.append("    %s %s;" % (m.group(2).strip(), m.group(3)))
    if m.group(4) is not None:
        out[k] = "%s%s = %s;" % (m.group(1), m.group(3), m.group(4).strip())
    else:
        out[k] = None
out = out[:top] + list(reversed(decls)) + out[top:]
new = "\n".join(x for x in out if x is not None)
a, b = score(src), score(new)
print(f, a, "->", b, "(%d hoisted)" % len(moves))
if b <= a or force:
    open(path, "w", encoding="utf-8", newline="\n").write(new)
