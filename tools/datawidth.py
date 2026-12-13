"""datawidth.py: the game's built-in data that the PC build holds in a different byte order than the code reads it.

The PC build fills the N64 globals from the player's ROM at start-up and converts each value to PC byte order:
by the type the C declares (port/gen_data.py -> port/gen/data_recipe.c), then by the loader's own passes
(port/src/romdata.cpp: menus, display lists, vertices, byte areas that look like 32-bit data). Where that goes
wrong, a value keeps (some of) its N64 byte order and the game reads a different number. 2026-12-09: the
rear-fire rockets' weave phases (D_800E7F14, s16[4]) had only the first halfword converted, so the second rocket
flew on top of the first.

The N64 code says how each value is really read: every load in asm/ from a fixed data address (lui/addiu/ori
chains, also with an index added) has a width (lb 1, lh 2, lw/lwc1 4, ld/ldc1 8). This runs replays with
XG2_FP_DUMP (the game's memory as the PC build holds it, in N64 layout) and, for every such load in a function
the PC runs as C, compares the number the PC holds there with the one in the ROM:
  WRONG    the PC holds the ROM's bytes in another order than this read needs: not converted, or converted at
           a narrower width than it is read (a halfword-swapped word ...)
  narrow   converted as the wider value the C declares there, read in part: the N64 compiler narrows loads
           whose high bits it does not need, the C reads the whole value (right)
  end?     an indexed read (a table): every element from the one the code names to the next global is
           checked; the table was right up to some element, then not. Most likely the table ends there (the
           index never gets that far): check by hand, then add it to REVIEWED_END. Not a failure
Not listed: values that match, pointers (the dump zeroes them), values the game has rewritten since (different
bytes), loads of float constants the C writes as literals (the PC has its own), jump tables.
Only a load whose region a dump holds is checked (overlays are in memory only in some scenes): the coverage
line says how many were.

usage: py tools/datawidth.py [--reuse] [--exe XG2.EXE] [--func ADDR ...]
  needs the built port; writes port/build64/datawidth.txt
  --reuse  use the dumps of the last run (port/build64/datawidth_*.bin)
  --exe    dump with another build (an older one, to see that the check finds a bug it had)
  --func   only these functions (last: the rest of the arguments)
"""
import bisect, collections, glob, os, re, shutil, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
REGIONS = [(0x8004BA20, 0x8004BA20 + 305952, "code_main.bin"), (0x80096540, 0x80096540 + 127104, "overlay_0.bin"),
           (0x800B55C0, 0x800B55C0 + 202876, "overlay_1.bin"), (0x800E6E40, 0x800E6E40 + 545668, "overlay_2.bin")]
WIDTH = {"lb": 1, "lbu": 1, "lh": 2, "lhu": 2, "lw": 4, "lwc1": 4, "lwl": 4, "ld": 8, "ldc1": 8}
STORES = {"sb", "sh", "sw", "swc1", "swl", "swr", "sd", "sdc1"}
CALLER_SAVED = {"$at", "$v0", "$v1", "$a0", "$a1", "$a2", "$a3"} | {"$t%d" % i for i in range(10)}
# (replay, read): the front end, a race, the attract demos; each dump holds the scene's overlays
DUMPS = [("menus", 1500), ("race", 2500), ("attract", 3700)]
FLOAT_LIT = re.compile(r"(?<![\w.])(\d+\.\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+)([fF]?)")
# 'end?' lines checked by hand (12-09): the table really ends before the first element that reads differently
REVIEWED_END = {
    ("D_800E3C74", "800B0F10"): "menu text ids: 13 + 6 read (800CB62C, 800CBB68: i < 13, i + 13 < 19); +0x50 is #20",
    ("D_800E3C74", "800CB62C"): "(the same table)",
    ("D_800E3C74", "800CBB68"): "(the same table)",
    ("D_8014D138", "800EB0E8"): "79 track-piece pointers, then a small number (+0x13C = 1)",
    ("D_8014D7FC", "80100A04"): "random pickup weapon: index func_80058940(4), 0-3; +0x14 is #5",
    ("D_8015BADC", "801126FC"): "rocket launcher rates: index clamped to 19; +0x54 is #21",
    ("D_8015BADC", "8011363C"): "(the same table, the same clamp)",
    ("D_8015C698", "80126C40"): "declared f32[10]: +0x28 is #10, the first after it",
    ("D_8015C698", "80129EF8"): "(the same table)",
}
# constants the N64 compiler makes itself: 2^31 and 2^32 (unsigned <-> float conversions)
COMPILER_CONST = {0x4F000000, 0x4F800000, 0x41E0000000000000, 0x41F0000000000000}


