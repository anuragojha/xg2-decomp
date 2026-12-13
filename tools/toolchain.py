"""toolchain.py FILE... : run the standard rewrite-tool chain over the given drafts (each tool runs on all
files in parallel, tools in sequence), then print before/after adiff. Use for newly tracked drafts."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
TOOLS = ["protofix", "externfix", "freshblock", "webren", "roleswap", "forinc", "copyvar", "constvar", "blocklocal",
         "mergevar", "typeswap", "declsplit", "inplace", "ternif", "elseret", "retshape", "globvar", "globptr",
         "loopform", "tempinline", "sinkstmt", "freshblock", "webren"]
files = sys.argv[1:]

def score(f):
    env = dict(os.environ, CC_TAG="_tc%d" % (abs(hash(f)) % 99991))
    r = subprocess.run([sys.executable, "tools/adiff.py", f], capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9

before = {f: score(f) for f in files}
for t in TOOLS:
    with ThreadPoolExecutor(min(12, len(files))) as ex:
        list(ex.map(lambda f: subprocess.run([sys.executable, "tools/%s.py" % t, f], capture_output=True, text=True, timeout=7200, env=dict(os.environ, VT_TOOL=os.environ.get("TC_METRIC", "tools/adiff.py"))), files))
    print("done", t, flush=True)
for f in files:
    print(f, before[f], "->", score(f))
