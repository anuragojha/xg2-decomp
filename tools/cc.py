#!/usr/bin/env python3
"""Local byte-exact matcher (GCC 2.8.1 SN: cc1n64.exe + asn64.exe, psyq-obj-parser via WSL).

usage: cc.py FILE.c [FILE.c ...] [--ctx build/ctx.h] [--diff] [--flags "-O2 -ffast-math"]
Each FILE.c must be named <ADDR>.c (or contain func_<ADDR>) and define func_<ADDR>.
Compiles, resolves relocations against symbols named D_XXXXXXXX / func_XXXXXXXX
(address taken from the name), and compares with extracted/code_main.bin.
Relocations to local sections (.rdata literals, jump tables) are masked.
"""
import argparse, os, re, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TC = os.path.join(ROOT, "toolchain", "gcc2.8.1sn", "compilers", "n64", "gcc2.8.1sn")
WSL_DISTRO = "PSBBN"
CODE = os.path.join(ROOT, "extracted", "code_main.bin")
VRAM = 0x8004BA20
sys.path.insert(0, os.path.dirname(__file__))
import mipsdis  # noqa

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6


def wslpath(p):
    p = os.path.abspath(p)
    return "/mnt/" + p[0].lower() + p[2:].replace("\\", "/")


def expand_includes(text, depth=0):
    """Inline #include "name" from include/ (cc1 gets one flat file)."""
    if depth > 8:
        return text
    return re.sub(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"[^\n]*',
                  lambda m: expand_includes(open(os.path.join(ROOT, "include", m.group(1))).read(), depth + 1),
                  text, flags=re.M)


def preprocess(text):
    text = expand_includes(text)
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    # backslash line continuations (joined; blank lines keep the line numbers)
    lines, joined, pend, extra = text.split("\n"), [], "", 0
    for ln in lines:
        s = ln.rstrip()
        if s.endswith("\\"):
            pend += s[:-1] + " "; extra += 1; continue
        joined.append(pend + ln); pend = ""
        joined.extend([""] * extra); extra = 0
    if pend:
        joined.append(pend)
    text = "\n".join(joined)
    # minimal #define support (object-like and function-like), plus #ifdef/#ifndef/#if [!]defined(X)/#if 0|1/
    # #else/#elif/#endif so shared headers can hold PC-only code (TARGET_PC is never defined in the N64 build)
    defs = {}   # name -> (params or None, body)
    out = []
    stack = []  # [active_before, this_branch_taken, any_branch_taken]

    def active():
        return all(fr[1] for fr in stack)

    def cond(expr):
        expr = expr.strip()
        m2 = re.fullmatch(r"(!?)\s*defined\s*\(?\s*(\w+)\s*\)?", expr)
        if m2:
            return (m2.group(2) in defs) != bool(m2.group(1))
        if re.fullmatch(r"\d+", expr):
            return int(expr) != 0
        return False

    for line in text.split("\n"):
        d = re.match(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)", line)
        if d:
            kw, arg = d.group(1), d.group(2)
            if kw in ("ifdef", "ifndef", "if"):
                c = (arg.split()[0] in defs) if kw == "ifdef" else \
                    (arg.split()[0] not in defs) if kw == "ifndef" else cond(arg)
                stack.append([True, c, c])
            elif kw == "elif" and stack:
                fr = stack[-1]
                fr[1] = (not fr[2]) and cond(arg)
                fr[2] = fr[2] or fr[1]
            elif kw == "else" and stack:
                fr = stack[-1]
                fr[1] = not fr[2]
                fr[2] = True
            elif kw == "endif" and stack:
                stack.pop()
            out.append(""); continue
        if not active():
            out.append(""); continue
        m = re.match(r"\s*#\s*define\s+(\w+)(\(([^)]*)\))?\s*(.*)", line)
        if m:
            params = [p.strip() for p in m.group(3).split(",")] if m.group(2) else None
            defs[m.group(1)] = (params, m.group(4)); out.append(""); continue
        if re.match(r"\s*#", line):
            out.append(""); continue
        out.append(expand(line, defs))
    return "\n".join(out)


