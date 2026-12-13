"""Read the PC port's XG2_AUDIT files and list what is likely drawn wrong.

Run the port with XG2_AUDIT=1 (it writes port/run/xg2_audit_states.txt and xg2_audit_data.txt), play
through what should be checked, then:  py tools/render_audit.py [port/run]

1. Render states: every distinct state the game drew triangles with (combiner, other modes, texture
   tiles), checked against what libultraship's renderer handles. A state it cannot reproduce is listed
   with the triangles drawn with it and an example texture and command address.
2. Data: vertices, matrices, display lists, textures and palettes that the port converted as something
   else (romdata.cpp's conversion map), and vertex loads that look still byte-swapped.
"""
import os
import re
import sys
from collections import defaultdict

# ---------------------------------------------------------------- combiner
CC_A = ["COMB", "TEX0", "TEX1", "PRIM", "SHADE", "ENV", "1", "NOISE"]
CC_B = ["COMB", "TEX0", "TEX1", "PRIM", "SHADE", "ENV", "CENTER", "K4"]
CC_C = ["COMB", "TEX0", "TEX1", "PRIM", "SHADE", "ENV", "SCALE", "COMB_A", "TEX0_A", "TEX1_A", "PRIM_A",
        "SHADE_A", "ENV_A", "LOD", "PLOD", "K5"]
CC_D = ["COMB", "TEX0", "TEX1", "PRIM", "SHADE", "ENV", "1", "0"]
AC_ABD = ["COMB", "TEX0", "TEX1", "PRIM", "SHADE", "ENV", "1", "0"]
AC_C = ["LOD", "TEX0", "TEX1", "PRIM", "SHADE", "ENV", "PLOD", "0"]


def combiner(cc):
    """libultraship's packing (interpreter.cpp GenerateCC): per cycle i, bits i*28 + ..."""
    out = []
    for i in range(2):
        a = (cc >> (i * 28)) & 0xF
        b = (cc >> (i * 28 + 4)) & 0xF
        c = (cc >> (i * 28 + 8)) & 0x1F
        d = (cc >> (i * 28 + 13)) & 7
        aa = (cc >> (i * 28 + 16)) & 7
        ab = (cc >> (i * 28 + 19)) & 7
        ac = (cc >> (i * 28 + 22)) & 7
        ad = (cc >> (i * 28 + 25)) & 7
        rgb = (CC_A[a] if a < 8 else "0", CC_B[b] if b < 8 else "0", CC_C[c] if c < 16 else "0", CC_D[d])
        alpha = (AC_ABD[aa], AC_ABD[ab], AC_C[ac], AC_ABD[ad])
        out.append((rgb, alpha))
    return out


def fmt_cycle(rgb, alpha):
    def f(t):
        a, b, c, d = t
        if c == "0" or a == b:
            return d
        return f"({a}-{b})*{c}+{d}"
    return f"rgb {f(rgb)}, a {f(alpha)}"


def used(rgb, alpha):
    """inputs a cycle really reads (a*0 terms dropped)"""
    a, b, c, d = rgb
    s = {d}
    if c != "0" and a != b:
        s |= {a, b, c}
    a, b, c, d = alpha
    s |= {d + "@a"}
    if c != "0" and a != b:
        s |= {a + "@a", b + "@a", c + "@a"}
    return s


# ---------------------------------------------------------------- blender
BL_PM = ["IN", "MEM", "BL", "FOG"]
BL_A = ["IN_A", "FOG_A", "SHADE_A", "0"]
BL_B = ["1MA", "MEM_A", "1", "0"]


def blender(oml):
    cyc = []
    for i in range(2):  # cycle 1 = the high bit pair of each field
        p = (oml >> (30 - 2 * i)) & 3
        a = (oml >> (26 - 2 * i)) & 3
        m = (oml >> (22 - 2 * i)) & 3
        b = (oml >> (18 - 2 * i)) & 3
        cyc.append((BL_PM[p], BL_A[a], BL_PM[m], BL_B[b]))
    return cyc


