"""List data the PC port copies as raw bytes (port/gen/data_recipe.c kind 0) that looks like big-endian floats.

Raw bytes are right for text, textures and display lists, but a float kept raw reads as garbage on PC (the
championship table's AI speed factor did: every bike was thrown off the track). For each raw run with at least
`MIN` float-like words, prints the run and its words; type the real ones in port/include/data_types.h.
Run from the repo root after port/build.bat (it writes the recipe). Images come from extracted/*.bin.
"""
import re
import struct
import sys

SEGS = {  # N64 base -> image file (overlays are laid out from their base)
    0x8004BA20: "extracted/code_main.bin",
    0x80096540: "extracted/overlay_0.bin",
    0x800B55C0: "extracted/overlay_1.bin",
    0x800E6E40: "extracted/overlay_2.bin",
}
MIN = int(sys.argv[1]) if len(sys.argv) > 1 else 2
images = {b: open(f, "rb").read() for b, f in SEGS.items()}


def word(addr):
    for b, img in images.items():
        if b <= addr and addr + 4 <= b + len(img):
            return struct.unpack(">I", img[addr - b:addr - b + 4])[0]
    return None


def floaty(w):
    if w is None or w == 0:
        return False
    e = (w >> 23) & 0xFF
    if not (0x75 <= e <= 0x8E):  # |x| roughly 1e-4 .. 1e5
        return False
    return (w & 0xFFF) == 0 or (w & 0xFFFF) in (0xCCCD, 0x999A, 0x6666, 0x3333, 0xCCCC, 0x9999)  # round decimals


runs = []
for m in re.finditer(r"\{xg2_seg_\w+ \+ \d+, 0x([0-9A-F]+), 0, (\d+)\}", open("port/gen/data_recipe.c").read()):
    runs.append((int(m.group(1), 16), int(m.group(2))))
labels = {}
for line in open("port/gen/data_recipe.c"):
    m = re.search(r'\{0x([0-9A-F]{8}), "(D_\w+)"', line)
    if m:
        labels[int(m.group(1), 16)] = m.group(2)
for a, n in runs:
    hits = []
    for x in range((a + 3) & ~3, a + n - 3, 4):
        w = word(x)
        if floaty(w):
            hits.append((x, struct.unpack(">f", struct.pack(">I", w))[0]))
    if len(hits) >= MIN:
        print("%08X +%-6d %s: %d float-like: %s" % (a, n, labels.get(a, ""), len(hits),
              " ".join("%08X=%g" % h for h in hits[:8])))
