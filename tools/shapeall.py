"""shapeall.py: adiff vs adiffr (registers stripped) for every tracked draft (drafts/**.c -> build/...).
adiffr 0 = pure register-allocation tie; sorted by adiffr."""
import glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def cnt(tool, rel, tag):
    env = dict(os.environ, CC_TAG=tag)
    r = subprocess.run([sys.executable, tool, rel], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else None

def run(a):
    i, rel = a
    return rel, cnt("tools/adiff.py", rel, "_sa%d" % i), cnt("tools/adiffr.py", rel, "_sa%d" % i)

files = []
for f in glob.glob(os.path.join(ROOT, "drafts", "**", "*.c"), recursive=True):
    rel = os.path.relpath(f, os.path.join(ROOT, "drafts")).replace("\\", "/")
    b = "build/" + rel
    if os.path.exists(os.path.join(ROOT, b)):
        files.append(b)
files += sys.argv[1:]
with ThreadPoolExecutor(int(os.environ.get("J", "12"))) as ex:
    res = list(ex.map(run, enumerate(files)))
res = [r for r in res if r[1] is not None and r[2] is not None]
res.sort(key=lambda r: (r[2], r[1]))
for rel, a, n in res:
    print(f"{n:5d} {a:5d} {rel}")
