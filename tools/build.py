#!/usr/bin/env python3
"""Build a ROM from the matched C plus the original code for everything not yet decompiled.

usage: build.py [--out build/xg2.z64] [--mods]

Steps
 1. Compile every src/<block>/*.c (same compiler/flags as cc.py).
 2. Splice each compiled function into its decompressed code block at its address.
    Bits that still need a real linker (references into .rodata: float literals, jump tables)
    are kept from the original image.  Functions not yet in C stay as the original bytes.
 3. Recompress the four code blocks (tools/compress.py reproduces the original encoder),
    write them back into baserom.us.z64, fix the header checksum.
 4. Report progress and whether the ROM is byte-identical to the original.

Without --mods only functions that match are spliced (the ROM must come out identical).
With --mods, non-matching functions are spliced too as long as they fit in the original
function's space (for experiments; the ROM will differ).
"""
import argparse
import glob
import hashlib
import os
import struct
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa: E402
import compress  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BLOCKS = [  # name, src dir, asm dir, RAM base, ROM offset, format
    ("code_main", "funcs", "funcs", 0x8004BA20, 0x162C, b"LZSS"),
    ("overlay_0", "overlay_0", "overlay_0", 0x80096540, 0x2CBB4, b"LHUF"),
    ("overlay_1", "overlay_1", "overlay_1", 0x800B55C0, 0x3D994, b"LHUF"),
    ("overlay_2", "overlay_2", "overlay_2", 0x800E6E40, 0x54C24, b"LHUF"),
]
GAME_RANGE = {"funcs": (0x8004D138, 0x80074E00)}  # main code outside this range is libultra (skipped)


def n64_crc(rom, seed=0xF8CA4DDC):
    """CIC-6102/7101 header checksum over ROM 0x1000-0x101000."""
    m = 0xFFFFFFFF
    t1 = t2 = t3 = t4 = t5 = t6 = seed
    for i in range(0x1000, 0x101000, 4):
        d = struct.unpack_from(">I", rom, i)[0]
        if (t6 + d) & m < t6:
            t4 = (t4 + 1) & m
        t6 = (t6 + d) & m
        t3 ^= d
        r = ((d << (d & 0x1F)) | (d >> (32 - (d & 0x1F)))) & m if d & 0x1F else d
        t5 = (t5 + r) & m
        t2 = t2 ^ r if t2 > d else t2 ^ (t6 ^ d)
        t1 = (t1 + (t5 ^ d)) & m
    return (t6 ^ t4 ^ t3) & m, (t5 ^ t2 ^ t1) & m


def count_funcs():
    """(matched functions, game functions, matched bytes, game bytes) over all blocks."""
    t = [0, 0, 0, 0]
    for _, *c in count_blocks():
        t = [a + b for a, b in zip(t, c)]
    return tuple(t)