def rom():
    parts = []
    for s, e, f in REGIONS:
        parts.append((s, open(os.path.join(ROOT, "extracted", f), "rb").read()))
    return parts


def at(parts, a, n):
    for s, d in parts:
        if s <= a and a + n <= s + len(d):
            return d[a - s:a - s + n]
    return None


def load_dump(p):
    segs, d, i = [], open(p, "rb").read(), 0
    while i < len(d):
        s, e = struct.unpack_from("<II", d, i)
        segs.append((s, d[i + 8:i + 8 + e - s]))
        i += 8 + e - s
    return segs


def recipe_kinds():
    """sorted [(start, end, kind)] of the recipe's conversion runs (port/gen/data_recipe.c: by the C's
    declarations, before the loader's own passes)"""
    out = []
    for l in open(os.path.join(ROOT, "port", "gen", "data_recipe.c")):
        m = re.match(r"\s*\{xg2_seg_[0-9A-F]+ \+ \d+, 0x([0-9A-F]{8}), (\d+), (\d+)\},", l)
        if m:
            a, k, c = int(m.group(1), 16), int(m.group(2)), int(m.group(3))
            out.append((a, a + c * {9: 4, 0: 1, 1: 1}.get(k, k), k))
    return sorted(out)


def names():
    out = {}
    for l in open(os.path.join(ROOT, "port", "gen", "data64.asm")):
        m = re.match(r"PUBLIC (D_([0-9A-F]{8})\w*)", l)
        if m:
            out.setdefault(int(m.group(2), 16), m.group(1))
    return out


def fbits(v):
    out = set()
    for x in (v, -v):
        out.add(struct.unpack(">I", struct.pack(">f", x))[0])
        out.add(struct.unpack(">Q", struct.pack(">d", x))[0])
    return out


def c_sources():
    """function address -> (the D_ names its C mentions, the bit patterns of its float literals and their
    reciprocals): the C the PC runs (src/, or the pinned draft)"""
    out = collections.defaultdict(lambda: (set(), set()))
    for f in glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True) + \
            glob.glob(os.path.join(ROOT, "port", "drafts", "*.c")):
        b = os.path.basename(f)[:8].upper()
        if re.fullmatch(r"[0-9A-F]{8}", b):
            s = open(f, encoding="utf-8", errors="replace").read()
            out[b][0].update(re.findall(r"\bD_[0-9A-Fa-f]{8}\w*", s))
            for num, suf in FLOAT_LIT.findall(s):
                v = float(num)
                out[b][1].update(fbits(v))
                if v:
                    out[b][1].update(fbits(1.0 / v))  # x / c compiled as x * (1/c)
    return out


SWIDTH = {"sb": 1, "sh": 2, "sw": 4, "swc1": 4, "swl": 4, "sd": 8, "sdc1": 8}


