"""shot_png.py: frames saved with XG2_SHOT (docs/PLAN.md, "Replay tests") -> one PNG, side by side

  py tools/shot_png.py OUT.png SCALE COLS shot_A.raw shot_B.raw ...

Each shot_FRAME_tTICK.raw is a u32 width, a u32 height, then RGB bytes, top row first (libultraship patch,
interpreter.cpp Run). The frames are scaled up SCALE times and laid out COLS to a row. Standard library only.
"""
import struct, sys, zlib


def load(p):
    d = open(p, "rb").read()
    w, h = struct.unpack_from("<II", d, 0)
    return w, h, d[8:]


def write_png(path, w, h, rows):
    raw = b"".join(b"\x00" + bytes(r) for r in rows)

    def chunk(t, b):
        c = struct.pack(">I", len(b)) + t + b
        return c + struct.pack(">I", zlib.crc32(t + b) & 0xFFFFFFFF)

    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)) +
                chunk(b"IDAT", zlib.compress(raw, 6)) + chunk(b"IEND", b""))


def main():
    if len(sys.argv) < 5:
        sys.exit(__doc__)
    out, scale, cols = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    frames = [load(p) for p in sys.argv[4:]]
    w, h = frames[0][0], frames[0][1]
    sw, sh, gap = w * scale, h * scale, 4
    nrow = (len(frames) + cols - 1) // cols
    W, H = cols * sw + (cols - 1) * gap, nrow * sh + (nrow - 1) * gap
    canvas = [bytearray(b"\x40\x40\x40" * W) for _ in range(H)]
    for k, (fw, fh, px) in enumerate(frames):
        ox, oy = (k % cols) * (sw + gap), (k // cols) * (sh + gap)
        for y in range(min(sh, fh * scale)):
            row = px[(y // scale) * fw * 3:(y // scale + 1) * fw * 3]
            line = bytearray()
            for x in range(fw):
                line += row[x * 3:x * 3 + 3] * scale
            canvas[oy + y][ox * 3:ox * 3 + len(line)] = line
    write_png(out, W, H, canvas)
    print("wrote %s (%dx%d)" % (out, W, H))


if __name__ == "__main__":
    main()
