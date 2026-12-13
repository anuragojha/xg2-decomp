"""save_drafts.py: mirror the active work-in-progress drafts into the tracked drafts/ folder.

build/ is git-ignored, so drafts there have no backup. This copies every draft that docs/skip_pending.txt
points at (build/<dir>/<ADDR>....c) for a function that is not yet matched in src/ to drafts/<dir>/<file>,
and removes drafts/ copies whose function is now matched or no longer listed. drafts/ holds NON-matching C
for reference only; nothing builds from it. Run it before committing at the end of a work session."""
import os, re, shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DR = os.path.join(ROOT, "drafts")
SRC = ("funcs", "overlay_0", "overlay_1", "overlay_2")


def matched(addr):
    return any(os.path.exists(os.path.join(ROOT, "src", b, addr + ".c")) for b in SRC)


want = {}
for l in open(os.path.join(ROOT, "docs", "skip_pending.txt"), encoding="utf-8"):
    m = re.match(r"([0-9A-F]{8})\b", l)
    if not m or matched(m.group(1)):
        continue
    # every build/ path on the line: entries often name a better alternate later ("best build/b38/...")
    for rel in re.findall(r"build/(\S+?\.c)\b", l):
        src = os.path.join(ROOT, "build", rel)
        if os.path.exists(src):
            want[os.path.normpath(os.path.join(DR, rel))] = src

copied = 0
for dst, src in want.items():
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    data = open(src, "rb").read()
    if not os.path.exists(dst) or open(dst, "rb").read() != data:
        open(dst, "wb").write(data)
        copied += 1

removed = 0
for d, _, files in os.walk(DR):
    for n in files:
        p = os.path.normpath(os.path.join(d, n))
        if n.endswith(".c") and p not in want:
            os.remove(p)
            removed += 1
print("drafts: %d tracked, %d updated, %d removed" % (len(want), copied, removed))
