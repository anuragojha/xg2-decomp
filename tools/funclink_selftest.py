"""funclink_selftest.py: prove tools/funclink.py links correctly by linking every MATCHED src/ function with it
(no masks) and requiring the result to equal the original bytes exactly, jump tables included.
Prints failures and a summary; exit 1 on any mismatch that is not an expected LinkError."""
import glob
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import cc  # noqa: E402
import funclink  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    os.chdir(ROOT)
    ctx = os.path.join(ROOT, "include", "common.h")
    ok = bad = skipped = 0
    for name, src, asm, ram, _, _ in build.BLOCKS:
        img = open(os.path.join("extracted", name + ".bin"), "rb").read()
        files = sorted(glob.glob(os.path.join("src", src, "*.c")))
        for s, obj, err in cc.build(files, ctx, "-O2 -ffast-math"):
            func = int(os.path.basename(s)[:8], 16)
            slot = cc.target_size(func) or 0
            if err or not slot:
                skipped += 1
                continue
            try:
                code, patches = funclink.link(s, obj, img, ram, func, slot)
            except funclink.LinkError as e:
                skipped += 1
                print("SKIP %s: %s" % (s, e))
                continue
            want = img[func - ram:func - ram + len(code)]
            mism = [k for k in range(len(code) // 4) if code[4 * k:4 * k + 4] != want[4 * k:4 * k + 4]]
            for (addr, body) in patches:
                o = addr - ram
                if img[o:o + len(body)] != body:
                    mism.append(("jt", hex(addr)))
            if mism:
                bad += 1
                print("MISMATCH %s: %s" % (s, mism[:6]))
            else:
                ok += 1
    print("selftest: %d identical, %d mismatched, %d skipped" % (ok, bad, skipped))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
