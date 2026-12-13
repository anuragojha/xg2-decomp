"""blocklocal.py FILE: for `V = expr;` whose value is only used in the following lines of the same block and is dead
afterwards, try `{ T q_ = expr; ...uses with q_... }` (a fresh pseudo / local-alloc candidate). Greedy, keeps improvements."""
import os, re, shutil, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liveness  # shared conservative liveness (else/case/goto/loop aware)
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
maxspan = int(sys.argv[2]) if len(sys.argv) > 2 else 12
tool = os.environ.get("VT_TOOL", "tools/adiffn.py")
path = os.path.join(ROOT, f)
shutil.copy(path, path + ".bl_orig")
lines = open(path, encoding="utf-8").read().split("\n")
tmp = os.path.splitext(f)[0] + "__tmpb%d.c" % os.getpid()
types = {}
for l in lines:
    m = re.match(r"^    (f32|s32|u32|s16|u16|u8|s8) ([\w, ]+);\s*$", l)
    if m:
        for n in m.group(2).split(","):
            types[n.strip()] = m.group(1)


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    mm = re.findall(r"aligned diff count: (\d+)", r.stdout + r.stderr)
    return int(mm[-1]) if mm else 99999


def ind(l):
    return len(l) - len(l.lstrip(" "))


def rx(v):
    return re.compile(r"(?<![\w.>])%s\b" % re.escape(v))


def loop_start(ls, i):
    cur = ind(ls[i])
    for k in range(i - 1, -1, -1):
        l = ls[k]
        if l.strip() and ind(l) < cur and l.rstrip().endswith("{"):
            cur = ind(l)
            if re.match(r"\s*(for|while|do)\b", l):
                return k
            if re.match(r"^\w", l):
                return None
    return None


def try_at(ls, i):
    m = re.match(r"^(\s*)(\w+) = (.+);\s*$", ls[i])
    if not m or m.group(2) not in types:
        return None
    v, sp_, e = m.group(2), m.group(1), m.group(3)
    r = rx(v)
    if r.search(e):
        return None
    d = len(sp_)
    last = None
    for k in range(i + 1, min(len(ls), i + 1 + maxspan)):
        if ls[k].strip() and ind(ls[k]) < d:
            break
        if ls[k].strip().startswith("}") and ind(ls[k]) == d:
            break
        if r.search(ls[k]):
            mm = re.match(r"^\s*%s = (.*);\s*$" % re.escape(v), ls[k])
            if mm and ind(ls[k]) == d and not r.search(mm.group(1)):
                break
            last = k
    if last is None:
        return None
    # last must end a statement at depth d (not inside an unfinished nested block)
    depth = 0
    for k in range(i, last + 1):
        depth += ls[k].count("{") - ls[k].count("}")
    if depth != 0:
        return None
    # dead after: next occurrence after last is a plain assignment at indent <= d, or none
    cur_min, mixed = d, False
    for k in range(last + 1, len(ls)):
        l = ls[k]
        if l.strip():
            if ind(l) < cur_min:
                cur_min = ind(l)
            if re.match(r"^\s*\}?\s*else\b", l) and ind(l) < d:
                mixed = True
        if r.search(l):
            mm = re.match(r"^\s*%s = (.*);\s*$" % re.escape(v), l)
            if not (mm and not mixed and ind(l) <= cur_min and not r.search(mm.group(1))):
                return None
            break
    ls0 = loop_start(ls, i)
    if ls0 is not None and any(r.search(ls[k]) for k in range(ls0, i)):
        return None
    if not liveness.dead_after_line(ls, last, v):
        return None
    q = "q_%d" % i
    body = ["    " + r.sub(q, ls[k]) for k in range(i + 1, last + 1)]
    return ls[:i] + [sp_ + "{", sp_ + "    %s %s = %s;" % (types[v], q, e)] + body + [sp_ + "}"] + ls[last + 1:]


best = score(lines)
print("base", best, flush=True)
i = 0
while i < len(lines):
    ls = try_at(lines, i)
    if ls is not None:
        s = score(ls)
        if s < best:
            best, lines = s, ls
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
            print(best, "line", i + 1, flush=True)
    i += 1
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
