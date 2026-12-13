"""funcaudit.py: for the functional (NON_MATCHING) build, report every unmatched function's best draft and what
splicing it would need: compiled size vs the original slot, local .rodata references (float literals, jump
tables) that tools/build.py currently copies from the original bytes, and compile failures.

Best draft per address = lowest score in perm/SCORES.txt (run tools/scoreall.py first)."""
import os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def best_drafts():
    best = {}
    for l in open(os.path.join(ROOT, "perm", "SCORES.txt")):
        if not l.strip():
            continue
        sc, f = l.split()
        a = os.path.basename(f)[:8].upper()
        if a not in best or int(sc) < best[a][0]:
            best[a] = (int(sc), f)
    return best


def rodata_relocs(objpath):
    data = open(objpath, "rb").read()
    S, syms, relocs = cc.parse_elf(data)
    n_lit = n_jt = 0
    for (off, si, typ, add) in relocs.get(".text", []):
        sym = syms[si]
        sec = S[sym["shndx"]]["name"] if sym["shndx"] < len(S) else ""
        if not sym["name"] and sec in (".rdata", ".rodata") and typ == cc.R_MIPS_LO16:
            w, = struct.unpack_from(">I", data, [s for s in S if s["name"] == ".text"][0]["off"] + off)
            if (w >> 26) in (0x31, 0x35):
                n_lit += 1
            else:
                n_jt += 1
    return n_lit, n_jt


def main():
    os.chdir(ROOT)
    code = cc.code_image()
    ctx = os.path.join(ROOT, "include", "common.h")
    rows = []
    best = best_drafts()
    files = [f for _, f in best.values()]
    res = {s: (obj, err) for s, obj, err in cc.build(files, ctx, "-O2 -ffast-math")}
    for a, (sc, f) in sorted(best.items()):
        obj, err = res.get(f, (None, "missing"))
        if err or not obj or not os.path.exists(obj + ".o"):
            rows.append((a, sc, f, "COMPILE", 0, 0, 0, 0)); continue
        ok, msg = cc.check(f, obj, code, False)
        mine = cc.LAST.get("mine", b"")
        tsize = cc.target_size(int(a, 16)) or 0
        mk = cc.LAST.get("mask", [])
        lit = sum(1 for m in mk if m == 0xFFFF0000)
        jt = sum(1 for m in mk if m == 0)
        status = "fits" if len(mine) <= tsize else "GROWS"
        rows.append((a, sc, f, status, len(mine), tsize, lit, jt))
    for r in rows:
        print("%s %5d %-30s %-7s mine=%5d slot=%5d lit=%3d jt=%2d" % r)
    n = len(rows)
    print("total %d; grow %d; compile fail %d; with jump tables %d; with float literals %d" % (
        n, sum(r[3] == "GROWS" for r in rows), sum(r[3] == "COMPILE" for r in rows),
        sum(r[7] > 0 for r in rows), sum(r[6] > 0 for r in rows)))


if __name__ == "__main__":
    main()
