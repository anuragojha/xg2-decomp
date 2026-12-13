#!/usr/bin/env python3
"""Run m2c on one of our split asm files. usage: m2c_run.py ADDR [block] [extra m2c args]
block = funcs|overlay_0|overlay_1|overlay_2 (auto-detected when omitted)."""
import os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
M2C = os.path.join(HERE, "..", "toolchain", "ext", "m2c", "m2c.py")


def find(addr, block=None):
    for b in ([block] if block else ["funcs", "overlay_0", "overlay_1", "overlay_2"]):
        p = f"asm/{b}/func_{addr}.s"
        if os.path.exists(p):
            return p
    sys.exit(f"no asm for {addr}")


BLOCKS = {"code_main": 0x8004BA20, "overlay_0": 0x80096540,
          "overlay_1": 0x800B55C0, "overlay_2": 0x800E6E40}


def rd32(addr):
    import struct
    for name, base in BLOCKS.items():
        p = f"extracted/{name}.bin"
        if os.path.exists(p):
            d = open(p, "rb").read()
            if base <= addr < base + len(d) - 3:
                return struct.unpack(">I", d[addr - base:addr - base + 4])[0]
    return None


def add_jtables(text, loose=False):
    """Give m2c the jump tables: label the case targets, name the table jtbl_X
    and append it as .rodata."""
    lines = text.splitlines()
    m = re.search(r"^func_([0-9A-F]{8}):", text, re.M)
    if not m or not re.search(r"jr \$(?!ra)", text):
        return text
    start = int(m.group(1), 16)
    # address of every instruction line
    addr, pc, body = {}, start, False
    for i, ln in enumerate(lines):
        s = ln.strip()
        if s.startswith("func_"):
            body = True
            continue
        if body and s and not s.endswith(":") and not s.startswith("."):
            addr[i] = pc
            pc += 4
    end = pc
    hi, tables, labels = {}, {}, set()
    for i, ln in enumerate(lines):
        s = ln.strip()
        mm = re.match(r"lui \$(\w+), (0x[0-9A-Fa-f]+|\d+)$", s)
        if mm:
            hi[mm.group(1)] = (i, int(mm.group(2), 0) << 16)
            continue
        mm = re.match(r"addiu \$(\w+), \$(\w+), (-?\d+)$", s)
        if mm and mm.group(2) in hi and (loose or mm.group(1) == mm.group(2)):
            li, h = hi.pop(mm.group(2))
            a = (h + int(mm.group(3))) & 0xFFFFFFFF
            ents = []
            while True:
                w = rd32(a + 4 * len(ents))
                if w is None or not (start <= w < end) or len(ents) > 256:
                    break
                ents.append(w)
            if len(ents) >= 3:
                name = f"jtbl_{a:08X}"
                lines[li] = re.sub(r", \S+$", f", %hi({name})", lines[li])
                lines[i] = re.sub(r", -?\d+$", f", %lo({name})", lines[i])
                tables[name] = ents
                labels.update(ents)
    if not tables:
        return text
    out = []
    have = set(re.findall(r"^L_([0-9A-F]{8}):", text, re.M))
    for i, ln in enumerate(lines):
        if i in addr and addr[i] in labels and f"{addr[i]:08X}" not in have:
            out.append(f"L_{addr[i]:08X}:")
        out.append(ln)
    out.append(".section .rodata")
    for name, ents in tables.items():
        out.append(f"glabel {name}")
        out += [f".word L_{w:08X}" for w in ents]
    out.append(".section .text")
    return "\n".join(out) + "\n"


def convert(text, loose=False):
    text = add_jtables(text, loose)
    # m2c treats every non-dot label as a function start: make branch labels local
    text = re.sub(r"\bL_([0-9A-F]{8})\b", r".L\1", text)
    text = text.replace(".global ", "glabel ").replace("\nfunc_", "\n#func_", 1)
    out = []
    for ln in text.splitlines():
        if ln.startswith("#func_"):
            continue
        out.append(ln)
    return "\n".join(out) + "\n"


def main():
    addr = sys.argv[1].upper()
    block = sys.argv[2] if len(sys.argv) > 2 and not sys.argv[2].startswith("-") else None
    extra = [a for a in sys.argv[2:] if a != block]
    src = open(find(addr, block)).read()
    for loose in (False, True):
        with tempfile.NamedTemporaryFile("w", suffix=".s", delete=False) as f:
            f.write(convert(src, loose))
            tmp = f.name
        args = [sys.executable, M2C, "-t", "mips-gcc-c", "--no-casts", tmp] + extra
        if os.path.exists("include/m2c_ctx.h"):
            args[2:2] = ["--context", "include/m2c_ctx.h"]
        r = subprocess.run(args, capture_output=True, text=True)
        os.unlink(tmp)
        if "determine jump table" not in r.stdout:
            break
    sys.stdout.write(r.stdout)
    if r.returncode:
        sys.stdout.write(r.stderr[-2000:])


if __name__ == "__main__":
    main()
