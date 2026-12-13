#!/usr/bin/env python3
"""Turn asm/funcs/func_X.s into decomp.me-ready symbolic asm.
usage: mksym.py addr... -> prints asm (compact) ; lui/lw pairs -> %hi/%lo(D_xxxxxxxx)."""
import re, sys
def conv(a):
    L = []
    for l in open(f"asm/funcs/func_{a:08X}.s"):
        l = re.sub(r"/\*.*?\*/", "", l).strip()
        if not l or l.startswith(".") or l == f"func_{a:08X}:": continue
        L.append(l)
    hi = {}; out = []; syms = {}; calls = set()
    for i, l in enumerate(L):
        m = re.match(r"(\w+)\s*(.*)", l)
        if l.endswith(":"):
            out.append(l); continue
        o, args = m.group(1), m.group(2)
        mm = re.match(r"lui \$(\w+), (0x[0-9A-Fa-f]+)", l)
        if mm:
            hi[mm.group(1)] = (int(mm.group(2), 16), len(out)); out.append(l); continue
        mm = re.match(r"(\w+) (\$\w+), (-?\d+)\(\$(\w+)\)$", l)
        if mm and mm.group(4) in hi:
            h, li = hi[mm.group(4)]; ad = ((h << 16) + int(mm.group(3))) & 0xFFFFFFFF
            n = f"D_{ad:08X}"; syms[n] = 1
            out[li] = f"lui ${mm.group(4)}, %hi({n})"
            out.append(f"{mm.group(1)} {mm.group(2)}, %lo({n})(${mm.group(4)})")
            if mm.group(2)[1:] == mm.group(4) and o.startswith("l"): hi.pop(mm.group(4), None)
            continue
        mm = re.match(r"addiu \$(\w+), \$(\w+), (-?\d+)$", l)
        if mm and mm.group(2) in hi:
            h, li = hi[mm.group(2)]; ad = ((h << 16) + int(mm.group(3))) & 0xFFFFFFFF
            n = f"D_{ad:08X}"; syms[n] = 1
            out[li] = f"lui ${mm.group(2)}, %hi({n})"
            out.append(f"addiu ${mm.group(1)}, ${mm.group(2)}, %lo({n})")
            continue
        mm = re.match(r"jal (func_\w+)", l)
        if mm: calls.add(mm.group(1))
        # redefinition kills hi tracking
        d = re.match(r"\w+ \$(\w+),", l)
        if d and d.group(1) in hi and not o.startswith(("sw","sh","sb","lwc1","swc1")): hi.pop(d.group(1))
        out.append(l)
    return f"glabel func_{a:08X}\n" + "\n".join(out).replace("L_", ".L_") + "\n", sorted(syms), sorted(calls)
if __name__ == "__main__":
    for x in sys.argv[1:]:
        a, s, c = conv(int(x, 16))
        print("###", x, "syms:", " ".join(s), "calls:", " ".join(c)); print(a)
