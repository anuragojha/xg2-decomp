"""Variant tester: vt.py FILE VARS.py [apply_index]
VARS.py defines V = [ [(old, new), ...], ... ]  (each variant = list of replacements applied to FILE)
Prints adiffn score of each variant; with apply_index, writes that variant into FILE."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
ns = {}
exec(open(sys.argv[2], encoding="utf-8").read(), ns)
V = ns["V"]
src = open(os.path.join(ROOT, f), encoding="utf-8").read()
base, ext = os.path.splitext(f)


def score(path):
    r = subprocess.run([sys.executable, os.environ.get("VT_TOOL","tools/adiffn.py"), path], cwd=ROOT, capture_output=True, text=True)
    m = re.findall(r"aligned diff count: (\d+)", r.stdout + r.stderr)
    return m[-1] if m else "?"


if len(sys.argv) > 3:
    k = int(sys.argv[3])
    t = src
    for o, n in V[k]:
        if o not in t:
            print("MISSING:", o[:60]); sys.exit(1)
        t = t.replace(o, n)
    open(os.path.join(ROOT, f), "w", encoding="utf-8", newline="\n").write(t)
    print("applied", k, score(f))
    sys.exit(0)
print("base", score(f))
for k, v in enumerate(V):
    t = src
    miss = [o for o, n in v if o not in t]
    if miss:
        print(k, "MISSING", miss[0][:60]); continue
    for o, n in v:
        t = t.replace(o, n)
    p = base + "__tmpv%d" % os.getpid() + ext
    open(os.path.join(ROOT, p), "w", encoding="utf-8", newline="\n").write(t)
    print(k, score(p))
try:
    os.remove(os.path.join(ROOT, base + "__tmpv%d" % os.getpid() + ext))
except OSError:
    pass
