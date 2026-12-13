"""romcheck.py ROM: decompress the four code blocks of a built ROM with the game's own algorithms (tools/lzss.py,
tools/lhuf.py) and report, per block, whether the stored header sizes are sane and where the decoded image
differs from the original extracted block (first differing offsets). For the functional build, compare with
what build.py intended by passing --expect DIR (a directory of NAME.bin images; build.py --dump writes them)."""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build  # noqa: E402
import lhuf  # noqa: E402
import lzss  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def decode_block(rom, romoff):
    fmt, usize, csize = struct.unpack(">4sII", rom[romoff:romoff + 12])
    if fmt == b"LZSS":
        out, _ = lzss.decode(rom, romoff + 12, usize)
    else:
        out, _ = lhuf.decode(rom, romoff + 12, usize)
    return fmt, usize, csize, bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("rom")
    ap.add_argument("--expect")
    a = ap.parse_args()
    rom = open(a.rom, "rb").read()
    base = open(os.path.join(ROOT, "baserom.us.z64"), "rb").read()
    for name, src, asm, ram, romoff, fmt in build.BLOCKS:
        _, _, ocsize = struct.unpack(">4sII", base[romoff:romoff + 12])
        if name in build.OVERLAY_TABLE:  # follow the boot-stub table: a functional build may have moved the block
            romoff = struct.unpack_from(">I", rom, build.OVERLAY_TABLE[name])[0] + 12
        f, usize, csize, out = decode_block(rom, romoff)
        want_p = os.path.join(a.expect, name + ".bin") if a.expect else os.path.join(ROOT, "extracted", name + ".bin")
        want = open(want_p, "rb").read()
        diffs = [i for i in range(0, min(len(out), len(want)), 4) if out[i:i + 4] != want[i:i + 4]]
        print("%s: %s usize=%d csize=%d (slot %d) decoded %d bytes; %d words differ from %s%s" % (
            name, f.decode(), usize, csize, ocsize, len(out), len(diffs), "expected" if a.expect else "original",
            (" first at +0x%X (%08X)" % (diffs[0], ram + diffs[0])) if diffs else ""))


if __name__ == "__main__":
    main()
