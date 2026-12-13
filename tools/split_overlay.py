#!/usr/bin/env python3
"""Split an overlay block into per-function asm files.

usage: split_overlay.py NAME
Blocks (all loaded contiguously after main code):
  overlay_0 @ 0x80096540, overlay_1 @ 0x800B55C0, overlay_2 @ 0x800E6E40.
Function starts = jal targets into the block (from main code and every overlay) +
`addiu sp,sp,-N` right after `jr ra`+delay + frameless leaf starts after `jr ra`.
The code region is [first start, last `jr ra` + 8); bytes before it are data.
Writes asm/NAME/func_XXXXXXXX.s and asm/NAME/index.tsv (addr, size, jals).
"""
import os, struct, sys
sys.path.insert(0, os.path.dirname(__file__))
import mipsdis  # noqa

BLOCKS = {
    "code_main": 0x8004BA20,
    "overlay_0": 0x80096540,
    "overlay_1": 0x800B55C0,
    "overlay_2": 0x800E6E40,
}
# jal-looking data words that are not real calls (the target is mid-function):
# 0x80158690 in overlay_2 data decodes as jal 0x800C310C, the tail of func_800C2DA8.
# 0x80106C10 is the shared epilogue of func_801067F4, reached only by branches (leaf heuristic split it off).
FALSE_STARTS = {0x800C310C, 0x80106C10}


def load(name):
    d = open(f"extracted/{name}.bin", "rb").read()
    n = len(d) // 4
    return d, struct.unpack(f">{n}I", d[:n * 4])


def main():
    name = sys.argv[1]
    vram = BLOCKS[name]
    data, words = load(name)
    n = len(words)
    end = vram + 4 * n
    # jal targets from all blocks
    starts = set()
    for bn, bv in BLOCKS.items():
        _, ws = load(bn)
        for i, w in enumerate(ws):
            if (w >> 26) == 3:
                t = (bv + 4 * i) & 0xF0000000 | ((w & 0x3FFFFFF) << 2)
                if vram <= t < end:
                    starts.add(t)
    jrs = [i for i, w in enumerate(words) if w == 0x03E00008]
    code_end = vram + 4 * (jrs[-1] + 2)
    for i in jrs:
        if i + 2 < n and (words[i + 2] >> 16) == 0x27BD and words[i + 2] & 0x8000:
            starts.add(vram + 4 * (i + 2))
    starts = {s for s in starts if s < code_end and s not in FALSE_STARTS}
    code_start = min(starts)
    dec = [mipsdis.dis(w, vram + 4 * i) for i, w in enumerate(words)]
    # jump-table targets: words in the data part pointing into code
    jt = set(w for w in words[: (code_start - vram) // 4] if code_start <= w < code_end and w % 4 == 0)
    jt |= set(w for w in words[(code_end - vram) // 4:] if code_start <= w < code_end and w % 4 == 0)
    # leaf splitting
    cur_far = 0
    has_jr = False
    for i in range((code_start - vram) // 4, (code_end - vram) // 4):
        pc = vram + 4 * i
        w = words[i]
        if pc in starts:
            cur_far = pc
            has_jr = False
        if (w & 0xFC1FFFFF) == 0x00000008 and w != 0x03E00008:
            has_jr = True
        _, k, t = dec[i]
        if k in ("br", "j") and t > cur_far:
            cur_far = t
        if w == 0x03E00008:
            j = i + 2
            while j < n and words[j] == 0:
                j += 1
            nxt = vram + 4 * j
            if nxt > cur_far and nxt < code_end and not (has_jr and nxt in jt):
                starts.add(nxt)
                cur_far = nxt
    starts = sorted(starts)
    out = f"asm/{name}"
    os.makedirs(out, exist_ok=True)
    rows = []
    for si, s in enumerate(starts):
        e = starts[si + 1] if si + 1 < len(starts) else code_end
        i0, i1 = (s - vram) // 4, (e - vram) // 4
        labels = {t for _, k, t in dec[i0:i1] if k in ("br", "j") and s <= t < e}
        jals = sum(1 for _, k, _ in dec[i0:i1] if k == "jal")
        lines = [".set noat", ".set noreorder", "", f".global func_{s:08X}", f"func_{s:08X}:"]
        for i in range(i0, i1):
            pc = vram + 4 * i
            if pc in labels:
                lines.append(f"L_{pc:08X}:")
            lines.append(f"    {dec[i][0]}")
        open(f"{out}/func_{s:08X}.s", "w").write("\n".join(lines) + "\n")
        rows.append((s, e - s, jals))
    with open(f"{out}/index.tsv", "w") as f:
        f.write("addr\tsize\tjals\n")
        for s, sz, j in rows:
            f.write(f"{s:08X}\t{sz}\t{j}\n")
    print(f"{name}: data {vram:08X}-{code_start:08X}, code {code_start:08X}-{code_end:08X} "
          f"({code_end - code_start} B), rodata/data after: {end - code_end} B, {len(rows)} functions")


if __name__ == "__main__":
    main()
