"""funclink.py: link a non-matching draft into the original code image for the functional build
(docs/PLAN.md, Phase 1). Used by tools/build.py --functional; also runnable alone for diagnostics:

    funclink.py DRAFT.c            report what linking this draft needs / whether it can be linked

The matching build masks every reference into the function's own .rodata (float literals, jump tables) and keeps
the original bytes there, which is only right when the code is identical. A draft's code differs, so here every
such reference is resolved for real:
- literal loads (lwc1/ldc1 and other data reads): the draft's constant is looked up among the addresses the
  ORIGINAL function references (same value -> same slot); the constant pool is shared, read-only data.
- jump tables (a .rodata block whose words relocate to .text labels): the k-th draft table is mapped to the k-th
  table found in the original function (lui/addiu base followed by a `sltiu` bound) and its entries are rewritten
  in place with the draft's label addresses. The draft table must not have more entries than the original.
Code that grew beyond the original slot is reported, not placed (no free space strategy yet).
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6


class LinkError(Exception):
    pass


def _s16(v):
    return v - 0x10000 if v & 0x8000 else v


def orig_refs(img, ram, func, size):
    """addresses formed by lui/(addiu|load|store) pairs in the original function, in code order, with the op."""
    refs = []
    his = {}
    for k in range(size // 4):
        w, = struct.unpack_from(">I", img, func - ram + 4 * k)
        op = w >> 26
        rt = (w >> 16) & 31
        rs = (w >> 21) & 31
        if op == 0x0F:  # lui
            his[rt] = (w & 0xFFFF) << 16
        elif rs in his and op in (0x09, 0x23, 0x21, 0x25, 0x24, 0x20, 0x31, 0x35, 0x2B, 0x29, 0x28, 0x39, 0x3D):
            refs.append(((his[rs] + _s16(w & 0xFFFF)) & 0xFFFFFFFF, op, 4 * k))
    return refs


def orig_jump_tables(img, ram, func, size, refs):
    """[(table_addr, n_entries)] in code order: an addiu base whose words point inside the function."""
    out = []
    lo_f, hi_f = func, func + size
    for (addr, op, pos) in refs:
        if op != 0x09:
            continue
        off = addr - ram
        if not 0 <= off < len(img):
            continue
        # the bound comes from the `sltiu rX, rY, N` just before the table base (tables can be adjacent)
        bound = None
        for back in range(1, 8):
            q = func - ram + pos - 4 * back
            if q < func - ram:
                break
            w, = struct.unpack_from(">I", img, q)
            if w >> 26 == 0x0B:
                bound = w & 0xFFFF
                break
        n = 0
        while off + 4 * n + 4 <= len(img) and (bound is None or n < bound):
            v, = struct.unpack_from(">I", img, off + 4 * n)
            if lo_f <= v < hi_f:
                n += 1
            else:
                break
        if n >= 2 and (bound is None or n == bound):
            out.append((addr, n))
    return out


def link(src, obj, img, ram, func, slot, base=None, room=None):
    """Return the linked bytes for the draft (len <= slot) and a list of jump-table patches [(addr, bytes)].
    base: where the code will live (default: its original address func). A function moved elsewhere because it
    outgrew its slot is linked at base; its slot then holds a `j base` trampoline (tools/build.py)."""
    if base is None:
        base = func
    if room is None:
        room = slot
    del NOTES[:]
    data = open(obj + ".o", "rb").read()
    S, syms, relocs = cc.parse_elf(data)
    secs = {s["name"]: (i, s) for i, s in enumerate(S)}
    ti, text = secs[".text"]
    tb = bytearray(data[text["off"]:text["off"] + text["size"]])
    ro_name = ".rodata" if ".rodata" in secs else (".rdata" if ".rdata" in secs else None)
    ro = None
    if ro_name:
        ri, rs = secs[ro_name]
        ro = data[rs["off"]:rs["off"] + rs["size"]]
    for bad in (".data", ".bss", ".sdata", ".sbss"):
        if bad in secs and secs[bad][1]["size"]:
            raise LinkError("draft has a %s section (%d bytes): static data not supported" % (bad, secs[bad][1]["size"]))
    fname = "func_%08X" % func
    fs = [s for s in syms if s["name"] == fname and s["shndx"] == ti]
    if not fs:
        raise LinkError(fname + " not defined")
    start = fs[0]["value"]
    others = sorted(s["value"] for s in syms if s["shndx"] == ti and s["name"] and s["value"] > start
                    and not s["name"].startswith((".", "gcc2", "__gnu")))
    end = others[0] if others else len(tb)
    if start != 0 or end != len(tb):
        # other functions in the file: fine if this function never calls them (an inlined helper GCC also emitted
        # out of line, 800F9C98's inline_fn); otherwise they would need placing too
        others_syms = {i for i, s in enumerate(syms) if s["shndx"] == ti and s["name"] and s["name"] != fname
                       and not s["name"].startswith((".", "gcc2", "__gnu"))}
        for (off, si, typ, add) in relocs.get(".text", []):
            if start <= off < end and (si in others_syms or (not syms[si]["name"] and syms[si]["shndx"] == ti
                                                             and typ == R_MIPS_26)):
                w0, = struct.unpack_from(">I", tb, off)
                tgt = ((w0 & 0x3FFFFFF) << 2) if typ == R_MIPS_26 else None
                if si in others_syms or tgt is not None and not start <= tgt < end:
                    raise LinkError("draft calls another function defined in the same file")
    code_len = end - start
    while code_len > 0 and tb[start + code_len - 4:start + code_len] == b"\0\0\0\0" and code_len > room:
        code_len -= 4
    if code_len > room:
        raise LinkError("grew: %d > %d bytes" % (code_len, slot))

    refs = orig_refs(img, ram, func, slot)
    jtabs = orig_jump_tables(img, ram, func, slot, refs)

    # draft jump tables: .rodata words with R_MIPS_32 relocs into .text
    d_jt = []  # [(ro_offset, [label_text_offsets])]
    if ro is not None:
        rrel = sorted(relocs.get(ro_name, []))
        cur = None
        for (off, si, typ, add) in rrel:
            if typ != R_MIPS_32:
                raise LinkError("unsupported reloc %d in %s" % (typ, ro_name))
            sym = syms[si]
            if sym["shndx"] != ti:
                raise LinkError("%s word relocates outside .text" % ro_name)
            v, = struct.unpack_from(">I", ro, off)
            tgt = (sym["value"] if sym["name"] else 0) + v
            if cur and off == cur[0] + 4 * len(cur[1]):
                cur[1].append(tgt)
            else:
                cur = (off, [tgt])
                d_jt.append(cur)
    # every .rodata offset the code references (object boundaries for find_constant)
    ro_bases = set()
    if ro is not None:
        hi_imm0 = {}
        for (off, si, typ, add) in relocs.get(".text", []):
            sym = syms[si]
            if sym["shndx"] != secs[ro_name][0]:
                continue
            w0, = struct.unpack_from(">I", tb, off)
            if typ == R_MIPS_HI16:
                hi_imm0[si] = w0 & 0xFFFF
            elif typ == R_MIPS_LO16:
                ro_bases.add((hi_imm0.get(si, 0) << 16) + _s16(w0 & 0xFFFF) + (sym["value"] if sym["name"] else 0))
    # split runs of adjacent tables at the offsets the code actually loads as table bases
    if d_jt:
        hi_imm = {}
        bases = set()
        for (off, si, typ, add) in relocs.get(".text", []):
            sym = syms[si]
            if not (ro_name is not None and sym["shndx"] == secs[ro_name][0]):
                continue
            w, = struct.unpack_from(">I", tb, off)
            if typ == R_MIPS_HI16:
                hi_imm[si] = w & 0xFFFF
            elif typ == R_MIPS_LO16:
                bases.add((hi_imm.get(si, 0) << 16) + _s16(w & 0xFFFF) + (sym["value"] if sym["name"] else 0))
        split = []
        for (o, labels) in d_jt:
            cur_o, cur = o, []
            for i, t in enumerate(labels):
                if i and (o + 4 * i) in bases:
                    split.append((cur_o, cur))
                    cur_o, cur = o + 4 * i, []
                cur.append(t)
            split.append((cur_o, cur))
        d_jt = split
    # order the draft's tables by first use in the code (the original list is in code order too)
    if len(d_jt) > 1:
        first_use = {}
        hi_imm = {}
        n_ref = 0
        for (off, si, typ, add) in relocs.get(".text", []):
            sym = syms[si]
            if not (ro_name is not None and sym["shndx"] == secs[ro_name][0]):
                continue
            w, = struct.unpack_from(">I", tb, off)
            if typ == R_MIPS_HI16:
                hi_imm[si] = w & 0xFFFF
            elif typ == R_MIPS_LO16:
                a = (hi_imm.get(si, 0) << 16) + _s16(w & 0xFFFF) + (sym["value"] if sym["name"] else 0)
                for (o, l) in d_jt:
                    if a == o and o not in first_use:
                        first_use[o] = n_ref
                        n_ref += 1
        d_jt.sort(key=lambda t: first_use.get(t[0], 1 << 30))
    jt_map = {}
    patches = []
    extra = b""  # tables the original has no counterpart for go into the slot's slack, after the code
    for k, (roff, labels) in enumerate(d_jt):
        body = b"".join(struct.pack(">I", base + (t - start)) for t in labels)
        if k >= len(jtabs):
            # 800BEBCC: the original compiled its second switch as a compare chain, the draft as a table
            taddr = base + code_len + len(extra)
            if code_len + len(extra) + len(body) > room:
                raise LinkError("draft has more jump tables than the original and no slack to hold them")
            extra += body
            jt_map[roff] = taddr
            continue
        taddr, n = jtabs[k]
        if len(labels) > n:
            raise LinkError("jump table %d has %d entries, original %d" % (k, len(labels), n))
        jt_map[roff] = taddr
        patches.append((taddr, body))
    jt_ranges = [(o, o + 4 * len(l)) for o, l in d_jt]

    # resolve .text relocations
    hi_pending = {}
    lastv = {}
    lastlo = {}
    # file order, not offset order: each HI16 pairs with the LO16 entries that FOLLOW it in the table
    for (off, si, typ, add) in relocs.get(".text", []):
        sym = syms[si]
        w, = struct.unpack_from(">I", tb, off)
        to_ro = ro_name is not None and sym["shndx"] == secs[ro_name][0]
        if sym["name"] and not to_ro:
            A = cc.symaddr(sym["name"])
            if A is None and sym["shndx"] == ti:
                A = base + sym["value"] - start
            if A is None:
                raise LinkError("unresolved symbol " + sym["name"])
        elif sym["shndx"] == ti:
            A = base - start
        elif to_ro:
            A = None
        else:
            raise LinkError("reloc against unknown section")
        if typ == R_MIPS_26:
            tgt = (A + ((w & 0x3FFFFFF) << 2)) & 0x0FFFFFFF
            w = (w & 0xFC000000) | (tgt >> 2)
        elif typ == R_MIPS_HI16:
            hi_pending.setdefault(si, []).append(off)
            continue
        elif typ == R_MIPS_LO16:
            his = hi_pending.pop(si, [])
            if his:
                hw, = struct.unpack_from(">I", tb, his[-1])
                hiimm = hw & 0xFFFF
            else:
                hiimm = lastv.get(si, 0)
            lastv[si] = hiimm
            lastlo[si] = _s16(w & 0xFFFF)
            addend =(hiimm << 16) + _s16(w & 0xFFFF) + (sym["value"] if sym["name"] and to_ro else 0)
            if to_ro:
                V = None
                for (a0, a1) in jt_ranges:
                    if a0 <= addend < a1:
                        V = jt_map[a0] + (addend - a0)
                if V is None:
                    V = find_constant(img, ram, refs, ro, addend, w >> 26, off - start, ro_bases)
            else:
                V = (A + addend) & 0xFFFFFFFF
            for h in his:
                hw, = struct.unpack_from(">I", tb, h)
                struct.pack_into(">I", tb, h, (hw & 0xFFFF0000) | (((V + 0x8000) >> 16) & 0xFFFF))
            w = (w & 0xFFFF0000) | (V & 0xFFFF)
        elif typ == R_MIPS_32:
            if A is None:
                raise LinkError("data word in .text points to .rodata")
            w = (A + w) & 0xFFFFFFFF
        else:
            raise LinkError("unsupported .text reloc %d" % typ)
        struct.pack_into(">I", tb, off, w)
    # a HI16 with no following LO16: GCC reuses the low half of an earlier pair for the same symbol (800622C0)
    for si, his in hi_pending.items():
        sym = syms[si]
        if not sym["name"] or (ro_name is not None and sym["shndx"] == secs[ro_name][0]):
            raise LinkError("unpaired HI16 relocation into .rodata")
        A = cc.symaddr(sym["name"])
        if A is None:
            raise LinkError("unresolved symbol " + sym["name"])
        for h in his:
            hw, = struct.unpack_from(">I", tb, h)
            V = (A + ((hw & 0xFFFF) << 16) + lastlo.get(si, 0)) & 0xFFFFFFFF
            struct.pack_into(">I", tb, h, (hw & 0xFFFF0000) | (((V + 0x8000) >> 16) & 0xFFFF))
    return bytes(tb[start:start + code_len]) + extra, patches


def find_constant(img, ram, refs, ro, addend, op, pos, ro_bases=()):
    """address in the original image holding the same constant the draft loads from ro[addend:].
    Float loads compare 4/8 bytes; any other reference (an address taken with addiu, e.g. a const array of
    vectors) compares the whole object, up to the next .rodata offset the draft references (80127918 has two
    48-byte arrays that both start with 0.0f; matching 4 bytes picked the wrong one)."""
    if op == 0x35:
        n = 8
    elif op == 0x31:
        n = 4
    else:
        nxt = [b for b in ro_bases if b > addend]
        n = (min(nxt) if nxt else len(ro)) - addend
        n = max(4, n)
    want = ro[addend:addend + n]
    if len(want) < n:
        raise LinkError("constant past end of .rodata")
    # 0) the slot the original uses at the same instruction (identical code -> identical bytes)
    for (a, o, p) in refs:
        if p == pos:
            off = a - ram
            if 0 <= off and off + n <= len(img) and img[off:off + n] == want:
                return a
    # 1) an address the original function itself referenced (same value; the pool is read-only)
    for (a, o, p) in refs:
        off = a - ram
        if 0 <= off and off + n <= len(img) and img[off:off + n] == want:
            return a
    # 2) any float/double constant slot some original function loads (lwc1/ldc1), in this block's image or in
    #    always-resident main code: the constant pools are read-only. (800EB768 uses -40.0f where the original
    #    subtracts 40.0f; same value, the pool just has no -40.0 next to this function.)
    for (pimg, pram) in ((img, ram), _main_image()):
        for a in _pool(pimg, pram, n):
            off = a - pram
            if pimg[off:off + n] == want:
                # worth a look: a value the original function never loads (1-ulp decimal rounding, -x vs x)
                NOTES.append("constant %s borrowed from pool at %08X (original function never loads it)" % (want.hex(), a))
                return a
    raise LinkError("constant %s (draft .rodata+0x%X) not in any original constant pool" % (want.hex(), addend))


_pools = {}
_main = None
NOTES = []  # per-link remarks (cleared by link())


def _main_image():
    global _main
    if _main is None:
        _main = (open(os.path.join(ROOT, "extracted", "code_main.bin"), "rb").read(), 0x8004BA20)
    return _main


def _pool(img, ram, n):
    """addresses that original code loads with lwc1 (n=4) or ldc1 (n=8) via a lui/load pair."""
    key = (ram, n, len(img))
    if key not in _pools:
        want_op = 0x35 if n == 8 else 0x31
        his, out = {}, set()
        for k in range(len(img) // 4):
            w, = struct.unpack_from(">I", img, 4 * k)
            op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
            if op == 0x0F:
                his[rt] = (w & 0xFFFF) << 16
            elif op == want_op and rs in his:
                a = (his[rs] + _s16(w & 0xFFFF)) & 0xFFFFFFFF
                if ram <= a and a + n <= ram + len(img) and a % n == 0:
                    out.add(a)
        _pools[key] = sorted(out)
    return _pools[key]


def main():
    os.chdir(ROOT)
    src = sys.argv[1]
    func = int(os.path.basename(src)[:8], 16)
    import build
    blk = [b for b in build.BLOCKS if b[3] <= func][-1]
    name, _, _, ram, _, _ = blk
    img = open(os.path.join("extracted", name + ".bin"), "rb").read()
    ctx = os.path.join(ROOT, "include", "common.h")
    for s, obj, err in cc.build([src], ctx, "-O2 -ffast-math"):
        if err:
            sys.exit("compile error")
        slot = cc.target_size(func)
        try:
            code, patches = link(s, obj, img, ram, func, slot)
            print("OK %s: %d/%d bytes, %d jump table(s) patched" % (src, len(code), slot, len(patches)))
            for n in NOTES:
                print("   note: " + n)
        except LinkError as e:
            print("FAIL %s: %s" % (src, e))


if __name__ == "__main__":
    main()
