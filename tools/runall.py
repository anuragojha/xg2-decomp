"""runall.py TOOL [MAXSCORE]: run one rewrite tool over every draft listed in perm/SCORES.txt (score order,
0 < score <= MAXSCORE), logging improvements to perm/RUNALL_<tool>.txt. Use for a one-off sweep of a new tool."""
import os, re, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable
t = sys.argv[1]
MAXS = int(sys.argv[2]) if len(sys.argv) > 2 else 400
LOG = os.path.join(ROOT, "perm", "RUNALL_%s.txt" % os.path.splitext(os.path.basename(t))[0])


def score(f):
    r = subprocess.run([PY, "tools/adiff.py", f], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


rows = [l.split() for l in open(os.path.join(ROOT, "perm", "SCORES.txt")) if l.strip()]
for sc, f in rows:
    if not (0 < int(sc) <= MAXS) or not os.path.exists(os.path.join(ROOT, f)):
        continue
    a = os.path.basename(f)[:8]
    if any(os.path.exists(os.path.join(ROOT, "src", b, a + ".c")) for b in ("funcs", "overlay_0", "overlay_1", "overlay_2")):
        continue
    s0 = score(f)
    subprocess.run([PY, t, f], cwd=ROOT, capture_output=True, text=True)
    s1 = score(f)
    with open(LOG, "a", encoding="utf-8") as fh:
        fh.write("%s %s %d -> %d%s\n" % (time.strftime("%H:%M:%S"), f, s0, s1, "  MATCH" if s1 == 0 else ""))
with open(LOG, "a", encoding="utf-8") as fh:
    fh.write("DONE\n")
