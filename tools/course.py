"""course.py: does the game go the same in two builds whose memory pools are laid out differently?

The replay tests' fingerprint counts the game's memory by address, so a change that moves things in the pool
changes every reference from the first read, whether or not anything plays differently. With XG2_FP_NOPOOL=1
(port/src/testmode.cpp) the fingerprint leaves the pool out; what is left (the game's own variables) only
changes when the game goes differently.

  py -I tools/course.py TAG [NAME ...]    run the replays (all, or the named ones) in the built port with
                                          XG2_FP_NOPOOL=1; fingerprints go to builds/scratch/course/TAG/NAME.fp
  py -I tools/course.py --diff TAG1 TAG2  per replay: the same, or the first read where the two sets differ

Use: run it with one TAG on the build before a change (git stash, build), with another on the build after,
then --diff. 2026-12-10 (the pool laid out as the N64's, docs/PLAN.md): 3 of 17 replays the same, 14 different
from their first dead end on."""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
D = os.path.join(ROOT, "builds", "scratch", "course")

def lines(p):
    return [l.split() for l in open(p) if l.strip() and l[0].isdigit()]

if len(sys.argv) < 2:
    sys.exit(__doc__)
if sys.argv[1] == "--diff":
    a, b = sys.argv[2], sys.argv[3]
    out = open(os.path.join(D, "diff_%s_%s.txt" % (a, b)), "w")
    for f in sorted(os.listdir(os.path.join(D, a))):
        pa, pb = os.path.join(D, a, f), os.path.join(D, b, f)
        if not os.path.exists(pb):
            out.write("%s: not in %s\n" % (f, b)); continue
        la, lb = lines(pa), lines(pb)
        first = next((i for i in range(min(len(la), len(lb))) if la[i] != lb[i]), None)
        if first is None and len(la) == len(lb):
            out.write("%-10s same (%d reads)\n" % (f[:-3], len(la)))
        elif first is None:
            out.write("%-10s same for %d reads, then lengths differ (%d, %d)\n" % (f[:-3], min(len(la), len(lb)), len(la), len(lb)))
        else:
            out.write("%-10s differs from read %s of %d\n" % (f[:-3], la[first][0], len(la)))
    out.close()
    sys.stdout.write(open(out.name).read())
    sys.exit(0)

import replay_test as rt
tag = sys.argv[1]
os.makedirs(os.path.join(D, tag), exist_ok=True)
for name, spec in rt.replays(sys.argv[2:]):
    env = dict(rt.env_for(spec), XG2_FP_NOPOOL="1")
    fp = os.path.join(D, tag, name + ".fp")
    rt.run_game(env, fp, rt.pak_for(name))
    sys.stdout.write("%s: %d reads\n" % (name, len(lines(fp)) if os.path.exists(fp) else -1)); sys.stdout.flush()