def blend_kind(f, force_bl=True):
    p, a, m, b = f
    # (p*a + m*b) / (a + b)
    if a == "0" and b == "0":
        return "zero"
    if (p == m and p == "IN") or (a == "0" and m == "IN") or (b == "0" and p == "IN"):
        return "pass"
    if p == "IN" and a == "IN_A" and m == "MEM" and b == "1MA":
        return "alpha" if force_bl else "aa_opa"  # without FORCE_BL: opaque, blended only on edges
    if p == "IN" and a == "IN_A" and m == "MEM" and b == "MEM_A" and not force_bl:
        return "aa_edge"  # anti-aliased opaque (G_RM_AA_*): libultraship draws it opaque
    if m == "MEM" and a == "0" and b == "1":
        return "invisible"  # keeps the framebuffer: libultraship's "invisible" (depth only)
    if p == "FOG" and a == "SHADE_A" and m == "IN" and b == "1MA":
        return "fog"
    if p == "BL" and m == "IN" and b == "1MA":
        return "blendcolour"
    if p == "IN" and a == "0" and m == "MEM" and b == "1":
        return "invisible"
    return "other"


# ---------------------------------------------------------------- tiles
FMT = ["RGBA", "YUV", "CI", "IA", "I", "?5", "?6", "?7"]
SIZ = ["4b", "8b", "16b", "32b"]


def check_state(cc, omh, oml, geo, tiles):
    """-> list of (problem class, detail)"""
    probs = []
    two = ((omh >> 20) & 3) == 1
    cycles = combiner(cc)
    if not two:
        cycles = cycles[:1]
    cyc_type = (omh >> 20) & 3
    if cyc_type >= 2:
        probs.append(("cycle type " + ["1CYC", "2CYC", "COPY", "FILL"][cyc_type] + " on triangles", ""))
    reads = [used(*c) for c in cycles]
    allreads = set().union(*reads)
    for name, why in (("NOISE", "noise input (approximated)"), ("CENTER", "chroma key centre"),
                      ("SCALE", "chroma key scale"), ("K4", "YUV convert K4"), ("K5", "YUV convert K5"),
                      ("LOD", "LOD fraction (libultraship guesses it from distance)"),
                      ("LOD@a", "LOD fraction in alpha (libultraship guesses it from distance)")):
        if name in allreads:
            probs.append((("INFO: " if name == "NOISE" else "") + "combiner: " + why, ""))
    if "COMB" in reads[0] or "COMB@a" in reads[0]:
        probs.append(("combiner: first cycle reads COMBINED (last pixel's value on the N64)", ""))
    # othermode H
    if (omh >> 17) & 3:
        probs.append(("texture detail/sharpen (G_TD_*) not supported", ""))
    if (omh >> 16) & 1:
        probs.append(("texture LOD / mipmapping (G_TL_LOD)", ""))
    filt = (omh >> 12) & 3
    if filt == 3:
        probs.append(("texture filter AVERAGE", ""))
    conv = (omh >> 9) & 7
    if conv != 6 and any(t in allreads for t in ("TEX0", "TEX1", "TEX0_A", "TEX1_A")):
        probs.append(("texture convert (YUV) mode %d" % conv, ""))
    if (omh >> 8) & 1:
        probs.append(("chroma key (G_CK_KEY)", ""))
    if not (omh >> 19) & 1 and geo & 0x4:  # 3D shaded geometry without perspective correction
        probs.append(("INFO: no perspective correction (G_TP_NONE), libultraship always corrects", ""))
    # othermode L
    ac = oml & 3
    if ac == 3:
        probs.append(("alpha compare DITHER (drawn as noise discard)", ""))
    bl = blender(oml)
    final = bl[1] if two else bl[0]
    kinds = [blend_kind(f, bool(oml & 0x4000)) for f in bl]
    fk = kinds[1] if two else kinds[0]
    if two and kinds[0] not in ("pass", "fog", "blendcolour", "invisible") and kinds[1] != "invisible":
        probs.append(("blender cycle 1 formula " + "/".join(bl[0]) + " (libultraship only knows fog there)", ""))
    if fk == "other":
        probs.append(("blender formula " + "/".join(final) + " (libultraship: opaque or IN_A/1MA only)", ""))
    if fk == "aa_opa":
        probs.append(("INFO: IN/IN_A/MEM/1MA without FORCE_BL: N64 opaque (edges blended), libultraship "
                      "alpha-blends: differs where texel/shade alpha < 1", ""))
    if (oml >> 10) & 3 == 1:
        probs.append(("ZMODE_INTER (interpenetrating)", ""))
    # tiles really sampled
    sampled = set()
    c1 = reads[0]
    if {"TEX0", "TEX0_A", "TEX0@a"} & c1:
        sampled.add(0)
    if {"TEX1", "TEX1_A", "TEX1@a"} & c1:
        sampled.add(1)
    if two:
        c2 = reads[1]
        if {"TEX0", "TEX0_A", "TEX0@a"} & c2:
            sampled.add(1)
        if {"TEX1", "TEX1_A", "TEX1@a"} & c2:
            sampled.add(0)
    for i in sorted(sampled):
        t = tiles[i]
        f, z = t["fmt"], t["siz"]
        name = FMT[f] + SIZ[z]
        if f == 1:
            probs.append(("texture format YUV", name))
        elif f == 0 and z in (0, 1) and not (omh >> 14) & 3:
            probs.append(("texture format %s without TLUT (libultraship reads it as I)" % name, name))
        elif f in (3, 4) and z == 3:
            probs.append(("texture format %s" % name, name))
        elif f == 2 and z >= 2:
            probs.append(("texture format %s" % name, name))
    return probs, cycles, bl


