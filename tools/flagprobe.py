"""flagprobe.py MAXSCORE: for each unmatched draft in perm/SCORES.txt with 0 < aligned <= MAXSCORE, compile it
with each candidate extra flag (CC_EXTRA_FLAGS) and report any flag that lowers the aligned score. Tests the
hypothesis that some stuck near-misses come from source files built with different options. Read-only."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
mx = int(sys.argv[1])
FLAGS = os.environ.get("FP_FLAGS", "").split("|") if os.environ.get("FP_FLAGS") else [
    "-O1", "-O3", "-fforce-addr", "-fno-force-addr", "-fno-strength-reduce", "-fno-schedule-insns",
    "-fno-schedule-insns2", "-fschedule-insns", "-fno-expensive-optimizations", "-fno-rerun-cse-after-loop",
    "-fno-rerun-loop-opt", "-fno-cse-follow-jumps", "-fno-cse-skip-blocks", "-fno-gcse", "-fno-thread-jumps",
    "-fno-delayed-branch", "-fno-defer-pop", "-fno-peephole", "-fno-caller-saves", "-fno-regmove",
    "-fno-inline", "-fomit-frame-pointer", "-fno-omit-frame-pointer", "-funroll-loops", "-fno-move-all-movables",
    "-fno-reduce-all-givs", "-fno-common", "-ffloat-store", "-fno-fast-math", "-g", "-mgp32", "-mips2",
    "-fno-function-cse", "-fstrict-aliasing", "-fno-strict-aliasing", "-fno-crossjumping", "-fno-jump-tables",
]


def score(f, extra):
    env = dict(os.environ)
    if extra:
        env["CC_EXTRA_FLAGS"] = extra
    else:
        env.pop("CC_EXTRA_FLAGS", None)
    r = subprocess.run([sys.executable, "tools/adiff.py", f], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


rows = [l.split() for l in open(os.path.join(ROOT, "perm", "SCORES.txt")) if l.strip()]
for sc, f in rows:
    if not (0 < int(sc) <= mx):
        continue
    b = score(f, "")
    hits = []
    for fl in FLAGS:
        s = score(f, fl)
        if s < b:
            hits.append("%s=%d" % (fl, s))
    print("%-40s base %4d  %s" % (f, b, " ".join(hits) or "-"), flush=True)
