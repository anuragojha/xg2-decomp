"""funcaudit2.py: behaviour audit of every best draft against the original function (functional build,
docs/PLAN.md Phase 2). Per draft, reports the differences found by
  - tools/funcprint.py   calls, global loads/stores/addresses, float constants by value, small immediates
  - tools/paramsave.py   which parameters are kept alive across calls
  - 8/16-bit truncation counts (sign/zero extension: sll/sra 24, sll/sra 16, andi 0xFF/0xFFFF)
Register allocation and scheduling do not show up. Every reported difference is a lead, not proof: check the
draft by hand (e.g. 800BF7B8, 800AD77C, 8004DC24, 8014B768 were real bugs; GCC's CSE of a reloaded constant is
not). Drafts that grew are linked into a padded image so they can still be compared."""
import collections
import glob
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import cc  # noqa: E402
import funclink  # noqa: E402
import funcprint  # noqa: E402
import paramsave  # noqa: E402


def extfeats(c):
    f = collections.Counter()
    for k in range(len(c) // 4):
        w, = struct.unpack_from(">I", c, 4 * k)
        if w >> 26 == 0 and (w & 0x3F) in (0, 2, 3):
            sa = (w >> 6) & 31
            if sa in (16, 24):
                f["%s %d" % ({0: "sll", 2: "srl", 3: "sra"}[w & 0x3F], sa)] += 1
        elif w >> 26 == 0x0C and (w & 0xFFFF) in (0xFF, 0xFFFF):
            f["andi 0x%X" % (w & 0xFFFF)] += 1
    return f


def audit(addr, src, ctx):
    func = int(addr, 16)
    blk = [b for b in build.BLOCKS if b[3] <= func][-1]
    ram = blk[3]
    img = open(os.path.join(build.ROOT, "extracted", blk[0] + ".bin"), "rb").read()
    slot = cc.target_size(func)
    big = img + b"\0" * 0x8000
    code = None
    for s, obj, err in cc.build([src], ctx, "-O2 -ffast-math"):
        if err:
            return ["compile error"]
        try:
            code, _ = funclink.link(s, obj, big, ram, func, slot + 0x4000)
        except funclink.LinkError as e:
            return ["link error: %s" % e]
    orig = img[func - ram:func - ram + slot]
    out = []
    A, B = funcprint.fingerprint(orig, func, img, ram), funcprint.fingerprint(code, func, img, ram)
    for k in sorted(set(A) | set(B)):
        if len(A.get(k, [])) != len(B.get(k, [])):
            out.append("%s: %d vs %d" % (k, len(A.get(k, [])), len(B.get(k, []))))
    sa, sb = paramsave.saved_params(orig), paramsave.saved_params(code)
    if sa != sb:
        out.append("params kept: %s vs %s" % (sorted(sa), sorted(sb)))
    fa, fb = extfeats(orig), extfeats(code)
    for k in sorted(set(fa) | set(fb)):
        if fa[k] != fb[k]:
            out.append("%s: %d vs %d" % (k, fa[k], fb[k]))
    return out


def main():
    os.chdir(build.ROOT)
    ctx = os.path.join(build.ROOT, "include", "common.h")
    have = {os.path.basename(f)[:8].upper() for f in glob.glob(os.path.join("src", "*", "*.c"))}
    only = set(a.upper() for a in sys.argv[1:])
    clean = 0
    for addr, src in sorted(build.best_drafts().items()):
        if addr in have or (only and addr not in only):
            continue
        r = audit(addr, src, ctx)
        if r:
            print("== %s (%s)  [original vs draft]" % (addr, src))
            for x in r:
                print("   " + x)
        else:
            clean += 1
    print("%d drafts with no fingerprint difference" % clean)


if __name__ == "__main__":
    main()
