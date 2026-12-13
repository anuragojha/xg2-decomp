"""permbest.py [JOB...]: for every perm/<job>/ with saved outputs, print the best output's permuter score and its
diff (the permuter only saves results that beat the job's base). Use it to harvest PARTIAL wins: apply a clean
change to the draft by hand, re-score with tools/adiff.py, and rebase the job (8010AAC8: a hoisted pointer local
took it 4 -> 2). Reject hacks: changed return types, moved stores, uninitialised reads, fake branches.
Default: the jobs in perm/ROTATE_JOBS_RUN.txt (or every perm/ dir)."""
import glob, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
jobs = sys.argv[1:]
if not jobs:
    p = os.path.join(ROOT, "perm", "ROTATE_JOBS_RUN.txt")
    jobs = open(p).read().strip().split(",") if os.path.exists(p) else [os.path.basename(d) for d in glob.glob(os.path.join(ROOT, "perm", "*")) if os.path.isdir(d)]
for j in jobs:
    outs = glob.glob(os.path.join(ROOT, "perm", j, "output-*"))
    if not outs:
        continue
    best = min(outs, key=lambda d: int(os.path.basename(d).split("-")[1]))
    print("===== %s  best score %s  (%d outputs)" % (j, os.path.basename(best).split("-")[1], len(outs)))
    diff = os.path.join(best, "diff.txt")
    if os.path.exists(diff):
        lines = [l.rstrip() for l in open(diff, encoding="utf-8", errors="replace") if l.startswith(("+", "-")) and not l.startswith(("+++", "---"))]
        for l in lines[:20]:
            print("   " + l[:150])
        if len(lines) > 20:
            print("   ... %d more changed lines" % (len(lines) - 20))
