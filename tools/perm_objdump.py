#!/usr/bin/env python3
"""objdump stand-in for decomp-permuter. usage: perm_objdump.py ADDR FILE.o
For the target (a file whose name ends in 'target.o') prints the original
instructions; for a candidate, compiles-side relocations are resolved exactly as
tools/cc.py does, and masked (unresolvable) fields count as equal to the target."""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa


def out(lines):
    print("header")
    for k, d in enumerate(lines):
        parts = d.split(" ", 1)
        mn = parts[0]
        args = parts[1].replace(" ", "") if len(parts) > 1 else ""
        print(f"{4 * k:8x}:\t00000000 \t{mn}\t{args}")


def main():
    func = int(sys.argv[1], 16)
    path = sys.argv[2]
    code = cc.load_code() if hasattr(cc, "load_code") else None
    if path.endswith("target.o"):
        size = cc.target_size(func)
        import struct, mipsdis
        img = cc.code_image()
        words = struct.unpack(f">{size // 4}I", img[func - cc.VRAM: func - cc.VRAM + size])
        out([mipsdis.dis(w, func + 4 * k)[0] for k, w in enumerate(words)])
        return
    base = os.path.splitext(path)[0]
    ok, msg = cc.check(base + ".c", base, cc.code_image(), True, func)
    rows = []
    for ln in msg.splitlines()[1:]:
        m = re.match(r"([0-9A-F]{8}) (.{40}) ([ |]) (.*)$", ln)
        if not m:
            continue
        tgt, same, mine = m.group(2).strip(), m.group(3) == " ", m.group(4).strip()
        rows.append(tgt if same else (mine or "nop"))
    out(rows)


if __name__ == "__main__":
    main()