def scan_func(path):
    """[(addr, width, op, indexed, copy, extent)] of loads from fixed addresses, also through a copy on the stack
    (a table copied to a local, then read element by element: D_800E7F14 in func_8010E458). extent: for a read
    through a pointer into such a copy, the copied block's [start, end) (the loop reads all of it)"""
    ins = []
    for l in open(path, encoding="utf-8", errors="replace"):
        l = l.split("#")[0].strip()
        ins.append(None if not l or l.startswith(".") or l.endswith(":") else l.replace(",", " ").split())
    regs, out, clear_after = {}, [], False
    held = {}   # register -> (address, width) of the value last loaded into it from a fixed address
    stack = {}  # stack offset -> (address, width) of the value stored there from a fixed address
    for idx, p in enumerate(ins):
        if p is None:
            continue
        op, args = p[0], p[1:]
        pending_clear, clear_after = clear_after, False
        if op in SWIDTH and len(args) == 2:
            m = re.match(r"(-?\w+)\((\$\w+)\)", args[1])
            b = ("s", 0) if m and m.group(2) == "$sp" else regs.get(m.group(2)) if m else None
            if b and b[0] == "s":
                so, sw = b[1] + int(m.group(1), 0), SWIDTH[op]
                for s0 in [s0 for s0, (ga, gw) in stack.items() if s0 < so + sw and so < s0 + gw]:
                    del stack[s0]
                if args[0] in held:
                    stack[so] = (held[args[0]][0], sw)
        elif op not in ("lwr", "swr") and not op.startswith("b") and op not in ("j", "jr", "jal", "jalr", "nop") \
                and args:
            held.pop(args[1] if op == "mtc1" else args[0], None)
        if op == "lui":
            regs[args[0]] = ("c", (int(args[1], 0) << 16) & 0xFFFFFFFF)
        elif op in ("addiu", "addi") and len(args) == 3:
            v = regs.get(args[1])
            if args[1] == "$sp" and args[0] != "$sp":
                regs[args[0]] = ("s", int(args[2], 0))
            elif v and v[0] == "s":
                regs[args[0]] = ("s", v[1] + int(args[2], 0), True)  # (stepped: a loop pointer)
            elif v and args[0] != "$sp":
                regs[args[0]] = (v[0], (v[1] + int(args[2], 0)) & 0xFFFFFFFF)
            else:
                regs.pop(args[0], None)
        elif op == "ori" and len(args) == 3:
            v = regs.get(args[1])
            if v and v[0] == "c":
                regs[args[0]] = ("c", v[1] | int(args[2], 0))
            else:
                regs.pop(args[0], None)
        elif op in ("addu", "add") and len(args) == 3:
            a, b = regs.get(args[1]), regs.get(args[2])
            if args[2] == "$zero" and a:
                regs[args[0]] = a
            elif args[1] == "$zero" and b:
                regs[args[0]] = b
            elif a and not b and args[2] != "$zero":
                regs[args[0]] = ("i", a[1])
            elif b and not a and args[1] != "$zero":
                regs[args[0]] = ("i", b[1])
            else:
                regs.pop(args[0], None)
        elif op in WIDTH and len(args) == 2:
            m = re.match(r"(-?\w+)\((\$\w+)\)", args[1])
            base = ("s", 0) if m and m.group(2) == "$sp" else regs.get(m.group(2)) if m else None
            if base and base[0] == "s":
                so = base[1] + int(m.group(1), 0)
                for s0, (ga, gw) in stack.items():
                    if s0 <= so < s0 + gw:
                        ext = None
                        if m.group(2) != "$sp":  # through a pointer: the whole contiguous copy
                            lo, hi = s0, s0 + gw
                            while any(s1 + w1 == lo and stack[s1][0] + w1 == ga - (s0 - lo) for s1, (g1, w1) in
                                      stack.items()):
                                lo = next(s1 for s1, (g1, w1) in stack.items() if s1 + w1 == lo)
                            while hi in stack and stack[hi][0] == ga + hi - s0:
                                hi += stack[hi][1]
                            ext = (ga - (s0 - lo), ga + hi - s0)
                        out.append((ga + so - s0, WIDTH[op], op, ext is not None, False, ext))
                        break
                if op != "lwl":
                    held.pop(args[0], None)
                if not args[0].startswith("$f"):
                    regs.pop(args[0], None)
            elif base:
                addr = (base[1] + int(m.group(1), 0)) & 0xFFFFFFFF
                dest, jt, copy = args[0], False, False
                for q in ins[idx + 1:idx + 8]:
                    if q is None:
                        break
                    if q[0] == "jr" and q[1] == dest:
                        jt = True
                        break
                    if q[0] == "lwr" and q[1] == dest:  # the other half of an unaligned word
                        continue
                    if dest in q[2:] or (q[0] in STORES and q[1] == dest):
                        copy = q[0] in STORES and q[1] == dest
                        break
                    if q[1:2] == [dest]:
                        break
                if not jt:
                    out.append((addr, WIDTH[op], op, base[0] == "i", copy, None))
                    held[dest] = (addr, WIDTH[op])
                if not args[0].startswith("$f"):
                    regs.pop(args[0], None)
            elif not args[0].startswith("$f"):
                regs.pop(args[0], None)
        elif op in ("jal", "jalr"):
            clear_after = True
        elif op in STORES or op.startswith("b") or op in ("j", "jr", "nop", "mtc1", "ctc1", "mult", "multu", "div",
                                                          "divu"):
            pass
        elif args and args[0].startswith("$") and not args[0].startswith("$f"):
            regs.pop(args[0], None)
        if pending_clear:
            for r in CALLER_SAVED:
                regs.pop(r, None)
    return out


