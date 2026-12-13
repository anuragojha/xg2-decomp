#!/usr/bin/env python3
"""Run decomp-permuter over every near miss in docs/skip.txt + docs/skip_pending.txt
that names a build/ file, smallest current diff first.
usage: perm_queue.py [minutes_per_function=20] [jobs=4] [results_file=perm/RESULTS.txt] [max_diff]
- A second, longer pass over stubborn near misses: give a new results file (e.g. perm/RESULTS2.txt)
  so earlier attempts are not skipped, and max_diff to limit it to the smallest diffs.
- Both skip files are re-read before each function, so new near misses join the queue
  without a restart (and the files are never held open).
- On timeout the whole permuter process tree is killed (no orphaned workers).
- Score-0 results are verified with tools/cc.py, listed in perm/RESULTS.txt and
  harvested into src/ by tools/perm_harvest.py.
Runs locally; costs no Claude credit. Safe to stop and restart (done ones are skipped)."""
import glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable
mins = float(sys.argv[1]) if len(sys.argv) > 1 else 20
jobs = sys.argv[2] if len(sys.argv) > 2 else "4"
os.chdir(ROOT)
results = sys.argv[3] if len(sys.argv) > 3 else os.path.join("perm", "RESULTS.txt")
max_diff = int(sys.argv[4]) if len(sys.argv) > 4 else 10**9
os.makedirs("perm", exist_ok=True)
sys.path.insert(0, os.path.join(ROOT, "tools"))
import clean  # noqa: E402
clean.clean()  # leftovers from earlier/interrupted runs (candidates now delete their own files)
SKIPS = ["docs/skip.txt", "docs/skip_pending.txt"]
score_cache = {}


def matched(addr):
    return bool(glob.glob(f"src/*/{addr}.c"))


def candidates():
    done = open(results).read() if os.path.exists(results) else ""
    out = []
    for p in SKIPS:
        if not os.path.exists(p):
            continue
        for line in open(p).read().splitlines():
            m = re.match(r"([0-9A-F]{8}) .*?(build/\S+\.c)", line)
            if not m or not os.path.exists(m.group(2)) or m.group(1) in done or matched(m.group(1)):
                continue
            out.append((m.group(1), m.group(2)))
    return out


def diff_size(addr, src):
    """Current number of differing instructions (smaller = more likely to permute).
    Uses the alignment-aware count from tools/adiff.py when it is smaller: cc.py counts
    every instruction after a 1-insn shift as different."""
    if (addr, src) not in score_cache:
        r = subprocess.run([PY, "tools/cc.py", src], capture_output=True, text=True)
        m = re.search(r"(\d+) insn differ", r.stdout)
        n = int(m.group(1)) if m else (0 if "MATCH" in r.stdout else 10**6)
        if n > 0:
            a = subprocess.run([PY, "tools/adiff.py", src], capture_output=True, text=True)
            ma = re.search(r"aligned diff count: (\d+)", a.stdout)
            if ma and 0 < int(ma.group(1)) < n:
                n = int(ma.group(1))
        score_cache[(addr, src)] = n
    return score_cache[(addr, src)]


def kill_tree(pid):
    subprocess.run(["taskkill", "/T", "/F", "/PID", str(pid)], capture_output=True)


while True:
    c = [x for x in candidates() if 0 < diff_size(*x) <= max_diff]
    if not c:
        print("queue empty", flush=True)
        break
    c.sort(key=lambda x: diff_size(*x))
    addr, src = c[0]
    print(f"=== {addr} ({src}, {diff_size(addr, src)} insn), {mins} min", flush=True)
    subprocess.run([PY, "tools/perm_setup.py", addr, src])
    p = subprocess.Popen([PY, "toolchain/ext/decomp-permuter/permuter.py", f"perm/{addr}",
                          "--stop-on-zero", f"-j{jobs}"])
    try:
        p.wait(timeout=mins * 60)
    except subprocess.TimeoutExpired:
        pass
    kill_tree(p.pid)
    best = None
    for d in glob.glob(f"perm/{addr}/output-*"):
        try:
            sc = int(open(os.path.join(d, "score.txt")).read().split()[0])
        except (OSError, ValueError, IndexError):
            continue
        if best is None or sc < best[0]:
            best = (sc, d)
    status = "no output"
    if best:
        status = f"best score {best[0]} in {best[1]}"
        if best[0] == 0:
            tmp = os.path.join("perm", addr, f"{addr}.c")  # cc.py wants the address as file name
            body = open(os.path.join(best[1], "source.c")).read()
            # the permuter drops the draft's /* CC_FLAGS: ... */ comment; restore it before verifying
            flags = re.match(r"\s*(/\* CC_FLAGS:[^*]*\*/)", open(src).read())
            if flags and "CC_FLAGS" not in body:
                body = flags.group(1) + "\n" + body
            open(tmp, "w").write(body)
            r = subprocess.run([PY, "tools/cc.py", tmp, "--ctx", os.devnull], capture_output=True, text=True)
            status = ("MATCH (verified) " if "MATCH" in r.stdout
                      else "score 0 but cc.py says: " + r.stdout.strip()[:80] + " ") + best[1]
    with open(results, "a") as f:
        f.write(f"{addr} {status}\n")
    print(addr, status, flush=True)
    if status.startswith("MATCH"):
        subprocess.run([PY, "tools/perm_harvest.py"])
