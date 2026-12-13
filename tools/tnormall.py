"""tnormall.py: for every tracked draft (drafts/**.c -> build/...), report aligned diff count and the
count after normalising $t0-$t3 (reload round-robin noise). Big gaps = closer than the score suggests."""
import glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def run(rel):
    env = dict(os.environ, CC_TAG="_tn%d" % (abs(hash(rel)) % 100000))
    r = subprocess.run([sys.executable, "tools/adiff.py", rel], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    if not m:
        return rel, None, None
    n = 0
    cur = None
    blocks = []
    for ln in r.stdout.splitlines():
        if ln.startswith("---"):
            cur = [[], []]; blocks.append(cur)
        elif ln.startswith("  T ") and cur:
            cur[0].append(re.sub(r"\$t[0-3]\b", "$tX", ln[4:]))
        elif ln.startswith("  M ") and cur:
            cur[1].append(re.sub(r"\$t[0-3]\b", "$tX", ln[4:]))
    for t, mm in blocks:
        if t != mm:
            n += max(len(t), len(mm))
    return rel, int(m.group(1)), n

files = []
for f in glob.glob(os.path.join(ROOT, "drafts", "**", "*.c"), recursive=True):
    rel = os.path.relpath(f, os.path.join(ROOT, "drafts")).replace("\\", "/")
    b = os.path.join("build", rel)
    if os.path.exists(os.path.join(ROOT, b)):
        files.append(b)
with ThreadPoolExecutor(int(os.environ.get("J", "12"))) as ex:
    res = list(ex.map(run, files))
res = [r for r in res if r[1] is not None]
res.sort(key=lambda r: r[2])
for rel, a, n in res:
    flag = "  <==" if n < a else ""
    print(f"{n:5d} {a:5d} {rel}{flag}")