def loaded(dump, parts):
    """the regions a dump holds as loaded from the ROM: most of the region's non-zero words are there, converted
    or not"""
    out = []
    for s, e, f in REGIONS:
        seg = next((d for ds, d in dump if ds == s), None)
        if seg is None:
            continue
        e = min(e, s + len(seg))  # (the extracted block can run past the region the PC lays out)
        rb = at(parts, s, 4 * ((e - s) // 4))
        db = seg[:len(rb)]
        nz = same = 0
        for o in range(0, len(rb), 4):
            w = rb[o:o + 4]
            if w == b"\0\0\0\0" or db[o:o + 4] == b"\0\0\0\0":  # (code areas are zero on PC)
                continue
            nz += 1
            x = db[o:o + 4]
            if x == w or x == w[::-1] or x[:2] == w[1::-1] or x[2:] == w[3:1:-1]:
                same += 1
        if nz and same * 2 > nz:
            out.append((s, e))
    return out


def main():
    parts = rom()
    nm = names()
    starts = sorted(nm)
    csrc = c_sources()
    rk = recipe_kinds()
    rk_starts = [r[0] for r in rk]
    only ={a.upper() for a in sys.argv[sys.argv.index("--func") + 1:]} if "--func" in sys.argv else None
    build = os.path.join(ROOT, "port", "build64")
    exe = sys.argv[sys.argv.index("--exe") + 1] if "--exe" in sys.argv else None
    dumps = []
    for rep, read in DUMPS:
        dst = os.path.join(build, "datawidth_%s_%d%s.bin" % (rep, read, "_exe" if exe else ""))
        if "--reuse" not in sys.argv or not os.path.exists(dst):
            import replay_test as R
            if exe:
                R.EXE = os.path.abspath(exe)
            (n, spec), = R.replays([rep])
            st, secs, tail = R.run_game(dict(R.env_for(spec), XG2_FP_DUMP=str(read)),
                                        os.path.join(R.OUT, "datawidth.fp"), R.pak_for(n))
            src = os.path.join(R.RUN, "fp_dump_%d.bin" % read)
            if not os.path.exists(src):
                print("datawidth: %s gave no dump at read %d (%s)" % (rep, read, st))
                return 2
            shutil.copy2(src, dst)
        d = load_dump(dst)
        dumps.append((rep, d, loaded(d, parts)))
        print("datawidth: %s read %d holds %s" % (rep, read, " ".join("%08X" % s for s, e in dumps[-1][2])),
              flush=True)

    def check(a, w):
        """(status, dump name, PC value) of the first dump holding a, or None: right / rewritten / not held"""
        rb = at(parts, a, w)
        for rep, d, regs in dumps:
            if not any(s <= a < e for s, e in regs):
                continue
            lo = a & ~7
            rw, dw = at(parts, lo, 8), at(d, lo, 8)
            if rw is None or dw is None:
                return None  # (at a region's end)
            db = dw[a - lo:a - lo + w]
            if db[::-1] == rb or (w == 1 and db == rb):
                return "ok", rep, None
            if sorted(rw) != sorted(dw) or (dw == b"\0" * 8 and rw != dw):
                return "ok", rep, None  # rewritten by the game since (or a pointer, which the dump zeroes)
            if rb == rb[::-1]:
                return "ok", rep, None  # (reads the same either way)
            # converted as a wider value that holds this read, which the C declares that wide: the compiler narrowed
            # the load, the C reads the whole value ('narrow', right). Otherwise WRONG
            for W in (2, 4, 8):
                if W > w and at(d, a & ~(W - 1), W) == at(parts, a & ~(W - 1), W)[::-1]:
                    j = bisect.bisect_right(rk_starts, a) - 1
                    if j >= 0 and rk[j][0] <= a < rk[j][1] and rk[j][2] == W:
                        return "narrow", rep, int.from_bytes(db, "little")
            return "WRONG", rep, int.from_bytes(db, "little")
        return None

    found = collections.defaultdict(dict)  # status -> (addr, w, func) -> row
    n_loads = n_checked = 0
    for f in sorted(glob.glob(os.path.join(ROOT, "asm", "*", "func_*.s"))):
        fn = os.path.basename(f)[5:13]
        if (only and fn not in only) or fn not in csrc:
            continue  # (no C: the PC runs its own code there, libultra -> port/src)
        for a0, w, op, indexed, copy, ext in scan_func(f):
            if copy or (a0 % w and op != "lwl") or not any(s <= a0 < e for s, e, _ in REGIONS):
                continue
            # the global the access belongs to (the nearest name below): the PC reads it there only if this
            # function's C names it (otherwise the C has a literal, e.g. the compiler's float constants)
            i = bisect.bisect_right(starts, a0) - 1
            if i < 0 or not any(n.startswith(nm[starts[i]][:10]) for n in csrc[fn][0]):
                continue
            rb = at(parts, a0, w)
            if rb is None:
                continue
            v = int.from_bytes(rb, "big")
            if op in ("lwc1", "ldc1", "lw") and not indexed and a0 != starts[i] and \
                    (v in csrc[fn][1] or v in COMPILER_CONST):
                continue
            n_loads += 1
            # a read through a pointer into a stack copy: every element of the copy; an indexed read of a global:
            # every element from there to the next global (at most 4096)
            if ext:
                elems = range(ext[0], ext[1] - w + 1, w)
            elif indexed:
                end = starts[i + 1] if i + 1 < len(starts) else a0 + w
                elems = range(a0, min(end, a0 + 4096 * w) - w + 1, w)
            else:
                elems = [a0]
            informative = False  # (an element seen right that reads differently in the two byte orders)
            for a in elems:
                r = check(a, w)
                if r is None:
                    continue
                n_checked += 1
                status, rep, pv = r
                rbytes = at(parts, a, w)
                if status == "ok":
                    informative = informative or rbytes != rbytes[::-1]
                    continue
                if indexed and not ext and informative:
                    # right up to here, then not: most likely the end of the table (the C's index never gets
                    # this far), but the C does not say how long it is: one line to check by hand
                    status = "end?"
                g = "%s+0x%X" % (nm[starts[i]], a - starts[i])
                found[status][(a0, w, fn) if status == "end?" else (a, w, fn)] = (
                    g, a, w, op, fn, indexed, rep, int.from_bytes(rbytes, "big"), pv)
                if indexed and not ext:
                    break  # (one line per table)
    reviewed = [k for k, r in found["end?"].items() if (r[0].split("+")[0], r[4]) in REVIEWED_END]
    for k in reviewed:
        del found["end?"][k]
    out = []
    for status in ("WRONG", "narrow", "end?"):
        rows = sorted(found[status].values(), key=lambda r: r[1])
        out.append("%s: %d loads" % (status, len(rows)))
        for g, a, w, op, fn, indexed, rep, v, pv in rows:
            out.append("  %-22s %08X %-4s w%d %s func_%s  (%s)  N64 %0*X  PC %0*X" % (
                g, a, op, w, "[i]" if indexed else "   ", fn, rep, w * 2, v, w * 2, pv))
    text = "\n".join(out)
    open(os.path.join(build, "datawidth.txt"), "w").write(text + "\n")
    print(text if len(text) < 20000 else text[:20000] + "\n...")
    print("datawidth: %d loads of data in C functions, %d values checked against a dump; %d WRONG, %d narrow, "
          "%d end? (%d checked by hand) (port/build64/datawidth.txt)" % (
              n_loads, n_checked, len(found["WRONG"]), len(found["narrow"]), len(found["end?"]), len(reviewed)))
    return 1 if found["WRONG"] else 0


if __name__ == "__main__":
    sys.exit(main())
