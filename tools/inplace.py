"""inplace.py FILE: try `LHS = V * E;` -> `V *= E; LHS = V;` (also V + E, V - E, V / E, E * V) when V is a local
whose next textual use is a plain reassignment at the same or outer indentation and the statement is not inside a loop."""
import os, re, shutil, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liveness  # shared conservative liveness (else/case/goto/loop aware)
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiffn.py")
path = os.path.join(ROOT, f)
shutil.copy(path, path + ".ip_orig")
lines = open(path, encoding="utf-8").read().split("\n")
tmp = os.path.splitext(f)[0] + "__tmpq%d.c" % os.getpid()
# collect local scalar names
names = set()
for l in lines:
    m = re.match(r"^\s+(?:f32|s32|u32|s16|u16|f64) ([\w, ]+);\s*$", l)
    if m:
        names.update(x.strip() for x in m.group(1).split(","))


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    mm = re.findall(r"aligned diff count: (\d+)", r.stdout + r.stderr)
    return int(mm[-1]) if mm else 99999


def ind(l):
    return len(l) - len(l.lstrip(" "))


def in_loop(ls, i):
    cur = ind(ls[i])
    for k in range(i - 1, -1, -1):
        l = ls[k]
        if l.strip() and ind(l) < cur and l.rstrip().endswith("{"):
            cur = ind(l)
            if re.match(r"\s*(for|while|do)\b", l) or re.match(r"\s*\}\s*while", l):
                return True
            if re.match(r"^\w", l):
                return False
    return False


def dead_after(ls, i, v):
    rx = re.compile(r"(?<![\w.>])%s\b" % re.escape(v))
    for k in range(i + 1, len(ls)):
        if rx.search(ls[k]):
            m = re.match(r"^(\s*)%s = (.*);\s*$" % re.escape(v), ls[k])
            return bool(m) and ind(ls[k]) <= min(ind(x) for x in ls[i:k + 1] if x.strip()) and not any(re.match(r"^\s*\}?\s*else\b", x) for x in ls[i + 1:k]) and not rx.search(m.group(2))
    return True



_dead_after_local = dead_after


def dead_after(ls, i, v, *a, **kw):
    return _dead_after_local(ls, i, v, *a, **kw) and liveness.dead_after_line(ls, i, v)

cands = []
for i, l in enumerate(lines):
    m = re.match(r"^(\s*)([\w\[\]\.\->]+) = (\w+) ([-+*/]) (.+);\s*$", l)
    if m and m.group(3) in names and m.group(2) != m.group(3) and "?" not in m.group(5):
        cands.append((i, m.group(1), m.group(2), m.group(3), m.group(4), m.group(5)))
    m = re.match(r"^(\s*)([\w\[\]\.\->]+) = (.+) \* (\w+);\s*$", l)
    if m and m.group(4) in names and m.group(2) != m.group(4) and "?" not in m.group(3) and not re.search(r"[-+/]", m.group(3)):
        cands.append((i, m.group(1), m.group(2), m.group(4), "*", m.group(3)))
best = score(lines)
print("base", best, "cands", len(cands), flush=True)
offset = 0
for (i, sp_, lhs, v, op, e) in cands:
    i += offset
    if in_loop(lines, i) or not dead_after(lines, i, v):
        continue
    ls = lines[:i] + ["%s%s %s= %s;" % (sp_, v, op, e), "%s%s = %s;" % (sp_, lhs, v)] + lines[i + 1:]
    s = score(ls)
    if s < best:
        best, lines = s, ls
        offset += 1
        open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
        print(best, "line", i + 1, v, flush=True)
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
