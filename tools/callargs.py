"""callargs.py DRAFT.c: for every call in the original function and in the linked draft (paired by call order
per target), show which argument registers ($a0-$a3) are written in the few instructions before the jal and in
its delay slot. Flags calls where the original sets an argument register the draft does not (an argument the
draft forgot, or an original that relied on a leftover register value) or vice versa."""
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import cc  # noqa: E402
import funclink  # noqa: E402
import funcprint  # noqa: E402
import mipsdis  # noqa: E402

AREG = {4: "a0", 5: "a1", 6: "a2", 7: "a3"}


def calls(code, base, window=12):
    out = collections.defaultdict(list)
    n = len(code) // 4
    words = [struct.unpack_from(">I", code, 4 * k)[0] for k in range(n)]
    for k, w in enumerate(words):
        if w >> 26 != 0x03:
            continue
        tgt = ((w & 0x3FFFFFF) << 2) | 0x80000000
        written = set()
        # delay slot + preceding instructions back to the previous call or branch target-ish boundary
        idx = [k + 1] + list(range(k - 1, max(-1, k - window), -1))
        for j in idx:
            if j >= n:
                continue
            ww = words[j]
            if ww >> 26 == 0x03 and j != k:
                break
            d = funcprint.dest_reg(ww)
            if d in AREG:
                written.add(AREG[d])
        out[tgt].append((base + 4 * k, sorted(written)))
    return out


def main():
    src = sys.argv[1]
    func = int(os.path.basename(src)[:8], 16)
    blk = [b for b in build.BLOCKS if b[3] <= func][-1]
    ram = blk[3]
    img = open(os.path.join(build.ROOT, "extracted", blk[0] + ".bin"), "rb").read()
    slot = cc.target_size(func)
    for s, obj, err in cc.build([src], os.path.join(build.ROOT, "include", "common.h"), "-O2 -ffast-math"):
        code, _ = funclink.link(s, obj, img, ram, func, slot)
    a, b = calls(img[func - ram:func - ram + slot], func), calls(code, func)
    bad = 0
    for tgt in sorted(set(a) | set(b)):
        la, lb = a.get(tgt, []), b.get(tgt, [])
        for i in range(max(len(la), len(lb))):
            x = la[i] if i < len(la) else None
            y = lb[i] if i < len(lb) else None
            if x is None or y is None or x[1] != y[1]:
                bad += 1
                print("func_%08X call #%d: original %s %s | draft %s %s" % (
                    tgt, i, hex(x[0]) if x else "-", x[1] if x else "", hex(y[0]) if y else "-", y[1] if y else ""))
    print("%d call(s) with different argument registers" % bad)


if __name__ == "__main__":
    main()
