"""Round-robin decomp-permuter over perm/<dir> jobs: SLOTS concurrent, each for SLICE seconds.
usage: perm_rotate.py JOB,JOB,...  or  perm_rotate.py @FILE (a file of comma- or space-separated jobs,
e.g. perm/ROTATE_NIGHT.txt from tools/perm_night.py). Settings: ROT_SLOTS (5), ROT_J (6 workers each),
ROT_SLICE (1200 s). A job that reaches score 0 (output-0-*) is dropped from the rotation and logged as ZERO.
Jobs listed in perm/ROTATE_JOBS.txt are added while running. Stop by creating perm/ROTATE_STOP
(queue_stop.bat does). Log: perm/ROTATE_LOG.txt; each job's output: perm/<job>.rot.log."""
import os, subprocess, sys, time, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable
PERM = os.path.join(ROOT, "toolchain", "ext", "decomp-permuter", "permuter.py")
arg = sys.argv[1]
if arg.startswith("@"):
    JOBS = open(arg[1:]).read().replace(",", " ").split()
else:
    JOBS = arg.split(",")
SLOTS = int(os.environ.get("ROT_SLOTS", "5"))
SLICE = int(os.environ.get("ROT_SLICE", "1200"))
J = int(os.environ.get("ROT_J", "6"))
LOG = os.path.join(ROOT, "perm", "ROTATE_LOG.txt")
STOP = os.path.join(ROOT, "perm", "ROTATE_STOP")
env = dict(os.environ)
env["PATH"] = os.path.join(ROOT, "toolchain", "shim") + os.pathsep + env["PATH"]

def log(s):
    with open(LOG, "a") as f:
        f.write(time.strftime("%H:%M:%S ") + s + "\n")

def best(d):
    sc = [int(os.path.basename(p).split("-")[1]) for p in glob.glob(os.path.join(ROOT, "perm", d, "output-*"))]
    return min(sc) if sc else None

def kill(p):
    subprocess.run(["taskkill", "/PID", str(p.pid), "/T", "/F"], capture_output=True)

queue = list(JOBS)
running = {}
JOBFILE = os.path.join(ROOT, "perm", "ROTATE_JOBS.txt")
seen = set(JOBS)
log("begin %d jobs, %d at a time, %d workers each, %d min each turn" % (len(JOBS), SLOTS, J, SLICE // 60))
while True:
    if os.path.exists(STOP):
        for d, (p, t) in running.items():
            kill(p)
        log("stopped")
        break
    if os.path.exists(JOBFILE):
        for d in open(JOBFILE).read().split():
            if d not in seen:
                seen.add(d); queue.insert(0, d); log("added %s" % d)
    if not queue and not running:
        time.sleep(30)
        continue
    while queue and len(running) < SLOTS:
        d = queue.pop(0)
        if best(d) == 0:
            continue
        # matched by hand meanwhile (src/<seg>/<ADDR>.c exists): don't spend a slot on it
        if any(os.path.exists(os.path.join(ROOT, "src", s, d[:8].upper() + ".c")) for s in ("funcs", "overlay_0", "overlay_1", "overlay_2")):
            log("skip %s (matched)" % d)
            continue
        out = open(os.path.join(ROOT, "perm", d + ".rot.log"), "w")
        p = subprocess.Popen([PY, PERM, os.path.join(ROOT, "perm", d), "-j%d" % J, "--stop-on-zero"],
                             stdout=out, stderr=subprocess.STDOUT, env=env, cwd=ROOT)
        running[d] = (p, time.time())
        log("start %s best=%s" % (d, best(d)))
    time.sleep(15)
    for d in list(running):
        p, t = running[d]
        b = best(d)
        if b == 0:
            kill(p); del running[d]; log("ZERO %s" % d)
        elif p.poll() is not None:
            # ended by itself: a job that fails at once (its base does not compile) is dropped; one that ran a
            # while (a worker crashed, or it was killed from outside) gets another turn later
            del running[d]
            if time.time() - t > 120:
                queue.append(d)
                log("exited %s best=%s (requeued)" % (d, b))
            else:
                log("exited %s best=%s (failed at start, dropped; see perm/%s.rot.log)" % (d, b, d))
        elif time.time() - t > SLICE:
            kill(p); del running[d]; queue.append(d); log("rotate %s best=%s" % (d, b))
