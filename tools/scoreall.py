import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
files = []
for l in open(os.path.join(ROOT, "docs", "skip_pending.txt"), encoding="utf-8"):
    m = re.match(r"([0-9A-F]{8})\s+(build/\S+\.c)", l)
    if m and os.path.exists(os.path.join(ROOT, m.group(2))) and m.group(2) not in files:
        if not any(os.path.exists(os.path.join(ROOT, "src", b, m.group(1) + ".c")) for b in ("funcs", "overlay_0", "overlay_1", "overlay_2")):
            files.append(m.group(2))
res = []
for f in files:
    r = subprocess.run([sys.executable, "tools/adiff.py", f], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    res.append((int(m.group(1)) if m else 99999, f))
res.sort()
open(os.path.join(ROOT, "perm", "SCORES.txt"), "w").write("\n".join("%6d %s" % x for x in res))
print("\n".join("%6d %s" % x for x in res[:40]))