LINE = re.compile(r"cc ([0-9A-F]{16}) omh ([0-9A-F]{8}) oml ([0-9A-F]{8}) geo ([0-9A-F]{8})(.*?) \| tris (\d+) "
                  r"tex ([0-9A-F]{8}) ([0-9A-F]{8}) cmd ([0-9A-F]{8})")
TILE = re.compile(r"t(\d) fmt (\d+) siz (\d+) cm (\d+)/(\d+) mask (\d+)/(\d+) shift (\d+)/(\d+) line (\d+) "
                  r"tmem (\d+) pal (\d+) neg (\d+)")


def main():
    d = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "..", "port", "run")
    states = open(os.path.join(d, "xg2_audit_states.txt")).read().splitlines()
    groups = defaultdict(list)  # problem -> [(tris, example)]
    total_tris = 0
    for l in states:
        m = LINE.match(l)
        if not m:
            continue
        cc, omh, oml, geo = (int(m.group(i), 16) for i in range(1, 5))
        tiles = [None, None]
        for t in TILE.findall(m.group(5)):
            tiles[int(t[0])] = dict(fmt=int(t[1]), siz=int(t[2]))
        tris = int(m.group(6))
        total_tris += tris
        probs, cycles, bl = check_state(cc, omh, oml, geo, tiles)
        desc = "; ".join("c%d %s" % (i + 1, fmt_cycle(*c)) for i, c in enumerate(cycles))
        desc += " | blend " + " , ".join("/".join(f) for f in (bl if len(cycles) == 2 else bl[:1]))
        ex = "tex %s %s cmd %s | %s" % (m.group(7), m.group(8), m.group(9), desc)
        for p, _ in probs:
            groups[p].append((tris, ex))
    print("== render states: %d distinct, %d triangles" % (len(states), total_tris))
    for p, lst in sorted(groups.items(), key=lambda kv: (kv[0].startswith("INFO"), -sum(t for t, _ in kv[1]))):
        lst.sort(key=lambda x: -x[0])
        print("\n%s: %d states, %d triangles" % (p, len(lst), sum(t for t, _ in lst)))
        for tris, ex in lst[:4]:
            print("    %7d  %s" % (tris, ex))
    # data
    path = os.path.join(d, "xg2_audit_data.txt")
    if not os.path.exists(path):
        return
    data = open(path).read().splitlines()
    meaning = {
        1: "left as ROM bytes (never converted)", 2: "typed u16", 4: "converted as 32-bit words",
        8: "auto-typed as 32-bit words", 16: "a display list", 32: "vertices", 64: "a matrix", 128: "texture bytes",
    }
    dgroups = defaultdict(list)
    for l in data:
        m = re.match(r"(.*?) (N64|heap) ([0-9A-F]{8}) \(cmd at ([0-9A-F]{8})\): (.*)", l)
        if not m:
            continue
        use, where, addr, cmd, what = m.groups()
        km = re.search(r"kinds ([0-9A-F]{3})", what)
        if km:
            k = int(km.group(1), 16)
            key = "%s also/instead %s" % (use, ", ".join(v for b, v in meaning.items() if k & b))
        else:
            key = use
        dgroups[key].append("%s %s (cmd %s) %s" % (where, addr, cmd, what))
    print("\n== data: %d findings" % len(data))
    print("   (overlay 1's area 800B55C0-800E6E3C is scratch memory during races: findings there from a race"
          " are usually stale tags, not conversions)")
    for k, lst in sorted(dgroups.items(), key=lambda kv: -len(kv[1])):
        print("\n%s: %d" % (k, len(lst)))
        for e in lst[:6]:
            print("    " + e)


if __name__ == "__main__":
    main()
