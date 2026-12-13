"""pipeline.py [MAXSCORE]: run the source-rewrite tools over every pending draft (docs/skip_pending.txt),
lowest aligned score first, repeating each file's tool cycle until a full cycle gives nothing.
Log: perm/PIPELINE_LOG.txt. Stop: create perm/PIPELINE_STOP. Matches are NOT committed automatically;
a file reaching 0 is logged as MATCH for try.py."""
import os, re, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable
MAXS = int(sys.argv[1]) if len(sys.argv) > 1 else 400
LOG = os.path.join(ROOT, "perm", "PIPELINE_LOG.txt")
STOP = os.path.join(ROOT, "perm", "PIPELINE_STOP")
TOOLS = [
    ("tools/loopren.py", {}),
    ("tools/webren.py", {}),
    ("tools/copyvar.py", {}),
    ("tools/constvar.py", {}),
    ("tools/retshape.py", {}),
    ("tools/sinkstmt.py", {}),
    ("tools/ternif.py", {}),
    ("tools/loopform.py", {}),
    ("tools/elseret.py", {}),
    ("tools/mergevar.py", {}),
    ("tools/globvar.py", {}),
    ("tools/globptr.py", {}),
    ("tools/tempinline.py", {}),
    ("tools/tempinline.py", {"TI_MULTI": "1"}),
    ("tools/addrinline.py", {}),
    ("tools/slide.py", {}),
    ("tools/storeorder.py", {}),
    ("tools/insertsearch.py", {}),
    ("tools/adjswap.py", {}),
    ("tools/ifswap.py", {}),
    ("tools/pairsearch.py", {"PS_MAXSCORE": "80"}),   # slow: only on drafts at or under 80
]


def log(s):
    with open(LOG, "a", encoding="utf-8") as f:
        f.write(time.strftime("%H:%M:%S ") + s + "\n")


def score(f):
    r = subprocess.run([PY, "tools/adiff.py", f], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def drafts():
    out = []
    for l in open(os.path.join(ROOT, "docs", "skip_pending.txt"), encoding="utf-8"):
        m = re.match(r"([0-9A-F]{8})\s+(build/\S+\.c)", l)
        if not m or not os.path.exists(os.path.join(ROOT, m.group(2))):
            continue
        if any(os.path.exists(os.path.join(ROOT, "src", b, m.group(1) + ".c")) for b in ("funcs", "overlay_0", "overlay_1", "overlay_2")):
            continue
        if m.group(2) not in out:
            out.append(m.group(2))
    return out


DESC = len(sys.argv) > 2 and sys.argv[2] == "desc"
CLAIM = os.path.join(ROOT, "perm", "pipeline_claims")
os.makedirs(CLAIM, exist_ok=True)


def claim(f):
    p = os.path.join(CLAIM, f.replace("/", "_"))
    try:
        fd = os.open(p, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
        os.close(fd)
        return True
    except FileExistsError:
        return False


fs = [(score(f), f) for f in drafts()]
fs = sorted((x for x in fs if 0 < x[0] <= MAXS), reverse=DESC)
log("start %d files%s" % (len(fs), " (desc)" if DESC else ""))
for s0, f in fs:
    if not claim(f):
        continue
    s0 = score(f)
    cur = s0
    while True:
        before = cur
        for t, extra in TOOLS:
            if os.path.exists(STOP):
                log("stopped"); sys.exit(0)
            if "PS_MAXSCORE" in extra and cur > int(extra["PS_MAXSCORE"]):
                continue
            env = dict(os.environ, VT_TOOL="tools/adiff.py", **extra)
            try:
                subprocess.run([PY, t, f], cwd=ROOT, capture_output=True, text=True, timeout=3600, env=env)
            except subprocess.TimeoutExpired:
                log("%s %s timeout" % (f, t))
            s = score(f)
            if s < cur:
                log("%s %s%s %d -> %d" % (f, t, " MULTI" if extra else "", cur, s))
                cur = s
            if cur == 0:
                log("MATCH %s" % f)
                break
        if cur == 0 or cur >= before:
            break
    log("%s done %d -> %d" % (f, s0, cur))
log("DONE")
