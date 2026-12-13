"""switchcase.py FILE: for every `switch (...) {` with numeric case labels, try adding an empty
`case N: break;` for each missing value N in [0, max+1] (and `default: break;` when absent). GCC builds
the compare tree / jump table from the full label set, so a label with no body still changes the code.
80097F10: `case 0: break;` before `case 1: case 3: ... case 2:` gave the target `==1, <2, ==2, ==3`
compare order (378 -> 370). Greedy; writes FILE back on improvement. Metric VT_TOOL (default adiff)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmps%d.c" % os.getpid()

def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    env = dict(os.environ, CC_TAG="_sw%d" % os.getpid())
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9

def switch_bodies(s):
    for m in re.finditer(r"\bswitch\s*\(", s):
        i = s.index("{", m.end())
        d, j = 0, i
        while j < len(s):
            if s[j] == "{":
                d += 1
            elif s[j] == "}":
                d -= 1
                if d == 0:
                    break
            j += 1
        yield i, j

def variants(s):
    for (i, j) in switch_bodies(s):
        body = s[i:j]
        # only labels at this switch's own depth
        labels = []
        d = 0
        for mm in re.finditer(r"[{}]|\bcase\s+(-?\d+)\s*:|\bdefault\s*:", body):
            t = mm.group(0)
            if t == "{":
                d += 1
            elif t == "}":
                d -= 1
            elif d == 1:
                labels.append((mm.start() + i, mm.group(1)))
        nums = [int(v) for _, v in labels if v is not None]
        if not nums or max(nums) > 64 or min(nums) < -8:
            continue
        ind = re.match(r"[ \t]*", s[s.rfind("\n", 0, labels[0][0]) + 1:]).group(0)
        for v in range(min(0, min(nums)), max(nums) + 2):
            if v in nums:
                continue
            # insert before the first label (in source order) whose value is greater, else before the closing brace
            pos = next((p for p, lv in labels if lv is not None and int(lv) > v), None)
            if pos is None:
                pos = s.rfind("\n", 0, j) + 1
                yield "case %d" % v, s[:pos] + "%scase %d:\n%s    break;\n" % (ind, v, ind) + s[pos:]
            else:
                ls = s.rfind("\n", 0, pos) + 1
                yield "case %d" % v, s[:ls] + "%scase %d:\n%s    break;\n" % (ind, v, ind) + s[ls:]
        if all(lv is not None for _, lv in labels):
            pos = s.rfind("\n", 0, j) + 1
            yield "default", s[:pos] + "%sdefault:\n%s    break;\n" % (ind, ind) + s[pos:]

s = open(path, encoding="utf-8").read()
base = sc(s)
best = base
improved = True
while improved:
    improved = False
    for tag, t in variants(s):
        v = sc(t)
        if v < best:
            print(f"  {tag}: {best} -> {v}", flush=True)
            best, s, improved = v, t, True
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print(f"{f}: {base} -> {best}")
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write(s)