def expand(line, defs, depth=0):
    if depth > 20 or not defs:
        return line
    res = []; i = 0; changed = False
    while i < len(line):
        m = re.compile(r"[A-Za-z_]\w*").match(line, i)
        if not m:
            res.append(line[i]); i += 1; continue
        name = m.group(0); j = m.end()
        if name in defs:
            params, body = defs[name]
            if params is None:
                res.append(body); i = j; changed = True; continue
            k = j
            while k < len(line) and line[k].isspace(): k += 1
            if k < len(line) and line[k] == "(":
                lvl = 0; args = []; cur = ""; k2 = k
                while k2 < len(line):
                    c = line[k2]
                    if c == "(":
                        lvl += 1
                        if lvl == 1: k2 += 1; continue
                    elif c == ")":
                        lvl -= 1
                        if lvl == 0: break
                    elif c == "," and lvl == 1:
                        args.append(cur); cur = ""; k2 += 1; continue
                    cur += c; k2 += 1
                args.append(cur)
                # substitute all parameters at once (sequential substitution breaks FM(y, t))
                amap = {p: a.strip() for p, a in zip(params, args)}
                b = re.sub(r"\b(%s)\b" % "|".join(re.escape(p) for p in amap), lambda _m: amap[_m.group(1)], body) if amap else body
                res.append(b); i = k2 + 1; changed = True; continue
        res.append(name); i = j
    s = "".join(res)
    return expand(s, defs, depth + 1) if changed else s


