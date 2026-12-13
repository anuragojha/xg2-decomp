#!/usr/bin/env python3
"""List unmatched overlay functions by size. usage: todo_ov.py overlay_N [N] [minsize]"""
import glob, os, sys
o = sys.argv[1]; N = int(sys.argv[2]) if len(sys.argv) > 2 else 30; mn = int(sys.argv[3]) if len(sys.argv) > 3 else 8
done = set(os.path.basename(f)[:8] for f in glob.glob(f"src/{o}/*.c"))
rows = [l.split() for l in open(f"asm/{o}/index.tsv").readlines()[1:]]
import re
try:
    skip = set(re.findall(r"\b([0-9A-F]{8})\b", (open("docs/skip.txt").read() + (open("docs/skip_pending.txt").read() if os.path.exists("docs/skip_pending.txt") else "") + (open("docs/skip_dl.txt").read() if os.path.exists("docs/skip_dl.txt") else ""))))
except FileNotFoundError:
    skip = set()
rows = [r for r in rows if r[0] not in done and r[0] not in skip and int(r[1]) > mn]
rows.sort(key=lambda r: int(r[1]))
print(len(rows), "remaining")
for r in rows[:N]:
    print(r[0], r[1], "jal=" + r[2])
