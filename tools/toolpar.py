"""toolpar.py TOOL [J] [MAX]: run a per-file rewrite tool (TOOL FILE) over every tracked draft
(drafts/**.c -> build/...) in parallel (J jobs, default 10), skipping drafts with adiff score 0 or > MAX
(default 400). Prints each tool's last line; logs to perm/TOOLPAR_<tool>.txt."""
import glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
tool = sys.argv[1]
J = int(sys.argv[2]) if len(sys.argv) > 2 else 10
MAX = int(sys.argv[3]) if len(sys.argv) > 3 else 400
files = []
for f in glob.glob(os.path.join(ROOT, "drafts", "**", "*.c"), recursive=True):
    rel = os.path.relpath(f, os.path.join(ROOT, "drafts")).replace("\\", "/")
    b = "build/" + rel
    if os.path.exists(os.path.join(ROOT, b)):
        files.append(b)

def run(b):
    env = dict(os.environ, CC_TAG="_tp%d" % (abs(hash(b)) % 99991))
    r = subprocess.run([sys.executable, "tools/adiff.py", b], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    n = int(m.group(1)) if m else 0
    if n == 0 or n > MAX:
        return b + ": skip %d" % n
    r = subprocess.run([sys.executable, tool, b], cwd=ROOT, capture_output=True, text=True, env=dict(os.environ, VT_TOOL=os.environ.get("VT_TOOL", "tools/adiff.py")))
    lines = [l for l in r.stdout.splitlines() if l.strip()]
    return lines[-1] if lines else b + ": no output " + r.stderr[-200:]

log = os.path.join(ROOT, "perm", "TOOLPAR_%s.txt" % os.path.splitext(os.path.basename(tool))[0])
with ThreadPoolExecutor(J) as ex, open(log, "w", encoding="utf-8") as lf:
    for line in ex.map(run, files):
        print(line, flush=True)
        lf.write(line + "\n")
