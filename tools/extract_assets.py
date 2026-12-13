#!/usr/bin/env python3
"""Decompress every block in the asset directory to extracted/assets/.

Directory layout (ROM 0xA4DF1C, 16-byte entries): magic ('LZSS'|'LHUF'),
usize, csize, end_offset. Offsets are relative to BASE; stream i starts where
stream i-1 ended (first stream right after the table) and each stream is
padded to 16 bytes.

Usage: python tools/extract_assets.py [baserom.us.z64]
"""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import lhuf  # noqa: E402
import lzss  # noqa: E402

TABLE = 0xA4DF1C
BASE = 0xA4DF10


def read_table(rom):
    ents = []
    o = TABLE
    while rom[o:o + 4] in (b"LZSS", b"LHUF"):
        m, u, c, off = struct.unpack(">4sIII", rom[o:o + 16])
        if (ents and off <= ents[-1]["end_off"]) or off > 0x400000:
            break
        ents.append(dict(magic=m.decode(), usize=u, csize=c, end_off=off))
        o += 16
    return ents, o


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "baserom.us.z64"
    rom = open(path, "rb").read()
    ents, tend = read_table(rom)
    os.makedirs("extracted/assets", exist_ok=True)
    prev_end = None
    report = []
    bad = 0
    for i, e in enumerate(ents):
        start = BASE + (ents[i - 1]["end_off"] if i else e["end_off"] - ((e["csize"] + 3) & ~3))
        e["rom_start"] = start
        dec = lzss.decode if e["magic"] == "LZSS" else lhuf.decode
        out, end = dec(rom, start, e["usize"])
        ok = (end - start == e["csize"]) and len(out) == e["usize"]
        e["ok"] = ok
        if not ok:
            bad += 1
        name = f"extracted/assets/{i:03d}_{e['magic'].lower()}.bin"
        open(name, "wb").write(out)
        report.append(e)
    json.dump(report, open("extracted/assets/index.json", "w"), indent=1)
    print(f"table: {len(ents)} entries, ends at 0x{tend:X}")
    print(f"first stream 0x{report[0]['rom_start']:X}, ok={len(ents) - bad}, bad={bad}")
    for e in report:
        if not e["ok"]:
            print("BAD", e)


if __name__ == "__main__":
    main()
