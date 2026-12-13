#!/usr/bin/env python3
"""Convert a dump to big-endian .z64, verify it, and print header info.

Usage: python tools/verify_rom.py <path-to-your-rom> [out=baserom.us.z64]
"""
import hashlib
import struct
import sys

EXPECTED_SHA256 = "7076BCD14BF4278DE8CEBE836C37AB48A3B74B21EC03AF32D54BC55BA9900D53"
EXPECTED_SIZE = 12 * 1024 * 1024


def to_z64(data: bytes) -> bytes:
    magic = data[:4]
    if magic == b"\x80\x37\x12\x40":  # z64, big-endian
        return data
    if magic == b"\x37\x80\x40\x12":  # v64, byte-swapped
        b = bytearray(data)
        b[0::2], b[1::2] = data[1::2], data[0::2]
        return bytes(b)
    if magic == b"\x40\x12\x37\x80":  # n64, little-endian
        b = bytearray(len(data))
        for i in range(4):
            b[i::4] = data[3 - i::4]
        return bytes(b)
    sys.exit(f"Unrecognized ROM magic {magic.hex()}")


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    src = sys.argv[1]
    out = sys.argv[2] if len(sys.argv) > 2 else "baserom.us.z64"
    raw = open(src, "rb").read()
    raw_sha = hashlib.sha256(raw).hexdigest().upper()
    rom = to_z64(raw)
    open(out, "wb").write(rom)

    crc1, crc2 = struct.unpack(">II", rom[0x10:0x18])
    entry = struct.unpack(">I", rom[0x08:0x0C])[0]
    title = rom[0x20:0x34].decode("ascii", "replace").strip()
    code = rom[0x3B:0x3F].decode("ascii", "replace")
    rev = rom[0x3F]
    sha = hashlib.sha256(rom).hexdigest().upper()

    print(f"Wrote {out}")
    print(f"Size:        {len(rom)} bytes ({'OK' if len(rom) == EXPECTED_SIZE else 'UNEXPECTED'})")
    print(f"Title:       {title}")
    print(f"Game code:   {code}  rev {rev}")
    print(f"Entry point: 0x{entry:08X}")
    print(f"CRC1/CRC2:   0x{crc1:08X} / 0x{crc2:08X}")
    print(f"SHA-256 (as supplied):  {raw_sha}")
    print(f"SHA-256 (big-endian):   {sha}")
    ok = EXPECTED_SHA256 in (raw_sha, sha)
    print("Matches recomp project's ROM:", "YES" if ok else "NO")


if __name__ == "__main__":
    main()
