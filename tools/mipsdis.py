#!/usr/bin/env python3
"""Minimal MIPS III (R4300i) disassembler for raw big-endian binaries.

Usage: python tools/mipsdis.py <bin> <vram> [out.s]
Writes a listing with 'func_XXXXXXXX:' labels at jal targets and
'L_XXXXXXXX:' labels at branch/j targets.
"""
import struct
import sys

R = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3",
     "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
     "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]
SPECIAL = {0x00: "sll", 0x02: "srl", 0x03: "sra", 0x04: "sllv", 0x06: "srlv",
           0x07: "srav", 0x08: "jr", 0x09: "jalr", 0x0C: "syscall", 0x0D: "break",
           0x0F: "sync", 0x10: "mfhi", 0x11: "mthi", 0x12: "mflo", 0x13: "mtlo",
           0x14: "dsllv", 0x16: "dsrlv", 0x17: "dsrav", 0x18: "mult", 0x19: "multu",
           0x1A: "div", 0x1B: "divu", 0x1C: "dmult", 0x1D: "dmultu", 0x1E: "ddiv",
           0x1F: "ddivu", 0x20: "add", 0x21: "addu", 0x22: "sub", 0x23: "subu",
           0x24: "and", 0x25: "or", 0x26: "xor", 0x27: "nor", 0x2A: "slt",
           0x2B: "sltu", 0x2C: "dadd", 0x2D: "daddu", 0x2E: "dsub", 0x2F: "dsubu",
           0x30: "tge", 0x31: "tgeu", 0x32: "tlt", 0x33: "tltu", 0x34: "teq",
           0x36: "tne", 0x38: "dsll", 0x3A: "dsrl", 0x3B: "dsra", 0x3C: "dsll32",
           0x3E: "dsrl32", 0x3F: "dsra32"}
IMM = {0x08: "addi", 0x09: "addiu", 0x0A: "slti", 0x0B: "sltiu", 0x0C: "andi",
       0x0D: "ori", 0x0E: "xori", 0x18: "daddi", 0x19: "daddiu"}
MEM = {0x20: "lb", 0x21: "lh", 0x22: "lwl", 0x23: "lw", 0x24: "lbu", 0x25: "lhu",
       0x26: "lwr", 0x27: "lwu", 0x28: "sb", 0x29: "sh", 0x2A: "swl", 0x2B: "sw",
       0x2C: "sdl", 0x2D: "sdr", 0x2E: "swr", 0x2F: "cache", 0x30: "ll",
       0x31: "lwc1", 0x34: "lld", 0x35: "ldc1", 0x37: "ld", 0x38: "sc",
       0x39: "swc1", 0x3C: "scd", 0x3D: "sdc1", 0x3F: "sd"}
BR2 = {0x04: "beq", 0x05: "bne", 0x14: "beql", 0x15: "bnel"}
BR1 = {0x06: "blez", 0x07: "bgtz", 0x16: "blezl", 0x17: "bgtzl"}
REGIMM = {0: "bltz", 1: "bgez", 2: "bltzl", 3: "bgezl", 16: "bltzal", 17: "bgezal"}
FPU = {0x00: "add", 0x01: "sub", 0x02: "mul", 0x03: "div", 0x04: "sqrt", 0x05: "abs",
       0x06: "mov", 0x07: "neg", 0x08: "round.l", 0x09: "trunc.l", 0x0A: "ceil.l",
       0x0B: "floor.l", 0x0C: "round.w", 0x0D: "trunc.w", 0x0E: "ceil.w",
       0x0F: "floor.w", 0x20: "cvt.s", 0x21: "cvt.d", 0x24: "cvt.w", 0x25: "cvt.l"}
CC = ["f", "un", "eq", "ueq", "olt", "ult", "ole", "ule", "sf", "ngle", "seq",
      "ngl", "lt", "nge", "le", "ngt"]


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


