#!/usr/bin/env python3
"""Copy verified permuter matches into src/ and drop them from docs/skip.txt.
usage: perm_harvest.py   (reads every perm/RESULTS*.txt)"""
import glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.path.insert(0, "tools")
import cc  # noqa

ctx = cc.preprocess(open("include/common.h").read()).strip().splitlines()


def _decl_name(n):
    return getattr(n, "name", None) or getattr(getattr(n, "type", None), "name", None)


def strip_ctx(text):
    """The permuter prints the whole translation unit (common.h included) through
    pycparser. Drop the top-level declarations that common.h already provides."""
    from pycparser import c_parser, c_generator
    p = c_parser.CParser()
    have = {(type(n).__name__, _decl_name(n)) for n in p.parse("\n".join(ctx)).ext}
    ast = p.parse(text)
    ast.ext = [n for n in ast.ext if (type(n).__name__, _decl_name(n)) not in have or _decl_name(n) is None]
    return c_generator.CGenerator().visit(ast)


def block_of(addr):
    for b in ("funcs", "overlay_0", "overlay_1", "overlay_2"):
        if os.path.exists(f"asm/{b}/func_{addr}.s"):
            return b


RESULTS = sorted(glob.glob("perm/RESULTS*.txt"))
if not RESULTS:
    sys.exit(0)
SKIPS = [p for p in ("docs/skip.txt", "docs/skip_pending.txt") if os.path.exists(p)]
skips = {p: open(p).read().splitlines() for p in SKIPS}
done = []
for line in (l for r in RESULTS for l in open(r)):
    m = re.match(r"([0-9A-F]{8}) MATCH \(verified\) (\S+)", line)
    if not m:
        continue
    addr, d = m.group(1), m.group(2)
    blk = block_of(addr)
    dst = f"src/{blk}/{addr}.c"
    if not blk or os.path.exists(dst):
        continue
    body = strip_ctx(open(os.path.join(d, "source.c")).read())
    # re-attach a per-file /* CC_FLAGS: ... */ directive (lost through pycparser) from the draft
    draft = f"build/m2/{addr}.c"
    fm = re.search(r"/\*\s*CC_FLAGS:\s*(.*?)\s*\*/", open(draft).read()) if os.path.exists(draft) else None
    if fm:
        body = fm.group(0) + "\n" + body
    # the permuter's helper functions are plain `inline`, which GCC 2.8 also emits out of line
    # (an extra global symbol in the object); make them static so only the target function is emitted
    body = re.sub(r"(?m)^(\s*)inline ", r"\1static inline ", body)
    open(dst, "w").write(body)
    r = subprocess.run([sys.executable, "tools/cc.py", dst], capture_output=True, text=True)
    if "MATCH" in r.stdout:
        done.append(addr)
        for p in skips:
            skips[p] = [s for s in skips[p] if not s.startswith(addr)]
        print(addr, "harvested ->", dst)
    else:
        os.remove(dst)
        print(addr, "harvest failed:", r.stdout.strip()[:120])
if done:
    for p, lines in skips.items():
        open(p, "w").write("\n".join(lines) + "\n")
print(len(done), "harvested")
