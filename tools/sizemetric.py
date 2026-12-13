"""sizemetric.py FILE: size metric for the functional build, in the same output format as tools/adiff.py
("aligned diff count: N") so the behaviour-preserving search tools (dowhile.py, paramcopy.py, splitsum.py,
postinc.py, xyzorder.py, declsearch.py) can be pointed at it with VT_TOOL=tools/sizemetric.py.

N = how many bytes the linked draft is over its original slot, under the best of build.py's FUNCTIONAL_FLAGS,
divided by 4 (0 = fits). Used on functional variants (build/m2/ADDR_fn.c) of drafts that are too big to link."""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import cc  # noqa: E402
import funclink  # noqa: E402


def size_over(src):
    func = int(re.search(r"([0-9A-Fa-f]{8})", os.path.basename(src)).group(1), 16)
    blk = [b for b in build.BLOCKS if b[3] <= func][-1]
    ram = blk[3]
    img = open(os.path.join(build.ROOT, "extracted", blk[0] + ".bin"), "rb").read()
    slot = cc.target_size(func)
    big = img + b"\0" * 0x8000
    best = None
    for fl in build.FUNCTIONAL_FLAGS:
        for s, obj, err in cc.build([src], os.path.join(build.ROOT, "include", "common.h"), fl):
            if err or not obj or not os.path.exists(obj + ".o"):
                continue
            try:
                code, _ = funclink.link(s, obj, big, ram, func, slot + 0x4000)
            except funclink.LinkError:
                continue
            over = max(0, len(code) - slot)
            best = over if best is None else min(best, over)
        if best == 0:
            break
    return best


if __name__ == "__main__":
    os.chdir(build.ROOT)
    v = size_over(sys.argv[1])
    print("aligned diff count: %d" % (999999 if v is None else v // 4))
