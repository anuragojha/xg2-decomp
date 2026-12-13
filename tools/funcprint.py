"""funcprint.py DRAFT.c: compare the 'fingerprint' of a linked draft with the original function, to find
behaviour bugs in drafts that do not match byte-for-byte (docs/PLAN.md Phase 2).

Fingerprint items (counted, order ignored): call targets (jal), global addresses formed by lui/lo pairs, with
whether they are loaded, stored or address-taken, and immediates of andi/ori/slti/sltiu/addiu-with-$zero.
Register choice and scheduling do not affect it. Items that occur a different number of times are printed with
their counts and the instruction offsets in each version."""
import collections
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import cc  # noqa: E402
import funclink  # noqa: E402
import mipsdis  # noqa: E402

LOADS = {0x20: "lb", 0x21: "lh", 0x23: "lw", 0x24: "lbu", 0x25: "lhu", 0x31: "lwc1", 0x35: "ldc1"}
STORES = {0x28: "sb", 0x29: "sh", 0x2B: "sw", 0x39: "swc1", 0x3D: "sdc1"}


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


def dest_reg(w):
    """GPR written by instruction w (None if none / not tracked)."""
    op = w >> 26
    if op == 0:
        return (w >> 11) & 31
    if op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F) or op in LOADS and op not in (0x31, 0x35):
        return (w >> 16) & 31
    if op == 0x03:
        return 31
    if op == 0x11 and ((w >> 21) & 31) == 0:  # mfc1
        return (w >> 16) & 31
    return None


def fingerprint(code, base, img=None, ram=0):
    items = collections.defaultdict(list)
    his = {}
    for k in range(len(code) // 4):
        w, = struct.unpack_from(">I", code, 4 * k)
        op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        if op == 0x03:
            items["call %08X" % (((w & 0x3FFFFFF) << 2) | 0x80000000)].append(k)
        elif op == 0x0F:
            his[rt] = imm << 16
            continue
        elif rs in his and (op in LOADS or op in STORES or op == 0x09):
            a = (his[rs] + s16(imm)) & 0xFFFFFFFF
            kind = LOADS.get(op) or STORES.get(op) or "addr"
            if op in (0x31, 0x35) and img is not None and ram <= a < ram + len(img):
                v = struct.unpack_from(">f" if op == 0x31 else ">d", img, a - ram)[0]
                items["%s const %r" % (kind, v)].append(k)
            else:
                items["%s %08X" % (kind, a)].append(k)
        elif op in (0x0C, 0x0D, 0x0A, 0x0B) or (op == 0x09 and rs == 0):
            name = {0x0C: "andi", 0x0D: "ori", 0x0A: "slti", 0x0B: "sltiu", 0x09: "li"}[op]
            items["%s %d" % (name, s16(imm) if op in (0x09, 0x0A) else imm)].append(k)
        d = dest_reg(w)
        if d is not None:
            his.pop(d, None)
    return items


def main():
    src = sys.argv[1]
    func = int(os.path.basename(src)[:8], 16)
    blk = [b for b in build.BLOCKS if b[3] <= func][-1]
    ram = blk[3]
    img = open(os.path.join(build.ROOT, "extracted", blk[0] + ".bin"), "rb").read()
    slot = cc.target_size(func)
    for s, obj, err in cc.build([src], os.path.join(build.ROOT, "include", "common.h"), "-O2 -ffast-math"):
        code, _ = funclink.link(s, obj, img, ram, func, slot)
    orig = img[func - ram:func - ram + slot]
    pool = funclink._main_image()  # constants may live in main's pool too
    full = img
    a, b = fingerprint(orig, func, full, ram), fingerprint(code, func, full, ram)
    keys = sorted(set(a) | set(b))
    n = 0
    for key in keys:
        if len(a.get(key, [])) != len(b.get(key, [])):
            n += 1
            print("%-22s original %2d x at %s | draft %2d x at %s" % (
                key, len(a.get(key, [])), [hex(func + 4 * i) for i in a.get(key, [])][:6],
                len(b.get(key, [])), [hex(func + 4 * i) for i in b.get(key, [])][:6]))
    print("%d differing fingerprint items" % n)


if __name__ == "__main__":
    main()
