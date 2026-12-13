"""forinc.py FILE: permute the comma lists in every `for (INIT; COND; INC)` header (INIT and INC separately,
one header at a time, greedy). 8014548C: `for (...; i++, e++)` -> `e++, i++` puts the pointer biv
increment before the counter, which decides the delay-slot fill (bnel ... addiu e, 20) and giv order;
the for-init order decides the order of the preheader setup. Writes FILE back on improvement.
Metric VT_TOOL (default tools/adiff.py)."""
import itertools, os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpf%d.c" % os.getpid()

def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    env = dict(os.environ, CC_TAG="_fi%d" % os.getpid())
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9

def split_top(s):
    out, d, cur = [], 0, ""
    for ch in s:
        if ch in "([{":
            d += 1
        elif ch in ")]}":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur.strip()); cur = ""
        else:
            cur += ch
    out.append(cur.strip())
    return out

HDR = re.compile(r"for \(([^;]*);([^;]*);([^)]*(?:\([^)]*\)[^)]*)*)\)")
s = open(path, encoding="utf-8").read()
base = sc(s)
best = base
improved = True
while improved:
    improved = False
    for m in list(HDR.finditer(s)):
        for part in (1, 3):
            items = split_top(m.group(part))
            if len(items) < 2 or len(items) > 4:
                continue
            for perm in itertools.permutations(items):
                if list(perm) == items:
                    continue
                new = (" " if part == 3 and m.group(3).startswith(" ") else "") + ", ".join(perm)
                if part == 1:
                    hdr = "for (%s;%s;%s)" % (", ".join(perm), m.group(2), m.group(3))
                else:
                    hdr = "for (%s;%s;%s)" % (m.group(1), m.group(2), new)
                t = s[:m.start()] + hdr + s[m.end():]
                v = sc(t)
                if v < best:
                    print(f"  {m.group(0)} -> {hdr}: {v}", flush=True)
                    best, s, improved = v, t, True
                    break
            if improved:
                break
        if improved:
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print(f"{f}: {base} -> {best}")
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write(s)
