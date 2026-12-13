import subprocess, sys, re, os, difflib
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
env = dict(os.environ, CC_TAG="_me")
r = subprocess.run([sys.executable, "tools/adiff.py", sys.argv[1]], cwd=ROOT, capture_output=True, text=True, env=env)
blk = []
cur = None
for ln in r.stdout.splitlines():
    if ln.startswith("---"):
        cur = [ln, [], []]; blk.append(cur)
    elif ln.startswith("  T "):
        cur[1].append(re.sub(r"\$t[0-3]", "$tX", ln[4:]))
    elif ln.startswith("  M "):
        cur[2].append(re.sub(r"\$t[0-3]", "$tX", ln[4:]))
for h, t, m in blk:
    if t != m:
        print(h)
        for x in t: print("  T", x)
        for x in m: print("  M", x)
