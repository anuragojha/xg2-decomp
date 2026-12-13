"""funcbisect.py [FRAMES]: find which draft breaks the functional ROM (docs/PLAN.md Phase 2).

Runs the original ROM once to get reference screenshots at FRAMES (default "1200,1800,2400,3000"), then
bisects the set of linkable drafts: build with FUNCTIONAL_ONLY=<half>, boot it in mupen64plus
(tools/emushots.py), and call the build bad if it takes fewer screenshots than the reference (froze or
crashed). Screenshots are not compared: load timing shifts with any code change. Repeats until one draft is left, then reports it.
Assumes one culprit; rerun after fixing it to find the next."""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import emushots  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, "build", "bisect")


def linked_drafts():
    """drafts the full functional build links (unmatched, not skipped)."""
    import glob
    env = {k: v for k, v in os.environ.items() if k != "FUNCTIONAL_ONLY"}
    r = subprocess.run([sys.executable, "tools/build.py", "--functional", "--out", os.path.join(WORK, "all.z64")],
                       cwd=ROOT, capture_output=True, text=True, env=env)
    skipped = {l.strip().split("/")[1][:8].upper() for l in r.stdout.splitlines()
               if l.startswith("  ") and "/" in l and ".c:" in l}
    have = {os.path.basename(f)[:8].upper() for f in glob.glob(os.path.join(ROOT, "src", "*", "*.c"))}
    return sorted(k for k in build.best_drafts() if k not in skipped and k not in have)


def good(addrs, frames, ref):
    rom = os.path.join(WORK, "t.z64")
    if os.path.exists(rom):
        os.remove(rom)  # never boot a stale ROM (2026-12-05: a failed build silently re-tested the previous one)
    env = dict(os.environ, FUNCTIONAL_ONLY=",".join(addrs))
    r = subprocess.run([sys.executable, "tools/build.py", "--functional", "--out", rom], cwd=ROOT,
                       capture_output=True, text=True, env=env)
    if r.returncode or not os.path.exists(rom):
        sys.exit("build failed for %s:\n%s" % (",".join(addrs), (r.stdout + r.stderr)[-1500:]))
    files, log = emushots.run(rom, os.path.join(WORK, "run"), frames, timeout=240)
    # only freezes/crashes count: any code change re-packs the compressed code blocks, load times shift and
    # the attract demo is then a few frames off, so later screenshots never match pixel-for-pixel (2026-12-05)
    return len(files) >= len(ref)


def main():
    frames = sys.argv[1] if len(sys.argv) > 1 else "1200,1800,2400,3000"
    os.makedirs(WORK, exist_ok=True)
    ref, _ = emushots.run(os.path.join(ROOT, "baserom.us.z64"), os.path.join(WORK, "ref"), frames)
    cand = linked_drafts()
    print("reference: %d shots; %d linked drafts" % (len(ref), len(cand)), flush=True)
    if good(cand, frames, ref):
        print("all drafts together reach the reference: nothing to bisect")
        return
    while len(cand) > 1:
        half = cand[:len(cand) // 2]
        rest = cand[len(cand) // 2:]
        if not good(half, frames, ref):
            cand = half
        elif not good(rest, frames, ref):
            cand = rest
        else:
            print("each half alone is fine: the failure needs drafts from both halves: %s | %s" % (half, rest))
            return
        print("  narrowed to %d: %s" % (len(cand), ",".join(cand)), flush=True)
    print("CULPRIT: %s (%s)" % (cand[0], build.best_drafts()[cand[0]]))


if __name__ == "__main__":
    main()