def count_blocks():
    """[(block name, matched functions, game functions, matched bytes, game bytes)] per code block
    (tools/readme_progress.py publishes these)."""
    out = []
    for name, src, asm, _, _, _ in BLOCKS:
        total = done = tb = db = 0
        have = {os.path.basename(f)[:8] for f in glob.glob(os.path.join(ROOT, "src", src, "*.c"))}
        lo, hi = GAME_RANGE.get(asm, (0, 0xFFFFFFFF))
        for line in open(os.path.join(ROOT, "asm", asm, "index.tsv")).readlines()[1:]:
            a, s = line.split()[:2]
            if not lo <= int(a, 16) < hi:
                continue
            # a src file 4 bytes past an index entry covers it (index split one word early, e.g. 800669F4)
            hit = a in have or (int(s) > 4 and "%08X" % (int(a, 16) + 4) in have)
            # 4-byte unmatched entries are ASCII/data scraps, not functions (tools/audit.py section 1)
            if int(s) == 4 and not hit:
                continue
            total += 1
            tb += int(s)
            if hit:
                done += 1
                db += int(s)
        out.append((name, done, total, db, tb))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "xg2.z64"))
    ap.add_argument("--mods", action="store_true")
    ap.add_argument("--functional", action="store_true",
                    help="also link the best draft of every unmatched function (tools/funclink.py); "
                         "writes build/xg2_functional.z64 by default. docs/PLAN.md Phase 1.")
    ap.add_argument("--dump", help="write each final (uncompressed) code block to DIR/NAME.bin (tools/romcheck.py)")
    a = ap.parse_args()
    if a.functional and a.out == os.path.join(ROOT, "build", "xg2.z64"):
        a.out = os.path.join(ROOT, "build", "xg2_functional.z64")
    os.chdir(ROOT)
    t0 = time.time()
    rom = bytearray(open("baserom.us.z64", "rb").read())
    base_rom = bytes(rom)
    code = cc.code_image()
    ctx = os.path.join(ROOT, "include", "common.h")
    spliced = failed = 0
    problems = []
    drafts_ok = 0
    draft_skips = []
    tail = [len(rom)]  # next free ROM offset for moved overlay blocks (functional/mods builds)
    imgs = {}
    for name, src, asm, ram, romoff, fmt in BLOCKS:
        img = bytearray(open(os.path.join("extracted", name + ".bin"), "rb").read())
        srcs = sorted(glob.glob(os.path.join("src", src, "*.c")))
        for s, obj, err in cc.build(srcs, ctx, "-O2 -ffast-math"):
            tag = f"{src}/{os.path.basename(s)}"
            if err or not obj or not os.path.exists(obj + ".o"):
                failed += 1
                problems.append(f"{tag}: compile error")
                continue
            ok, msg = cc.check(s, obj, code, False)
            if not ok and not a.mods:
                failed += 1
                problems.append(f"{tag}: {msg.splitlines()[0]}")
                continue
            func, mine, mask = cc.LAST["func"], cc.LAST["mine"], cc.LAST["mask"]
            off = func - ram
            size = cc.target_size(func) or len(mine)
            if len(mine) > size and not ok:
                failed += 1
                problems.append(f"{tag}: grew {len(mine)} > {size} bytes, not spliced")
                continue
            for k in range(len(mine) // 4):
                new = struct.unpack_from(">I", mine, 4 * k)[0]
                old = struct.unpack_from(">I", img, off + 4 * k)[0]
                mk = mask[k]
                struct.pack_into(">I", img, off + 4 * k, (new & mk) | (old & ~mk & 0xFFFFFFFF))
            spliced += 1
        imgs[name] = img
    if a.functional:
        grown = []
        for name, src, asm, ram, romoff, fmt in BLOCKS:
            d_ok, d_skip, d_grown = splice_drafts(imgs[name], name, src, ram, ctx)
            drafts_ok += d_ok
            draft_skips.extend(d_skip)
            grown.extend(d_grown)
        moved, left = place_grown(imgs, grown, ctx)
        drafts_ok += moved
        draft_skips.extend(left)
    # Main code is copied by the boot stub with a hard-coded length (ROM 0x10E0 `lui a2,hi` + 0x10F4
    # `addiu v0,a2,lo` = 0x2B588 bytes from ROM 0x1620, its 12-byte lead-in). If a functional build makes it pack
    # larger, overlay_0 (stored right after it) is moved to the ROM end so main can grow into its old space,
    # and the length is patched. The whole block must stay inside the 1 MB IPL3 copies (ROM 0x1000-0x101000).
    force_move = set()
    main_cap = None
    if a.functional or a.mods:
        enc_main = compress.lzss_encode(bytes(imgs["code_main"]))
        _, _, csize_main = struct.unpack(">4sII", rom[0x162C:0x162C + 12])
        if len(enc_main) > csize_main:
            force_move.add("overlay_0")
            main_cap = 0x3D988 - (0x162C + 12)  # up to overlay_1's lead-in
    for name, src, asm, ram, romoff, fmt in BLOCKS:
        img = imgs[name]
        if a.dump:
            os.makedirs(a.dump, exist_ok=True)
            open(os.path.join(a.dump, name + ".bin"), "wb").write(bytes(img))
        orig = open(os.path.join("extracted", name + ".bin"), "rb").read()
        if bytes(img) != orig:
            print(f"{name}: code image differs from the original (mods or a bad match)")
        enc = compress.lzss_encode(bytes(img)) if fmt == b"LZSS" else compress.lhuf_encode(bytes(img))
        m, usize, csize = struct.unpack(">4sII", base_rom[romoff:romoff + 12])  # original header: main may have grown over it
        if name == "code_main" and main_cap is not None:
            if len(enc) > main_cap:
                sys.exit("code_main: recompressed block does not fit even with overlay_0 moved")
            rom[romoff:romoff + 12] = struct.pack(">4sII", fmt, len(img), len(enc))
            rom[romoff + 12:romoff + 12 + len(enc)] = enc
            length = (24 + len(enc) + 3) & ~3  # lead-in + header + stream, as the boot stub copies it
            hi, lo = ((length + 0x8000) >> 16) & 0xFFFF, length & 0xFFFF
            w1, = struct.unpack_from(">I", rom, 0x10E0)
            w2, = struct.unpack_from(">I", rom, 0x10F4)
            assert w1 >> 16 == 0x3C06 and w2 >> 16 == 0x24C2, "boot stub copy-length instructions not found"
            struct.pack_into(">I", rom, 0x10E0, 0x3C060000 | hi)
            struct.pack_into(">I", rom, 0x10F4, 0x24C20000 | lo)
            print(f"code_main: recompressed block {len(enc) - csize} bytes over its slot; grew into overlay_0's "
                  f"old space, boot-stub copy length 0x{length:X}")
            continue
        if len(enc) > csize or name in force_move:
            if not (a.functional or a.mods) or name not in OVERLAY_TABLE:
                sys.exit(f"{name}: recompressed block is {len(enc) - csize} bytes larger than its slot; "
                         "moving blocks is not supported for this block")
            # The overlays are found through a ROM-offset table in the boot stub (ROM 0x1614/0x1618/0x161C hold
            # the offset of each block's 12-byte lead-in, which sits just before the "LHUF" header). Move the block
            # to the end of the ROM (grown to 16 MB if needed) and repoint the table. Functional/mods builds only.
            tab = OVERLAY_TABLE[name]
            lead = base_rom[romoff - 12:romoff]
            new = (tail[0] + 15) & ~15
            need = new + 24 + len(enc)
            tail[0] = need
            if need > 0x1000000:
                sys.exit(f"{name}: no room to move the block")
            if need > len(rom):
                rom.extend(b"\xff" * (max(0x1000000, need) - len(rom)))
            rom[new:new + 12] = lead
            rom[new + 12:new + 24] = struct.pack(">4sII", fmt, len(img), len(enc))
            rom[new + 24:new + 24 + len(enc)] = enc
            struct.pack_into(">I", rom, tab, new)
            why = ("made room for code_main" if name in force_move else f"{len(enc) - csize} bytes over its slot")
            print(f"{name}: recompressed block moved to ROM 0x{new:X} ({why})")
            continue
        rom[romoff:romoff + 12] = struct.pack(">4sII", fmt, len(img), len(enc))
        rom[romoff + 12:romoff + 12 + csize] = enc + b"\0" * (csize - len(enc))
    crc1, crc2 = n64_crc(rom)
    struct.pack_into(">II", rom, 0x10, crc1, crc2)
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    open(a.out, "wb").write(rom)
    import clean
    clean.clean(quiet=True)  # build leaves no scratch behind
    done, total, db, tb = count_funcs()
    same = bytes(rom) == base_rom
    print(f"wrote {a.out}  ({time.time() - t0:.0f}s)")
    print(f"functions in C: {done}/{total} ({100 * done / total:.1f}%), {db:,}/{tb:,} bytes ({100 * db / tb:.1f}%)")
    print(f"spliced {spliced} files; {failed} skipped")
    for p in problems[:20]:
        print("  " + p)
    if a.functional:
        print(f"functional: {drafts_ok} drafts linked; {len(draft_skips)} left as original code")
        for p in draft_skips:
            print("  " + p)
    print("ROM identical to original: " + ("YES" if same else "NO") +
          f"  (sha256 {hashlib.sha256(rom).hexdigest()[:16]}...)")


# boot-stub table of overlay ROM offsets (each points at the 12-byte lead-in before the block header)
OVERLAY_TABLE = {"overlay_0": 0x1614, "overlay_1": 0x1618, "overlay_2": 0x161C}

FUNCTIONAL_FLAGS = [
    "-O2 -ffast-math",
    "-O2 -ffast-math -fno-schedule-insns",
    "-O2 -ffast-math -fno-strength-reduce",
    "-O2 -ffast-math -fno-expensive-optimizations",
    "-O2 -ffast-math -fno-rerun-cse-after-loop",
    "-O2 -ffast-math -fno-strength-reduce -fno-schedule-insns",
    "-O2 -ffast-math -fno-schedule-insns -fno-rerun-cse-after-loop",
]


def best_drafts():
    """address -> draft path with the lowest score in perm/SCORES.txt (tools/scoreall.py)."""
    best = {}
    p = os.path.join(ROOT, "perm", "SCORES.txt")
    for l in open(p):
        if l.strip():
            sc, f = l.split()
            k = os.path.basename(f)[:8].upper()
            if k not in best or int(sc) < best[k][0]:
                best[k] = (int(sc), f)
    return {k: f for k, (_, f) in best.items()}


def splice_drafts(img, name, src, ram, ctx):
    """Link the best draft of each unmatched function in this block into img (functional build)."""
    import funclink
    have = {os.path.basename(f)[:8].upper() for f in glob.glob(os.path.join("src", src, "*.c"))}
    end = ram + len(img)
    todo = [f for k, f in sorted(best_drafts().items()) if ram <= int(k, 16) < end and k not in have]
    # a functional variant (same behaviour, tuned to fit the slot: tools/sizemetric.py) wins over the draft
    todo = [os.path.join(os.path.dirname(f), os.path.basename(f)[:8] + "_fn.c")
            if os.path.exists(os.path.join(os.path.dirname(f), os.path.basename(f)[:8] + "_fn.c")) else f
            for f in todo]
    # FUNCTIONAL_ONLY=addr,addr,... limits the drafts used (bisecting a crash: tools/funcbisect.py)
    only = os.environ.get("FUNCTIONAL_ONLY")
    if only is not None:
        keep = {x.strip().upper() for x in only.split(",") if x.strip()}
        todo = [f for f in todo if os.path.basename(f)[:8].upper() in keep]
    ok, skips, grown = 0, [], []
    for s0 in todo:
        func = int(os.path.basename(s0)[:8], 16)
        tag = f"{name}/{os.path.basename(s0)}"
        slot = cc.target_size(func)
        code = None
        last = "compile error"
        # behaviour is the same under every flag set; the fallbacks only make the code smaller so a draft that
        # compiles a few bytes over its original slot still fits (tools/funclink.py notes, docs/PLAN.md Phase 1)
        for fl in FUNCTIONAL_FLAGS:
            for s, obj, err in cc.build([s0], ctx, fl):
                if err or not obj or not os.path.exists(obj + ".o"):
                    continue
                try:
                    code, patches = funclink.link(s, obj, bytes(img), ram, func, slot)
                except funclink.LinkError as e:
                    last = str(e)
            if code is not None:
                break
            if not last.startswith("grew"):
                break
        if code is None:
            if last.startswith("grew"):
                grown.append((s0, func, slot, tag))  # place_grown() may still find room elsewhere
            else:
                skips.append(f"{tag}: {last}")
            continue
        off = func - ram
        img[off:off + slot] = code + b"\0" * (slot - len(code))
        for addr, body in patches:
            img[addr - ram:addr - ram + len(body)] = body
        ok += 1
    return ok, skips, grown


# RAM the original game never touches, usable for code that outgrew its slot (functional build only):
# 2 KB of zero padding after func_80058A00, referenced by nothing in any code block (checked 2026-12-05:
# no jump, address pair or data word points into it). All four code blocks are resident at once
# (contiguous RAM 0x8004BA20-0x8016C2C4), so code placed here can serve any block.
FREE_RAM = [(0x80058A2C, 0x80059234 - 0x80058A2C)]


def place_grown(imgs, grown, ctx):
    """Move drafts that outgrew their slot into free RAM, leaving `j new; nop` in the old slot. Each moved
    function's old slot (minus the 8-byte trampoline) becomes free space for the next one, so the moves chain.
    Returns (number placed, list of skip messages)."""
    import funclink
    blocks = [(n, r) for n, s, a, r, o, f in BLOCKS]

    def where(addr):
        for n, r in blocks:
            if r <= addr < r + len(imgs[n]):
                return n, r
        raise ValueError(hex(addr))

    # best flag set (smallest code) per grown draft, measured once
    info = []
    for s0, func, slot, tag in grown:
        n, r = where(func)
        best = None
        for fl in FUNCTIONAL_FLAGS:
            for s, obj, err in cc.build([s0], ctx, fl):
                if err or not obj or not os.path.exists(obj + ".o"):
                    continue
                try:
                    code, _ = funclink.link(s, obj, bytes(imgs[n]), r, func, slot, room=0x10000)
                except funclink.LinkError:
                    continue
                if best is None or len(code) < best[1]:
                    best = (fl, len(code))
        info.append([s0, func, slot, tag, best])
    free = [list(x) for x in FREE_RAM]
    placed = 0
    pending = [x for x in info if x[4] is not None]
    skips = ["%s: grew, and could not be linked" % x[3] for x in info if x[4] is None]
    progress = True
    while pending and progress:
        progress = False
        for item in sorted(pending, key=lambda x: -x[4][1]):
            s0, func, slot, tag, (fl, size) = item
            fits = [f for f in free if f[1] >= size]
            if not fits:
                continue
            region = min(fits, key=lambda f: f[1])  # tightest region that fits
            base = region[0]
            n, r = where(func)
            for s, obj, err in cc.build([s0], ctx, fl):
                code, patches = funclink.link(s, obj, bytes(imgs[n]), r, func, slot, base=base, room=region[1])
            dn, dr = where(base)
            imgs[dn][base - dr:base - dr + len(code)] = code
            for addr, body in patches:
                pn, pr = where(addr)
                imgs[pn][addr - pr:addr - pr + len(body)] = body
            tramp = struct.pack(">II", 0x08000000 | ((base >> 2) & 0x03FFFFFF), 0)
            imgs[n][func - r:func - r + slot] = tramp + b"\0" * (slot - 8)
            used = (len(code) + 7) & ~7
            region[0] += used
            region[1] -= used
            free.append([func + 8, slot - 8])
            pending.remove(item)
            placed += 1
            progress = True
            print(f"  moved {tag}: {size} bytes at 0x{base:08X} (slot 0x{func:08X} -> trampoline)")
            break
    skips += ["%s: grew %d > %d bytes, no free RAM region big enough" % (x[3], x[4][1], x[2]) for x in pending]
    return placed, skips


if __name__ == "__main__":
    main()
