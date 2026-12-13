#!/usr/bin/env python3
"""Decompress the main code block (LZSS at ROM 0x162C) to extracted/code_main.bin.

Usage: python tools/extract_code.py [baserom.us.z64]
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import lhuf  # noqa: E402
import lzss  # noqa: E402
import struct  # noqa: E402

CODE_BLOCK_ROM = 0x162C
OVERLAY_ROM = (0x2CBB4, 0x3D994, 0x54C24)  # LHUF blocks


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "baserom.us.z64"
    rom = open(path, "rb").read()
    usize, csize = lzss.read_block(rom, CODE_BLOCK_ROM)
    out, end = lzss.decode(rom, CODE_BLOCK_ROM + 12, usize)
    assert end - (CODE_BLOCK_ROM + 12) == csize, "compressed size mismatch"
    assert len(out) == usize
    os.makedirs("extracted", exist_ok=True)
    with open("extracted/code_main.bin", "wb") as f:
        f.write(out)
    print(f"extracted/code_main.bin: {usize} bytes (from {csize} compressed)")
    print(f"ROM range 0x{CODE_BLOCK_ROM:X}-0x{CODE_BLOCK_ROM + 12 + csize:X}")
    for n, off in enumerate(OVERLAY_ROM):
        magic, u, c = struct.unpack(">4sII", rom[off:off + 12])
        assert magic == b"LHUF"
        data, end = lhuf.decode(rom, off + 12, u)
        assert end - (off + 12) == c and len(data) == u
        with open(f"extracted/overlay_{n}.bin", "wb") as f:
            f.write(data)
        print(f"extracted/overlay_{n}.bin: {u} bytes (ROM 0x{off:X})")


if __name__ == "__main__":
    main()
