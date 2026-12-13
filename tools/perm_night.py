"""Pick the jobs for an unattended tools/perm_rotate.py run and write them to perm/ROTATE_NIGHT.txt.

Takes the perm/<job> dirs of unmatched functions whose current draft is close (perm/SCORES.txt from
tools/scoreall.py, aligned diff <= MAX_ALIGNED), leaves out:
- jobs that have already had MAX_HOURS of permuter time (perm/ROTATE_LOG.txt) - they are stuck: the
  remaining difference needs a person (or a narrowed search with PERM macros), not more random tries;
- plain <ADDR> jobs (old drafts from the first queue) when the address has newer variants;
and orders the rest closest first, then least tried. usage: perm_night.py [max_aligned=60] [max_hours=6]"""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
MAX_ALIGNED = int(sys.argv[1]) if len(sys.argv) > 1 else 60
MAX_HOURS = float(sys.argv[2]) if len(sys.argv) > 2 else 6


def matched(a):
    return any(os.path.exists(f"src/{s}/{a}.c") for s in ("funcs", "overlay_0", "overlay_1", "overlay_2"))


def minutes_spent():
    """permuter minutes per job from the rotation log (start -> rotate / exited / ZERO)"""
    spent, open_, prev, day = collections.Counter(), {}, None, 0
    if not os.path.exists("perm/ROTATE_LOG.txt"):
        return spent
    for line in open("perm/ROTATE_LOG.txt", errors="ignore"):
        m = re.match(r"(\d\d):(\d\d):(\d\d) (\w+) (\S+)", line)
        if not m:
            continue
        t = int(m.group(1)) * 3600 + int(m.group(2)) * 60 + int(m.group(3))
        if prev is not None and t < prev - 3600:
            day += 86400  # the log has times only: past midnight
        prev = t
        t += day
        what, job = m.group(4), m.group(5)
        if what == "start":
            open_[job] = t
        elif what in ("rotate", "exited", "ZERO") and job in open_:
            spent[job] += (t - open_.pop(job)) / 60
        elif what == "stopped":
            open_.clear()
    return spent


aligned = {}
for line in open("perm/SCORES.txt"):
    sc, f = line.split()
    a = os.path.basename(f)[:8]
    aligned[a] = min(int(sc), aligned.get(a, 10**9))
spent = minutes_spent()
by_addr = collections.defaultdict(list)
for d in os.listdir("perm"):
    if os.path.exists(os.path.join("perm", d, "base.c")):
        by_addr[d[:8].upper()].append(d)
jobs, stuck = [], []
for a, ds in by_addr.items():
    if matched(a) or not (0 < aligned.get(a, 10**9) <= MAX_ALIGNED):
        continue
    for d in ds:
        if d == a and len(ds) > 1:
            continue
        if spent[d] >= MAX_HOURS * 60:
            stuck.append((aligned[a], d, spent[d]))
            continue
        jobs.append((aligned[a], spent[d], d))
jobs.sort()
open("perm/ROTATE_NIGHT.txt", "w").write(",".join(d for _, _, d in jobs))
print(f"{len(jobs)} jobs -> perm/ROTATE_NIGHT.txt (closest first):")
print("  " + " ".join(f"{d}({al})" for al, _, d in jobs))
print(f"left out, already had {MAX_HOURS:g} h or more (look at these by hand): " +
      " ".join(f"{d}({al}, {m / 60:.0f} h)" for al, d, m in sorted(stuck)))
