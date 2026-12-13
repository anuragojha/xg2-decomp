#!/usr/bin/env python3
"""Generate C + symbolic target asm for straight-line leaf functions.

Handles: lui/addiu/ori/andi/or/and/xor/addu/subu/sll/srl/sra/slti*, lw/lh/lhu/lb/lbu/
sw/sh/sb/lwc1/swc1 on globals (lui+offset) or pointer args. No branches/calls.
Usage: python tools/straight2c.py addr [addr...]  -> JSON on stdout
"""
import json
import re
import sys

INS = re.compile(r"^\s*(\w+)\s*(.*)$")
MEM = re.compile(r"^\$(\w+),\s*(-?\d+)\(\$(\w+)\)$")
TYPES = {"lw": "s32", "sw": "s32", "lh": "s16", "lhu": "u16", "sh": "u16",
         "lb": "s8", "lbu": "u8", "sb": "u8", "lwc1": "f32", "swc1": "f32"}
LOADS = {"lw", "lh", "lhu", "lb", "lbu", "lwc1"}
STORES = {"sw", "sh", "sb", "swc1"}
ARGS = ["a0", "a1", "a2", "a3"]


class Bail(Exception):
    pass


def s16(x):
    if x < 0:
        return x
    return x - 0x10000 if x & 0x8000 else x


