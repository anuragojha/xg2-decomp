#!/usr/bin/env python3
"""List unmatched game functions by size. usage: todo.py [N] [lo] [hi]"""
import re, sys
N = int(sys.argv[1]) if len(sys.argv) > 1 else 40
LO = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x8004D138
HI = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0x80074E00
import glob, os
done = set(int(x, 16) for x in re.findall(r"func_([0-9A-F]{8})\s*\([^)]*\)\s*\{", open("src/matched_funcs.c").read()))
done |=set(int(os.path.basename(f)[:8], 16) for f in glob.glob("src/funcs/*.c"))
skip = set()
try:
    skip = set(int(x, 16) for x in re.findall(r"\b([0-9A-F]{8})\b", (open("docs/skip.txt").read() + (open("docs/skip_pending.txt").read() if os.path.exists("docs/skip_pending.txt") else "") + (open("docs/skip_dl.txt").read() if os.path.exists("docs/skip_dl.txt") else ""))))
except FileNotFoundError:
    pass
rows = []
for l in open("asm/funcs/index.tsv").readlines()[1:]:
    a, s, j = l.split()
    a = int(a, 16)
    if LO <= a < HI and a not in done and a not in skip:
        rows.append((int(s), a, int(j)))
rows.sort()
print(len(rows), "remaining")
for s, a, j in rows[:N]:
    print(f"{a:08X} {s:5d} jal={j}")