def dis(w, pc):
    """Return (text, kind, target). kind: None | 'jal' | 'j' | 'br'."""
    op = w >> 26
    rs, rt, rd, sa, fn = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
    imm = w & 0xFFFF
    if w == 0:
        return "nop", None, None
    if op == 0:
        n = SPECIAL.get(fn)
        if n is None:
            return f".word 0x{w:08X}", None, None
        if fn in (0, 2, 3, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F):
            return f"{n} ${R[rd]}, ${R[rt]}, {sa}", None, None
        if fn in (4, 6, 7, 0x14, 0x16, 0x17):
            return f"{n} ${R[rd]}, ${R[rt]}, ${R[rs]}", None, None
        if fn == 8:
            return f"jr ${R[rs]}", None, None
        if fn == 9:
            return f"jalr ${R[rd]}, ${R[rs]}", None, None
        if fn in (0x10, 0x12):
            return f"{n} ${R[rd]}", None, None
        if fn in (0x11, 0x13):
            return f"{n} ${R[rs]}", None, None
        if 0x18 <= fn <= 0x1F or 0x30 <= fn <= 0x36:
            return f"{n} ${R[rs]}, ${R[rt]}", None, None
        if fn in (0x0C, 0x0D, 0x0F):
            return n, None, None
        return f"{n} ${R[rd]}, ${R[rs]}, ${R[rt]}", None, None
    if op == 1:
        n = REGIMM.get(rt)
        if n is None:
            return f".word 0x{w:08X}", None, None
        t = pc + 4 + (s16(imm) << 2)
        return f"{n} ${R[rs]}, L_{t:08X}", "br", t
    if op == 2 or op == 3:
        t = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
        if op == 3:
            return f"jal func_{t:08X}", "jal", t
        return f"j L_{t:08X}", "j", t
    if op in BR2:
        t = pc + 4 + (s16(imm) << 2)
        return f"{BR2[op]} ${R[rs]}, ${R[rt]}, L_{t:08X}", "br", t
    if op in BR1:
        t = pc + 4 + (s16(imm) << 2)
        return f"{BR1[op]} ${R[rs]}, L_{t:08X}", "br", t
    if op == 0x0F:
        return f"lui ${R[rt]}, 0x{imm:04X}", None, None
    if op in IMM:
        if op in (0x0C, 0x0D, 0x0E):
            return f"{IMM[op]} ${R[rt]}, ${R[rs]}, 0x{imm:04X}", None, None
        return f"{IMM[op]} ${R[rt]}, ${R[rs]}, {s16(imm)}", None, None
    if op in MEM:
        if op in (0x31, 0x35, 0x39, 0x3D):
            return f"{MEM[op]} $f{rt}, {s16(imm)}(${R[rs]})", None, None
        return f"{MEM[op]} ${R[rt]}, {s16(imm)}(${R[rs]})", None, None
    if op == 0x10:
        if rs == 0:
            return f"mfc0 ${R[rt]}, $c0_{rd}", None, None
        if rs == 4:
            return f"mtc0 ${R[rt]}, $c0_{rd}", None, None
        if w == 0x42000018:
            return "eret", None, None
        return f".word 0x{w:08X}", None, None
    if op == 0x11:
        if rs in (0, 1, 2, 4, 5, 6):
            n = {0: "mfc1", 1: "dmfc1", 2: "cfc1", 4: "mtc1", 5: "dmtc1", 6: "ctc1"}[rs]
            return f"{n} ${R[rt]}, $f{rd}", None, None
        if rs == 8:
            t = pc + 4 + (s16(imm) << 2)
            n = ["bc1f", "bc1t", "bc1fl", "bc1tl"][rt & 3]
            return f"{n} L_{t:08X}", "br", t
        fmt = {16: "s", 17: "d", 20: "w", 21: "l"}.get(rs)
        if fmt is None:
            return f".word 0x{w:08X}", None, None
        if fn >= 0x30:
            return f"c.{CC[fn & 15]}.{fmt} $f{rd}, $f{rt}", None, None
        n = FPU.get(fn)
        if n is None:
            return f".word 0x{w:08X}", None, None
        if fn in (0, 1, 2, 3):
            return f"{n}.{fmt} $f{sa}, $f{rd}, $f{rt}", None, None
        return f"{n}.{fmt} $f{sa}, $f{rd}" if n.startswith("cvt") or fn >= 4 else f".word 0x{w:08X}", None, None
    return f".word 0x{w:08X}", None, None


def main():
    data = open(sys.argv[1], "rb").read()
    vram = int(sys.argv[2], 0)
    out = open(sys.argv[3], "w") if len(sys.argv) > 3 else sys.stdout
    n = len(data) // 4
    words = struct.unpack(f">{n}I", data[:n * 4])
    decoded = [dis(w, vram + i * 4) for i, w in enumerate(words)]
    funcs, labels = set(), set()
    for text, kind, t in decoded:
        if kind == "jal":
            funcs.add(t)
        elif kind in ("j", "br"):
            labels.add(t)
    for i, (text, kind, t) in enumerate(decoded):
        pc = vram + i * 4
        if pc in funcs:
            out.write(f"\nfunc_{pc:08X}:\n")
        elif pc in labels:
            out.write(f"L_{pc:08X}:\n")
        out.write(f"/* {pc:08X} {words[i]:08X} */  {text}\n")


if __name__ == "__main__":
    main()
