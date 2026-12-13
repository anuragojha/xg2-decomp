"""paramsave.py [DRAFT.c ...]: compare which incoming argument registers ($a0-$a3) a function copies into
callee-saved registers at entry (`addu $sN, $aK, $zero` in the first instructions) in the original vs the
linked draft. A difference means the draft keeps a different parameter alive across calls than the
original, the signature of a draft that uses the wrong parameter (800BF7B8 tested `m` where the original
tested `p`, which froze the front end). Default: every best draft (perm/SCORES.txt)."""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import cc  # noqa: E402
import funclink  # noqa: E402


def saved_params(code, n=80):
    out = set()
    for k in range(min(n, len(code) // 4)):
        w, = struct.unpack_from(">I", code, 4 * k)
        if w >> 26 == 0 and (w & 0x3F) in (0x21, 0x25):  # addu/or rd, rs, rt
            rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
            src = rs if rt == 0 else (rt if rs == 0 else None)
            if src in (4, 5, 6, 7) and (16 <= rd <= 23 or rd == 30):
                out.add("a%d" % (src - 4))
        elif w >> 26 == 0x2B and (w >> 21) & 31 == 29 and (w >> 16) & 31 in (4, 5, 6, 7):
            out.add("a%d" % (((w >> 16) & 31) - 4))  # spilled to its home slot on the stack (800521BC)
    return out


def main():
    os.chdir(build.ROOT)
    files = sys.argv[1:] or list(build.best_drafts().values())
    ctx = os.path.join(build.ROOT, "include", "common.h")
    have = {os.path.basename(f)[:8].upper() for f in __import__("glob").glob(os.path.join("src", "*", "*.c"))}
    bad = 0
    for s, obj, err in cc.build(files, ctx, "-O2 -ffast-math"):
        func = int(os.path.basename(s)[:8], 16)
        if "%08X" % func in have or err:
            continue
        blk = [b for b in build.BLOCKS if b[3] <= func][-1]
        img = open(os.path.join("extracted", blk[0] + ".bin"), "rb").read()
        slot = cc.target_size(func)
        try:
            code, _ = funclink.link(s, obj, img, blk[3], func, slot)
        except funclink.LinkError as e:
            m = __import__("re").match(r"grew: (\d+)", str(e))
            if not m:
                continue
            code = open(obj + ".o", "rb").read()  # size problem only: fall back to raw .text below
            S, syms, rel = cc.parse_elf(code)
            t = [x for x in S if x["name"] == ".text"][0]
            code = code[t["off"]:t["off"] + t["size"]]
        a = saved_params(img[func - blk[3]:func - blk[3] + slot])
        b = saved_params(code)
        if a != b:
            bad += 1
            print("%s: original saves %s, draft saves %s" % (s, sorted(a), sorted(b)))
    print("%d draft(s) keep different parameters alive" % bad)


if __name__ == "__main__":
    main()