def convert(addr):
    path = f"asm/funcs/func_{addr:08X}.s"
    lines = [l.rstrip() for l in open(path).read().split("\n")]
    body = [l.strip() for l in lines[5:] if l.strip()]
    if any(l.endswith(":") for l in body):
        raise Bail("labels")
    ops = []
    for l in body:
        m = INS.match(l)
        ops.append([m.group(1), m.group(2).strip()])
    # reg state: expression strings
    reg = {}
    kind = {}      # 'hi' -> (hi, idx)
    asm = [f"{o} {a}".strip() for o, a in ops]
    stmts, globs = [], {}
    argused = {}
    ptrargs = set()
    v0_written_unread = False
    last_write_v0 = -1
    v0_read_after = False
    fret = None
    f_read = False

    def get(r):
        if r == "zero":
            return "0"
        if r in kind and kind[r][0] == "hi":
            return f"0x{kind[r][1] << 16:08X}"
        if r not in reg:
            if r in ARGS:
                argused[r] = True
                return r
            raise Bail("read of unset " + r)
        return reg[r]

    def gname(a, ty):
        n = f"D_{a:08X}"
        if n in globs and globs[n] != ty:
            raise Bail("global type conflict")
        globs[n] = ty
        return n

    for i, (o, a) in enumerate(ops):
        if o in ("nop", "jr"):
            continue
        if o == "lui":
            m = re.match(r"^\$(\w+),\s*(0x[0-9A-Fa-f]+)$", a)
            r, imm = m.group(1), int(m.group(2), 16)
            kind[r] = ("hi", imm, i)
            reg.pop(r, None)
            continue
        m = MEM.match(a) if o in LOADS | STORES else None
        if m:
            rt, off, base = m.group(1), int(m.group(2)), m.group(3)
            ty = TYPES[o]
            if base in kind and kind[base][0] == "hi":
                hi, li = kind[base][1], kind[base][2]
                ad = (hi << 16) + off
                n = gname(ad, ty)
                asm[li] = f"lui ${base}, %hi({n})"
                asm[i] = f"{o} ${rt}, %lo({n})(${base})"
                lval = n
                if o == "lwc1" and ad < 0x8004D138:
                    import struct
                    d = open("extracted/code_main.bin", "rb").read()
                    fv = struct.unpack(">f", d[ad - 0x8004BA20:ad - 0x8004BA20 + 4])[0]
                    lval = repr(fv) + "f"
                    globs.pop(n, None)
            else:
                b = get(base)
                if base in ARGS:
                    ptrargs.add(base)
                lval = f"*({ty} *)({b} + {off})" if off else f"*({ty} *){b}"
                if base in ARGS:
                    lval = f"*({ty} *)((u8 *){b} + {off})" if off else f"*({ty} *){b}"
            if o in LOADS:
                key = "f0" if o == "lwc1" else rt
                reg[rt if o != "lwc1" else rt] = lval
                kind.pop(rt, None)
                if rt == "v0":
                    last_write_v0, v0_read_after = i, False
                if o == "lwc1":
                    fret = i
                    f_read = False
            else:
                if o == "swc1":
                    val = reg.get(rt, None)
                    if val is None:
                        raise Bail("swc1 unset")
                    if rt == "f0":
                        f_read = True
                else:
                    val = get(rt)
                if rt == "v0":
                    v0_read_after = True
                stmts.append(f"{lval} = {val};")
            continue
        # ALU
        mm = re.match(r"^\$(\w+),\s*\$(\w+),\s*(-?\w+)$", a)
        if o in ("addiu", "ori", "andi", "xori", "slti", "sltiu", "sll", "srl", "sra") and mm:
            rd, rs, imm = mm.group(1), mm.group(2), mm.group(3)
            imm = int(imm, 0)
            if o == "addiu" and rs in kind and kind[rs][0] == "hi":
                ad = ((kind[rs][1] << 16) + imm) & 0xFFFFFFFF
                if ad >= 0x80000000:
                    n = f"D_{ad:08X}"
                    globs[n] = "ARR"
                    asm[kind[rs][2]] = f"lui ${rs}, %hi({n})"
                    asm[i] = f"addiu ${rd}, ${rs}, %lo({n})"
                    reg[rd] = f"(s32)&{n}"
                else:
                    reg[rd] = str(ad)
                kind.pop(rd, None)
                if rd == "v0":
                    last_write_v0, v0_read_after = i, False
                continue
            if o == "ori" and rs in kind and kind[rs][0] == "hi":
                reg[rd] = f"0x{(kind[rs][1] << 16) | imm:08X}"
                kind.pop(rd, None)
                if rd == "v0":
                    last_write_v0, v0_read_after = i, False
                continue
            if rs == "zero" and o in ("addiu", "ori"):
                reg[rd] = str(s16(imm) if o == "addiu" else imm)
                kind.pop(rd, None)
                if rd == "v0":
                    last_write_v0, v0_read_after = i, False
                continue
            x = get(rs)
            if rs == "v0":
                v0_read_after = True
            expr = {"addiu": f"({x} + {s16(imm & 0xFFFF)})", "ori": f"({x} | 0x{imm:X})",
                    "andi": f"({x} & 0x{imm:X})", "xori": f"({x} ^ 0x{imm:X})",
                    "slti": f"({x} < {s16(imm & 0xFFFF)})", "sltiu": f"((u32){x} < {s16(imm & 0xFFFF)})",
                    "sll": f"({x} << {imm})", "srl": f"((u32){x} >> {imm})", "sra": f"({x} >> {imm})"}[o]
            reg[rd] = expr
            kind.pop(rd, None)
            if rd == "v0":
                last_write_v0, v0_read_after = i, False
            continue
        mm = re.match(r"^\$(\w+),\s*\$(\w+),\s*\$(\w+)$", a)
        if o in ("addu", "subu", "or", "and", "xor") and mm:
            rd, rs, rt = mm.groups()
            if o == "addu" and rt == "zero":
                reg[rd] = get(rs)
            else:
                sym = {"addu": "+", "subu": "-", "or": "|", "and": "&", "xor": "^"}[o]
                reg[rd] = f"({get(rs)} {sym} {get(rt)})"
            kind.pop(rd, None)
            if rd == "v0":
                last_write_v0, v0_read_after = i, False
            continue
        raise Bail("unsupported: " + o)
    # return value?
    ret = None
    if last_write_v0 >= 0 and not v0_read_after:
        ret = reg["v0"]
    if fret is not None and last_write_v0 < 0 and not f_read:
        ret = reg.get("f0")
    params = []
    for r in ARGS:
        if r in argused:
            params.append(r)
    # contiguous params from a0
    maxi = max([ARGS.index(r) for r in params], default=-1)
    plist = []
    for k in range(maxi + 1):
        r = ARGS[k]
        plist.append(f"{'u8 *' if r in ptrargs else 's32 '}{r}")
    ret_ty = "void"
    if ret is not None:
        ret_ty = "f32" if (fret is not None and last_write_v0 < 0) else "s32"
    ctx = ["typedef signed int s32; typedef unsigned int u32; typedef signed short s16;",
           "typedef unsigned short u16; typedef signed char s8; typedef unsigned char u8; typedef float f32;"]
    for n, ty in globs.items():
        ctx.append(f"extern {'s32' if ty == 'ARR' else ty} {n}{'[]' if ty == 'ARR' else ''};")
    src = f"{ret_ty} func_{addr:08X}({', '.join(plist) or 'void'}) {{ " + " ".join(stmts)
    if ret is not None:
        src += f" return {ret};"
    src += " }"
    target = f"glabel func_{addr:08X}\n" + "\n".join(asm) + "\n"
    return {"name": f"func_{addr:08X}", "asm": target, "ctx": "\n".join(ctx) + "\n", "src": src}


if __name__ == "__main__":
    out = []
    for a in sys.argv[1:]:
        try:
            out.append(convert(int(a, 16)))
        except Bail as e:
            out.append({"name": f"func_{int(a, 16):08X}", "bail": str(e)})
    print(json.dumps(out))
