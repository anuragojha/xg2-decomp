import os, re, subprocess, sys, shutil
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable
rows = [l.split() for l in open(os.path.join(ROOT, "perm", "SCORES.txt")) if l.strip()]
jobs = []
for sc, f in rows:
    sc = int(sc)
    if not (0 < sc <= 60):
        continue
    a = os.path.basename(f)[:8]
    if any(os.path.exists(os.path.join(ROOT, "src", b, a + ".c")) for b in ("funcs", "overlay_0", "overlay_1", "overlay_2")):
        continue
    tag = os.path.basename(f)[8:-2].strip("_")
    d = a + "S" + tag
    pd = os.path.join(ROOT, "perm", d)
    if os.path.exists(pd):
        shutil.rmtree(pd)
    r = subprocess.run([PY, "tools/perm_setup.py", d, f], cwd=ROOT, capture_output=True, text=True)
    st = os.path.join(pd, "settings.toml")
    if not os.path.exists(st):
        print("FAIL", d, r.stdout[-200:], r.stderr[-200:]); continue
    t = re.sub(re.escape(d), a, open(st).read(), flags=re.I)
    open(st, "w").write(t)
    jobs.append(d)
open(os.path.join(ROOT, "perm", "ROTATE_JOBS_S.txt"), "w").write(",".join(jobs))
print(len(jobs), ",".join(jobs))
