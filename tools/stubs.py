#!/usr/bin/env python3
"""Match every unmatched 8-byte `jr $ra; nop` function as an empty C function.
usage: stubs.py"""
import glob, os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
made = []
for b in ("overlay_0", "overlay_1", "overlay_2", "funcs"):
    done = {os.path.basename(f)[:8] for f in glob.glob(f"src/{b}/*.c")}
    for line in open(f"asm/{b}/index.tsv").readlines()[1:]:
        r = line.split()
        if r[0] in done or r[1] != "8":
            continue
        body = [x.strip() for x in open(f"asm/{b}/func_{r[0]}.s").read().splitlines()[5:] if x.strip()]
        if body == ["jr $ra", "nop"]:
            p = f"src/{b}/{r[0]}.c"
            open(p, "w").write(f"void func_{r[0]}(void) {{\n}}\n")
            made.append(p)
if not made:
    sys.exit("no stubs")
out = subprocess.run([sys.executable, "tools/cc.py"] + made, capture_output=True, text=True).stdout
bad = [l for l in out.splitlines() if "MATCH" not in l]
for p in made:
    if any(os.path.basename(p) in l for l in bad):
        os.remove(p)
print(len(made) - len(bad), "stubs matched;", len(bad), "failed")
print("\n".join(bad[:5]))
