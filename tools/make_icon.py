"""make_icon.py: draw the port's own icon, port/appimage/xg2.png (256x256).

  py tools/make_icon.py
  py tools/make_icon.py --size 1024 --out FILE    the same icon bigger (store pages: 512x512 or more)
  --red                                           red, grey and black (Extreme-G's box colours)

The icon is ours (three speed chevrons on a dark tile), drawn by this script: no game art. The Linux AppImage
needs one (tools/package.py); nothing else uses it yet. Change the shapes or colours here and run it again.
"""
import os, struct, sys, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "port", "appimage", "xg2.png")
N = 256   # size
SS = 4    # samples per pixel side (smooth edges)
RADIUS = 52
TOP, BOTTOM = (14, 18, 40), (30, 14, 62)                    # the tile, top to bottom
CHEVRONS = [(86, (34, 211, 238)), (138, (129, 140, 248)), (190, (232, 121, 249))]  # tip x, colour
if "--red" in sys.argv:  # (user, 12-12) Extreme-G's box colours: black and gunmetal tile, steel grey to red
    TOP, BOTTOM = (46, 48, 52), (8, 8, 10)
    CHEVRONS = [(86, (150, 156, 164)), (138, (176, 24, 30)), (190, (232, 36, 36))]
HALF, THICK, BACK = 72, 36, 50                              # half height, arm width, how far the arms lean back


def chevron(cx):
    c = N / 2
    return [(cx - BACK, c - HALF), (cx - BACK + THICK, c - HALF), (cx + THICK, c), (cx - BACK + THICK, c + HALF),
            (cx - BACK, c + HALF), (cx, c)]


def inside(poly, x, y):
    hit = False
    for i in range(len(poly)):
        (x1, y1), (x2, y2) = poly[i], poly[(i + 1) % len(poly)]
        if (y1 > y) != (y2 > y) and x < x1 + (y - y1) * (x2 - x1) / (y2 - y1):
            hit = not hit
    return hit


def in_tile(x, y):
    dx = max(RADIUS - x, x - (N - RADIUS), 0)
    dy = max(RADIUS - y, y - (N - RADIUS), 0)
    return dx * dx + dy * dy <= RADIUS * RADIUS


def main():
    # --size PX --out FILE: the same icon at another size (store pages want 512x512 or more); the shapes are
    # drawn in the 256-unit space above and scaled
    size, out = N, OUT
    if "--size" in sys.argv:
        size = int(sys.argv[sys.argv.index("--size") + 1])
    if "--out" in sys.argv:
        out = os.path.abspath(sys.argv[sys.argv.index("--out") + 1])
    k = N / size
    ss = SS if size <= N else 2
    polys = [(chevron(cx), col) for cx, col in CHEVRONS]
    rows = []
    for py in range(size):
        row = bytearray([0])  # PNG filter: none
        for px in range(size):
            r = g = b = a = 0
            for sy in range(ss):
                for sx in range(ss):
                    x, y = (px + (sx + 0.5) / ss) * k, (py + (sy + 0.5) / ss) * k
                    if not in_tile(x, y):
                        continue
                    t = y / N
                    col = tuple(TOP[i] + (BOTTOM[i] - TOP[i]) * t for i in range(3))
                    for poly, c in polys:
                        if inside(poly, x, y):
                            col = c
                    r += col[0]; g += col[1]; b += col[2]; a += 1
            if a:
                row += bytes((round(r / a), round(g / a), round(b / a), round(255 * a / (ss * ss))))
            else:
                row += b"\0\0\0\0"
        rows.append(bytes(row))

    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    png = (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", size, size, 8, 6, 0, 0, 0))
           + chunk(b"IDAT", zlib.compress(b"".join(rows), 9)) + chunk(b"IEND", b""))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, "wb").write(png)
    print("make_icon: wrote %s (%dx%d, %d bytes)" % (out, size, size, len(png)))


if __name__ == "__main__":
    main()
