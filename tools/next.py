#!/usr/bin/env python3
"""Dump the next unmatched functions of a block, compactly, with float literals and
jump tables resolved. usage: next.py BLOCK [count] [maxsize]
BLOCK = overlay_0|overlay_1|overlay_2 (main code: use 'funcs')."""
import glob, os, re, struct, sys

BLOCKS = {"code_main": 0x8004BA20, "overlay_0": 0x80096540,
          "overlay_1": 0x800B55C0, "overlay_2": 0x800E6E40}
DATA = {n: open(f"extracted/{n}.bin", "rb").read() for n in BLOCKS}


def rd(addr, n):
    for name, base in BLOCKS.items():
        d = DATA[name]
        if base <= addr < base + len(d):
            return d[addr - base:addr - base + n]
    return None


def main():
    blk = sys.argv[1]
    cnt = int(sys.argv[2]) if len(sys.argv) > 2 else 4
    maxsz = int(sys.argv[3]) if len(sys.argv) > 3 else 100000
    src = "src/funcs" if blk == "funcs" else f"src/{blk}"
    asmdir = "asm/funcs" if blk == "funcs" else f"asm/{blk}"
    done = {os.path.basename(f)[:8] for f in glob.glob(f"{src}/*.c")}
    skip = set(re.findall(r"\b([0-9A-F]{8})\b", (open("docs/skip.txt").read() + (open("docs/skip_pending.txt").read() if os.path.exists("docs/skip_pending.txt") else "") + (open("docs/skip_dl.txt").read() if os.path.exists("docs/skip_dl.txt") else ""))))
    rows = [l.split() for l in open(f"{asmdir}/index.tsv").readlines()[1:]]
    rows = [r for r in rows if r[0] not in done and r[0] not in skip and 8 < int(r[1]) <= maxsz]
    if blk == "funcs":
        rows = [r for r in rows if 0x8004D138 <= int(r[0], 16) < 0x80074E00]
    def spawn_idiom(addr):
        # unsolved pattern: >=5 consecutive loads from one base reg into distinct regs (see NOTES)
        run, base, dsts, half = 0, None, set(), False
        for ln in open(f"{asmdir}/func_{addr}.s").read().splitlines():
            m = re.match(r"\s*l(?:hu|h|w) \$(\w+), \d+\(\$(\w+)\)", ln)
            if m and (base is None or m.group(2) == base) and m.group(1) not in dsts:
                base = m.group(2); dsts.add(m.group(1)); run += 1; half = half or ln.strip().startswith("lh")
                if run >= 5 and half:
                    return True
            elif not ln.strip().startswith(("lui", "addiu $at")):
                run, base, dsts, half = 0, None, set(), False
        return False
    if "--all" not in sys.argv:
        rows = [r for r in rows if not spawn_idiom(r[0])]
    rows.sort(key=lambda r: int(r[1]))
    use_m2c = "--m2c" in sys.argv
    for r in rows[:cnt]:
        lines = open(f"{asmdir}/func_{r[0]}.s").read().splitlines()[5:]
        print(f"=== {r[0]} ({r[1]}B)")
        if use_m2c:
            import subprocess
            out = subprocess.run([sys.executable, os.path.join(os.path.dirname(__file__), "m2c_run.py"), r[0], blk],
                                 capture_output=True, text=True).stdout
            print(out)
            notes = []
        hi = {}
        for ln in lines:
            s = ln.strip()
            note = ""
            m = re.match(r"lui \$(\w+), (0x[0-9A-F]+|\d+)", s)
            if m:
                hi[m.group(1)] = int(m.group(2), 0) << 16
            m = re.match(r"(lwc1|ldc1) \$f\d+, (-?\d+)\(\$(\w+)\)", s)
            if m and m.group(3) in hi:
                a = (hi[m.group(3)] + int(m.group(2))) & 0xFFFFFFFF
                b = rd(a, 8 if m.group(1) == "ldc1" else 4)
                if b:
                    v = struct.unpack(">d" if m.group(1) == "ldc1" else ">f", b)[0]
                    note = f"   ; {a:08X}={v:g}"
            m = re.match(r"addiu \$(\w+), \$(\w+), (-?\d+)", s)
            if m and m.group(2) in hi and m.group(1) == m.group(2):
                a = (hi[m.group(2)] + int(m.group(3))) & 0xFFFFFFFF
                note = f"   ; &{a:08X}"
                if any("jr $v0" in x or "jr $v1" in x for x in lines):
                    b = rd(a, 4)
                    if b and 0x80000000 <= struct.unpack(">I", b)[0] < 0x80200000:
                        ents = []
                        for k in range(32):
                            w = rd(a + 4 * k, 4)
                            w = struct.unpack(">I", w)[0] if w else 0
                            if not (int(r[0], 16) <= w < int(r[0], 16) + int(r[1])):
                                break
                            ents.append(f"{w & 0xFFFF:04X}")
                        if len(ents) > 2:
                            note += " jt[" + " ".join(ents) + "]"
            if use_m2c:
                if note:
                    print("  ;" + note)
            else:
                print("  " + s + note)


if __name__ == "__main__":
    main()
