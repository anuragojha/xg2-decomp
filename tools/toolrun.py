"""toolrun.py TOOL[,TOOL...] [MAXSCORE]: run the given rewrite tools over every pending draft that the
current pipeline pass has already finished (a `<file> done` line after the last `start` in
perm/PIPELINE_LOG.txt), lowest score first, so it never edits a file a pipeline worker holds. Polls for newly
finished files until none are left and the pipeline logged DONE. Log: perm/TOOLRUN_LOG.txt."""
import os, re, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable
tools = sys.argv[1].split(",")
MAXS = int(sys.argv[2]) if len(sys.argv) > 2 else 400
LOG = os.path.join(ROOT, "perm", "TOOLRUN_LOG.txt")


def log(s):
    with open(LOG, "a", encoding="utf-8") as f:
        f.write(time.strftime("%H:%M:%S ") + s + "\n")


def score(f):
    r = subprocess.run([PY, "tools/adiff.py", f], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def finished():
    L = open(os.path.join(ROOT, "perm", "PIPELINE_LOG.txt"), encoding="utf-8").read().split("\n")
    st = max((i for i, l in enumerate(L) if " start " in l), default=0)
    first = st
    while first > 0 and " start " in L[first - 1]:
        first -= 1
    out, done = [], False
    for l in L[first:]:
        m = re.match(r"^\S+ (build/\S+\.c) done (\d+) -> (\d+)", l)
        if m and 0 < int(m.group(3)) <= MAXS:
            out.append((int(m.group(3)), m.group(1)))
        if l.endswith(" DONE"):
            done = True
    return sorted(out), done


did = set()
log("start %s" % ",".join(tools))
while True:
    fs, done = finished()
    todo = [f for s, f in fs if f not in did and os.path.exists(os.path.join(ROOT, f))
            and not any(os.path.exists(os.path.join(ROOT, "src", b, os.path.basename(f)[:8] + ".c"))
                        for b in ("funcs", "overlay_0", "overlay_1", "overlay_2"))]
    if not todo:
        if done:
            break
        time.sleep(120)
        continue
    f = todo[0]
    did.add(f)
    s0 = score(f)
    for t in tools:
        subprocess.run([PY, t, f], cwd=ROOT, capture_output=True, text=True)
        s = score(f)
        if s < s0:
            log("%s %s %d -> %d" % (f, t, s0, s))
            s0 = s
        if s0 == 0:
            log("MATCH %s" % f)
            break
log("DONE")