def parse_elf(data):
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", data, 0x2E)
    secs = []
    for i in range(shnum):
        secs.append(struct.unpack_from(">IIIIIIIIII", data, shoff + i * shentsize))
    strtab_off = secs[shstrndx][4]
    name = lambda off, base: data[base + off:data.index(b"\0", base + off)].decode()
    S = [dict(name=name(s[0], strtab_off), type=s[1], off=s[4], size=s[5], link=s[6], info=s[7], entsize=s[9]) for s in secs]
    syms = []
    for i, s in enumerate(S):
        if s["type"] == 2:  # SYMTAB
            stro = S[s["link"]]["off"]
            for j in range(s["size"] // 16):
                st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(">IIIBBH", data, s["off"] + 16 * j)
                syms.append(dict(name=name(st_name, stro), value=st_value, size=st_size, shndx=st_shndx, info=st_info))
    relocs = {}
    for s in S:
        if s["type"] in (9, 4):  # REL / RELA
            tgt = S[s["info"]]["name"]
            ent = 8 if s["type"] == 9 else 12
            L = relocs.setdefault(tgt, [])
            for j in range(s["size"] // ent):
                off, info = struct.unpack_from(">II", data, s["off"] + ent * j)
                add = struct.unpack_from(">i", data, s["off"] + ent * j + 8)[0] if ent == 12 else None
                L.append((off, info >> 8, info & 0xFF, add))
    return S, syms, relocs


# libgcc helpers that GCC calls implicitly for 64-bit / and %; the game links its own copies
# (src/funcs/80061B38.c = u64 quotient, src/funcs/80061BE8.c = u64 remainder).
LIBGCC = {"__udivdi3": 0x80061B38, "__umoddi3": 0x80061BE8}


def symaddr(n):
    # optional "_suffix" = a distinct symbol at the same address (e.g. a segment end == next segment start),
    # which the compiler must not CSE with the plain D_XXXXXXXX name
    if n in LIBGCC:
        return LIBGCC[n]
    m = re.fullmatch(r"(?:D|func|jtbl)_([0-9A-Fa-f]{8})(?:_\w+)?", n)
    return int(m.group(1), 16) if m else None


def build(srcs, ctx, flags):
    os.makedirs(os.path.join(ROOT, "build", "cc"), exist_ok=True)
    objs = []
    for src in srcs:
        # CC_TAG keeps intermediates apart when the same file name is built in parallel
        base = os.path.join(ROOT, "build", "cc", os.path.splitext(os.path.basename(src))[0] + os.environ.get("CC_TAG", ""))
        body = open(src).read()
        txt = (open(ctx).read() + "\n" if ctx else "") + body
        open(base + ".i", "w").write(preprocess(txt))
        # per-file extra compiler flags: /* CC_FLAGS: -fforce-addr */ (the original game built
        # some source files with different options; e.g. the display-list builders need -fforce-addr)
        m = re.search(r"/\*\s*CC_FLAGS:\s*(.*?)\s*\*/", body)
        fl = flags + (" " + m.group(1) if m else "") + (" " + os.environ["CC_EXTRA_FLAGS"] if os.environ.get("CC_EXTRA_FLAGS") else "")
        for f in (base + ".s", base + ".obj", base + ".o"):
            if os.path.exists(f): os.remove(f)
        r = subprocess.run([os.path.join(TC, "cc1n64.exe"), "-quiet"] + fl.split() + ["-o", base + ".s", base + ".i"],
                           capture_output=True, text=True)
        if r.returncode or not os.path.exists(base + ".s"):
            objs.append((src, None, "CC ERROR\n" + r.stderr + r.stdout)); continue
        r = subprocess.run([os.path.join(TC, "asn64.exe"), "-q", "-G0", base + ".s", "-o", base + ".obj"], capture_output=True, text=True)
        if not os.path.exists(base + ".obj"):
            objs.append((src, None, "AS ERROR\n" + r.stderr + r.stdout)); continue
        objs.append((src, base, None))
    cmds = "\n".join(f"'{wslpath(os.path.join(TC, 'psyq-obj-parser'))}' '{wslpath(b + '.obj')}' -o '{wslpath(b + '.o')}' -b -n >/dev/null"
                     for _, b, e in objs if b)
    if cmds:
        script = os.path.join(ROOT, "build", "cc", f"_convert_{os.getpid()}.sh")
        open(script, "w", newline="\n").write(cmds + "\n")
        subprocess.run(["wsl", "-d", WSL_DISTRO, "--", "sh", wslpath(script)], capture_output=True)
        try:
            os.remove(script)
        except OSError:
            pass
    return objs


def check(src, base, code, show_diff, func=None):
    data = open(base + ".o", "rb").read()
    _lh.clear()
    S, syms, relocs = parse_elf(data)
    text = [s for s in S if s["name"] == ".text"][0]
    tidx = S.index(text)
    tb = bytearray(data[text["off"]:text["off"] + text["size"]])
    if func is None:
        m = re.search(r"([0-9A-Fa-f]{8})", os.path.basename(src))
        func = int(m.group(1), 16)
    fname = f"func_{func:08X}"
    fsyms = sorted([s for s in syms if s["shndx"] == tidx and s["name"] and not s["name"].startswith((".", "gcc2", "__gnu"))], key=lambda s: s["value"])
    me = [s for s in fsyms if s["name"] == fname]
    if not me:
        return False, f"{fname} not defined"
    start = me[0]["value"]
    nxt = [s["value"] for s in fsyms if s["value"] > start]
    end = min(nxt) if nxt else len(tb)
    # trailing nop padding from alignment is not part of the function
    mask = [0xFFFFFFFF] * (len(tb) // 4)
    rel = relocs.get(".text", [])
    secname = {i: s["name"] for i, s in enumerate(S)}
    hi_pending = {}
    lit_checks = []
    for (off, si, typ, add) in sorted(rel):
        sym = syms[si]
        sname = sym["name"] or secname.get(sym["shndx"], "?")
        A = symaddr(sname) if sym["name"] else None
        if A is None and sym["name"] == fname:
            A = func
        elif A is None and sym["shndx"] == tidx and sym["name"]:
            A = func + sym["value"] - start
        w, = struct.unpack_from(">I", tb, off)
        i = off // 4
        if typ == R_MIPS_26:
            if A is None:
                mask[i] = 0xFC000000; continue
            if sym["shndx"] == tidx and not sym["name"]:  # section-relative
                A = func - start
            tgt = A + ((w & 0x3FFFFFF) << 2)
            w = (w & 0xFC000000) | ((tgt >> 2) & 0x3FFFFFF)
        elif typ == R_MIPS_HI16:
            hi_pending.setdefault(si, []).append(off)
            continue
        elif typ == R_MIPS_LO16:
            lo = w & 0xFFFF
            lo_s = lo - 0x10000 if lo & 0x8000 else lo
            his = hi_pending.pop(si, [])
            hiimm = None
            for h in his:
                hw, = struct.unpack_from(">I", tb, h)
                hiimm = hw & 0xFFFF
            if hiimm is None:
                # lo sharing an earlier hi: find the last processed hi for this sym
                hiimm = _lh.get(si, 0)
            addend = (hiimm << 16) + lo_s
            if A is None:
                mask[i] = 0xFFFF0000
                for h in his: mask[h // 4] = 0xFFFF0000
                if his and S[sym["shndx"]]["name"] in (".rdata", ".rodata") if sym["shndx"] < len(S) else False:
                    rs = S[sym["shndx"]]
                    op = w >> 26
                    if op in (0x31, 0x35):  # lwc1 / ldc1 literal (not jump tables)
                        nb = 4 if op == 0x31 else 8
                        lit_checks.append((his[-1], off, data[rs["off"] + addend: rs["off"] + addend + nb]))
                continue
            V = (A + addend) & 0xFFFFFFFF
            for h in his:
                hw, = struct.unpack_from(">I", tb, h)
                struct.pack_into(">I", tb, h, (hw & 0xFFFF0000) | (((V + 0x8000) >> 16) & 0xFFFF))
            w = (w & 0xFFFF0000) | (V & 0xFFFF)
            last_hi_store(si, hiimm)
        elif typ == R_MIPS_32:
            if A is None:
                mask[i] = 0; continue
            w = (A + w) & 0xFFFFFFFF
        struct.pack_into(">I", tb, off, w)
    for si, his in hi_pending.items():
        for h in his: mask[h // 4] = 0xFFFF0000
    mine = tb[start:end]
    # drop trailing alignment nops beyond target size
    tsize = target_size(func)
    # the splitter merged several functions into one target: compare the whole run
    if tsize and len(mine) < tsize and end < len(tb):
        mine = tb[start:start + tsize]
    if tsize and len(mine) > tsize and all(b == 0 for b in mine[tsize:]):
        mine = mine[:tsize]
    tgt = code[func - VRAM: func - VRAM + max(len(mine), tsize or 0)]
    # target followed only by nop padding (end of a compilation unit): compare the real part
    if len(tgt) > len(mine) and all(b == 0 for b in tgt[len(mine):]):
        tgt = tgt[:len(mine)]
    n = max(len(mine), len(tgt)) // 4
    bad = 0
    lines = []
    for k in range(n):
        a = struct.unpack_from(">I", mine, 4 * k)[0] if 4 * k < len(mine) else None
        b = struct.unpack_from(">I", tgt, 4 * k)[0] if 4 * k < len(tgt) else None
        mk = mask[(start // 4) + k] if (start // 4) + k < len(mask) else 0xFFFFFFFF
        ok = a is not None and b is not None and (a & mk) == (b & mk)
        bad += not ok
        if show_diff:
            da = mipsdis.dis(a, func + 4 * k)[0] if a is not None else ""
            db = mipsdis.dis(b, func + 4 * k)[0] if b is not None else ""
            lines.append(f"{func + 4 * k:08X} {db:<40.40} {' ' if ok else '|'} {da}")
    for h, l, want in lit_checks:
        k1, k2 = (h - start) // 4, (l - start) // 4
        if 0 <= k1 and 4 * k2 + 4 <= len(tgt):
            hw = struct.unpack_from(">I", tgt, 4 * k1)[0]; lw = struct.unpack_from(">I", tgt, 4 * k2)[0]
            ad = ((hw & 0xFFFF) << 16) + ((lw & 0xFFFF) - 0x10000 if lw & 0x8000 else lw & 0xFFFF)
            got = code[ad - VRAM: ad - VRAM + len(want)] if VRAM <= ad < VRAM + len(code) else b""
            if got != want:
                bad += 1
                lines.append(f"literal mismatch at {func + 4 * k2:08X}: target {got.hex()} mine {want.hex()}")
    # expose the compiled bytes for tools/build.py (mask = bits that need the linker, e.g. .rodata refs)
    LAST.clear()
    LAST.update(func=func, mine=bytes(mine), mask=[mask[(start // 4) + k] if (start // 4) + k < len(mask) else 0xFFFFFFFF
                                                  for k in range(len(mine) // 4)])
    msg = "MATCH" if bad == 0 and len(mine) == len(tgt) else f"{bad} insn differ (mine {len(mine)}B, target {len(tgt)}B)"
    return bad == 0 and len(mine) == len(tgt), msg + ("\n" + "\n".join(lines) if show_diff else "")


_lh = {}
LAST = {}
def last_hi_store(si, v): _lh[si] = v

_sizes = None
def target_size(func):
    global _sizes
    if _sizes is None:
        _sizes = {}
        for sub in ("funcs", "overlay_0", "overlay_1", "overlay_2"):
            p = os.path.join(ROOT, "asm", sub, "index.tsv")
            if os.path.exists(p):
                for l in open(p).readlines()[1:]:
                    a, s, _ = l.split()
                    _sizes[int(a, 16)] = int(s)
    return _sizes.get(func)


def code_image():
    code = b""  # contiguous image of main + overlays at their load addresses
    for f, base in (("code_main", 0x8004BA20), ("overlay_0", 0x80096540), ("overlay_1", 0x800B55C0), ("overlay_2", 0x800E6E40)):
        code += b"\0" * (base - VRAM - len(code))
        code += open(os.path.join(ROOT, "extracted", f + ".bin"), "rb").read()
    return code


def compile_one(src_c, out_o, ctx=None, flags="-O2 -ffast-math"):
    """Compile one C file to an ELF object at out_o (used by the permuter)."""
    import shutil
    (s, base, err), = build([src_c], ctx, flags)
    if err or not os.path.exists(base + ".o"):
        sys.stderr.write(err or "OBJ PARSE ERROR\n")
        return 1
    shutil.copyfile(base + ".o", out_o)
    remove_intermediates(base)  # every permuter candidate has a unique name: don't leave them behind
    return 0


def remove_intermediates(base):
    """Delete build/cc/<base>.{i,s,obj,o} (regenerable compiler intermediates)."""
    for ext in (".i", ".s", ".obj", ".o"):
        try:
            os.remove(base + ext)
        except OSError:
            pass


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src", nargs="+")
    ap.add_argument("--ctx", default=os.path.join(ROOT, "include", "common.h"))
    ap.add_argument("--flags", default="-O2 -ffast-math")
    ap.add_argument("--diff", action="store_true")
    a = ap.parse_args()
    import glob
    srcs = [f for p in a.src for f in sorted(glob.glob(p))]
    code = b""  # contiguous image of main + overlays at their load addresses
    for f, base in (("code_main", 0x8004BA20), ("overlay_0", 0x80096540), ("overlay_1", 0x800B55C0), ("overlay_2", 0x800E6E40)):
        code += b"\0" * (base - VRAM - len(code))
        code += open(os.path.join(ROOT, "extracted", f + ".bin"), "rb").read()
    for src, base, err in build(srcs, a.ctx if os.path.exists(a.ctx) else None, a.flags):
        tag = os.path.basename(src)
        if err:
            print(tag, err.strip()[:1500]); continue
        if not os.path.exists(base + ".o"):
            print(tag, "OBJ PARSE ERROR"); continue
        try:
            ok, msg = check(src, base, code, a.diff)
        except Exception as e:
            import traceback; traceback.print_exc(); ok, msg = False, f"ERR {e}"
        print(tag, msg)


if __name__ == "__main__":
    main()
