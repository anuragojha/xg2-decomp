#!/usr/bin/env python3
"""Split code_main into per-function asm files using tools/mipsdis.py.

Function starts = jal targets + any `addiu sp,sp,-N` that follows a
`jr ra` (+delay slot). Writes asm/funcs/func_XXXXXXXX.s (GNU as syntax) and
asm/funcs/index.tsv (addr, size_bytes, jal_count, is_leaf).
Usage: python tools/split_funcs.py extracted/code_main.bin 0x8004BA20
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
import mipsdis  # noqa: E402

GAME_START, GAME_END = 0x8004D138, 0x80077A20


def main():
    data = open(sys.argv[1], "rb").read()
    vram = int(sys.argv[2], 0)
    n = len(data) // 4
    words = struct.unpack(f">{n}I", data[:n * 4])
    dec = [mipsdis.dis(w, vram + 4 * i) for i, w in enumerate(words)]
    starts = {t for _, k, t in dec if k == "jal" and vram <= t < vram + len(data)}
    for i, w in enumerate(words[:-2]):
        if w == 0x03E00008 and (words[i + 2] >> 16) == 0x27BD and words[i + 2] & 0x8000:
            starts.add(vram + 4 * (i + 2))
    # Frameless leaf functions: after `jr ra` + delay slot, start a new function
    # unless a branch earlier in the current function targets past this point.
    # (Only inside the game range; nop padding is skipped.)
    # jump-table targets (rodata words pointing into game code) are case labels
    jt = set()
    for i in range((0x8004D138 - vram) // 4):
        if GAME_START <= words[i] < GAME_END and words[i] % 4 == 0:
            jt.add(words[i])
    cur_far = 0
    has_jr = False
    for i, w in enumerate(words[:-2]):
        pc = vram + 4 * i
        if pc in starts:
            cur_far = pc
        _, k, t = dec[i]
        if pc in starts:
            has_jr = False
        if (w & 0xFC1FFFFF) == 0x00000008 and w != 0x03E00008:
            has_jr = True  # jr $reg (switch) in the current function
        if k in ("br", "j") and t > cur_far:
            cur_far = t
        if w == 0x03E00008 and GAME_START <= pc < GAME_END:
            j = i + 2
            while j < n and words[j] == 0:
                j += 1
            nxt = vram + 4 * j
            if nxt > cur_far and j < n and nxt < GAME_END and not (has_jr and nxt in jt):
                starts.add(nxt)
                cur_far = nxt
    starts = sorted(starts)
    os.makedirs("asm/funcs", exist_ok=True)
    rows = []
    for si, s in enumerate(starts):
        e = starts[si + 1] if si + 1 < len(starts) else vram + len(data)
        i0, i1 = (s - vram) // 4, (e - vram) // 4
        labels = {t for _, k, t in dec[i0:i1] if k in ("br", "j") and s <= t < e}
        jals = sum(1 for _, k, _ in dec[i0:i1] if k == "jal")
        lines = [".set noat", ".set noreorder", "", f".global func_{s:08X}", f"func_{s:08X}:"]
        for i in range(i0, i1):
            pc = vram + 4 * i
            if pc in labels:
                lines.append(f"L_{pc:08X}:")
            lines.append(f"    {dec[i][0]}")
        open(f"asm/funcs/func_{s:08X}.s", "w").write("\n".join(lines) + "\n")
        rows.append((s, (e - s), jals))
    with open("asm/funcs/index.tsv", "w") as f:
        f.write("addr\tsize\tjals\n")
        for s, sz, j in rows:
            f.write(f"{s:08X}\t{sz}\t{j}\n")
    print(len(rows), "functions")


if __name__ == "__main__":
    main()
