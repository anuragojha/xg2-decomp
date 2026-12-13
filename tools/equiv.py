"""equiv.py: does a draft behave like the original N64 function? (differential test)

  py tools/equiv.py FILE.c [FILE.c ...] [--trials N] [-j JOBS] [-v]
  py tools/equiv.py --pins [ADDR ...]       the PC port's pinned drafts (port/drafts/*.c)
  py tools/equiv.py --pins --save           ... and record the results in port/drafts/EQUIV.txt

Compiles the draft with the game's compiler (tools/cc.py), then runs the compiled draft and the original
function from the ROM side by side in a small MIPS (R4300) interpreter, on the same random inputs: argument
registers, memory (read lazily: the game's code/data image where there is one, random values elsewhere) and the
results of every function they call. Calls are not followed: each is recorded with its arguments and returns
values that depend only on its position, so both sides get the same. After every call and at the return the two
are compared: which function was called, with which arguments, the memory written so far (outside the stack),
the return value, and the saved registers.

A score says how close the bytes are; this says whether the behaviour is the same. Different register use,
instruction order, stack layout and code shape are fine here; a swapped operand, a wrong pointer, a missing or
extra store, or a narrowed value are not (12-07: two port crashes from drafts that scored closer but behaved
differently).

Results:
  SAME      every trial behaved identically
  SAME~     identical except float results differing in the last bits (operation order); review those spots
  DIFF      behaviour differs: the first difference is shown (trial, call or return, what differs)
  UNSURE    every trial ran out of steps (long loops) before returning; what ran was identical
  ERROR     the draft does not compile, or uses something the interpreter does not support
Coverage = share of the original's instructions the trials ran. Low coverage = weak evidence (branches never
taken with random inputs): read the untested parts by hand.
"""
import math, os, re, struct, sys, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import cc  # noqa: E402

M32, M64 = 0xFFFFFFFF, (1 << 64) - 1
VRAM = cc.VRAM
SP0 = 0x01F00000              # the stack pointer at entry (outside every real address)
STACK_LO = SP0 - 0x400000     # room for deep recursion
CALLER_HI = SP0 + 0x200       # the caller's frame: argument home slots and stack arguments
STACKISH_HI = SP0 + 0x100000  # values up to here are stack addresses (a stack array indexed out of bounds)
RA_MAGIC = 0x00ABCDE0         # return address given to the function under test
EXT = 1                       # "next pc" marker: an external call is due after the delay slot
UNINIT = 0x5A5A5A5A           # never-written stack
# where the draft's own sections go: addresses that are unlikely as ordinary values (as floats they are denormals)
MINE_RODATA, MINE_DATA, MINE_BSS, MINE_UNDEF = 0x00C35A80, 0x00CB5A80, 0x00D35A80, 0x00DB5A80
STEP_LIMIT = 400000
_F = struct.Struct(">f"); _I = struct.Struct(">I"); _D = struct.Struct(">d"); _Q = struct.Struct(">Q")


class Unsupported(Exception):
    pass


def sx32(v):
    v &= M32
    return v | 0xFFFFFFFF00000000 if v & 0x80000000 else v


def s32(v):
    v &= M32
    return v - 0x100000000 if v & 0x80000000 else v


def s64(v):
    v &= M64
    return v - (1 << 64) if v >> 63 else v


def mix(*ks):
    h = 0x243F6A8885A308D3
    for k in ks:
        h = ((h ^ (k & M64)) * 0x9E3779B97F4A7C15) & M64
        h ^= h >> 29
    h = (h * 0xBF58476D1CE4E5B9) & M64
    return h ^ (h >> 31)


def u2f(u):
    return _F.unpack(_I.pack(u & M32))[0]


def f2u(x):
    try:
        return _I.unpack(_F.pack(x))[0]
    except OverflowError:
        return 0xFF800000 if x < 0 else 0x7F800000


def u2d(u):
    return _D.unpack(_Q.pack(u & M64))[0]


def d2u(x):
    return _Q.unpack(_D.pack(x))[0]


def gen_value(h, bias):
    """A plausible random word: small ints (counts, flags, indices), -1.., floats, pointers, anything."""
    c, r = h % 100, h >> 8
    if bias < 0:   # "zero" trials: mostly zeros (null pointers, cleared flags)
        return 0 if c < 70 else r % 4
    if c < bias:
        return r % 8
    if c < bias + 8:
        return (-1 - r % 4) & M32
    if c < bias + 30:
        return f2u(((r % 20001) - 10000) / 16.0)
    if c < bias + 50:
        return 0x80200000 + (r % 0x80000) * 4
    return r & M32


def fclose(a, b):
    """Two words that are both ordinary floats differing only in the last bits."""
    x, y = u2f(a), u2f(b)
    if not (math.isfinite(x) and math.isfinite(y)) or x == 0 or y == 0:
        return False
    if abs(x) < 1e-30 or abs(x) > 1e30:
        return False
    return abs(x - y) <= 1e-4 * max(abs(x), abs(y))


# ------------------------------------------------------------------ prototypes (from the preprocessed draft)
def classify(t):
    t = t.strip()
    if t == "...":
        return "..."
    if "*" in t or "(" in t or "[" in t:
        return "i"
    if re.search(r"\b(f64|double)\b", t):
        return "d"
    if re.search(r"\b(f32|float)\b", t):
        return "f"
    if re.search(r"\b(s64|u64|long\s+long)\b", t):
        return "l"
    if re.fullmatch(r"(const\s+)?void", t):
        return "v"
    return "i"


def parse_protos(text):
    """name address -> list of argument kinds (i f d l, '...' last for varargs), or None if unspecified;
    plus the return kind of every declared function."""
    protos, rets = {}, {}
    for m in re.finditer(r"(?:^|[;{}])[ \t]*([A-Za-z_][\w \t\*]*?)\b(func_[0-9A-Fa-f]{8}|__udivdi3|__umoddi3)\s*\(",
                         text, re.M):
        i, depth = m.end(), 1
        while i < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        params = text[m.end():i - 1]
        j = i
        while j < len(text) and text[j] in " \t\n":
            j += 1
        if j >= len(text) or text[j] not in ";{":
            continue   # a call, not a declaration
        ret = re.sub(r"\b(extern|static|inline|__inline|register|const)\b", "", m.group(1)).strip()
        if not ret or re.search(r"\b(return|if|while|for|else)\b", ret):
            continue
        addr = cc.symaddr(m.group(2))
        rets[addr] = classify(ret)
        parts, depth, cur = [], 0, ""
        for ch in params:
            if ch == "," and depth == 0:
                parts.append(cur); cur = ""; continue
            depth += {"(": 1, ")": -1}.get(ch, 0)
            cur += ch
        if cur.strip():
            parts.append(cur)
        if not parts:
            protos[addr] = None   # f(): unspecified
            continue
        kinds = [classify(re.sub(r"\b\w+\s*$", "", p) if re.search(r"[\w\*\]]\s+\w+\s*$", p.strip()) and
                          classify(p) != "v" else p) for p in parts]
        if kinds == ["v"]:
            kinds = []
        protos[addr] = kinds
    return protos, rets


def slots(kinds):
    """o32 argument locations: ('A', reg, kind) | ('F', freg, kind) | ('S', sp offset, kind)."""
    out, w, nf = [], 0, 0
    allf = True
    for k in kinds:
        if k == "...":
            break
        if k in "dl" and w % 2:
            w += 1
        if allf and k in "fd" and nf < 2 and kinds[0] in "fd":
            out.append(("F", 12 + 2 * nf, k)); nf += 1
        elif w < 4:
            out.append(("A", 4 + w, k))
        else:
            out.append(("S", 16 + 4 * w, k))
        allf = allf and k in "fd"
        w += 2 if k in "dl" else 1
    return out


# ------------------------------------------------------------------ what a function takes and returns (from the ROM)
def uses_defs(w, pc):
    """(uses, defs, kind, target) of one instruction. Registers: 0-31 GPR, 32-63 FPR; kind: None, 'br', 'brl'
    (likely), 'j', 'jal', 'jr', 'jalr'."""
    op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
    simm = (w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF
    br = (pc + 4 + (simm << 2)) & M32
    if w == 0:
        return (), (), None, None
    if op == 0:
        if fn in (0, 2, 3, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F):
            return (rt,), (rd,), None, None
        if fn == 8:
            return (rs,), (), "jr", None
        if fn == 9:
            return (rs,), (rd,), "jalr", None
        if fn in (0x10, 0x12):
            return (), (rd,), None, None
        if fn in (0x11, 0x13):
            return (rs,), (), None, None
        if 0x18 <= fn <= 0x1F or 0x30 <= fn <= 0x36:
            return (rs, rt), (), None, None
        if fn in (0x0C, 0x0D, 0x0F):
            return (), (), None, None
        return (rs, rt), (rd,), None, None
    if op == 1:
        return (rs,), ((31,) if rt in (16, 17) else ()), ("brl" if rt in (2, 3) else "br"), br
    if op == 2:
        return (), (), "j", ((pc + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
    if op == 3:
        return (), (31,), "jal", ((pc + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
    if op in (4, 5, 0x14, 0x15):
        return (rs, rt), (), ("brl" if op >= 0x14 else "br"), br
    if op in (6, 7, 0x16, 0x17):
        return (rs,), (), ("brl" if op >= 0x16 else "br"), br
    if op == 0x0F:
        return (), (rt,), None, None
    if 0x08 <= op <= 0x0E or op in (0x18, 0x19):
        return (rs,), (rt,), None, None
    if op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37):
        return (rs,), (rt,), None, None
    if op in (0x22, 0x26):
        return (rs, rt), (rt,), None, None
    if op in (0x28, 0x29, 0x2A, 0x2B, 0x2E, 0x3F):
        return (rs, rt), (), None, None
    if op == 0x31:
        return (rs,), (32 + rt,), None, None
    if op == 0x35:
        return (rs,), (32 + rt, 33 + rt), None, None
    if op == 0x39:
        return (rs, 32 + rt), (), None, None
    if op == 0x3D:
        return (rs, 32 + rt, 33 + rt), (), None, None
    if op == 0x11:
        if rs in (0, 1):
            return (32 + rd,), (rt,), None, None
        if rs in (4, 5):
            return (rt,), (32 + rd,), None, None
        if rs == 2:
            return (), (rt,), None, None
        if rs == 6:
            return (rt,), (), None, None
        if rs == 8:
            return (), (), ("brl" if rt & 2 else "br"), br
        fs, ft, fd = rd, rt, (w >> 6) & 31
        pair = rs in (17, 21)
        src = [32 + fs] + ([33 + fs] if pair else [])
        if fn <= 3 or fn >= 0x30:
            src += [32 + ft] + ([33 + ft] if pair else [])
        if fn >= 0x30:
            return tuple(src), (), None, None
        dpair = fn in (0x21, 0x25) or (pair and fn not in (0x20, 0x24, 0x0C, 0x0D, 0x0E, 0x0F))
        return tuple(src), tuple([32 + fd] + ([33 + fd] if dpair else [])), None, None
    if op == 0x2F:
        return (rs,), (), None, None
    return (), (), None, None


CALLER_SAVED = (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25) + tuple(32 + k for k in range(20))
_CS = frozenset(CALLER_SAVED)
ARG_REGS = {4, 5, 6, 7, 44, 45, 46, 47}
_arity, _sites = {}, None


_guess, _deps = {}, []   # arity: functions being worked out (their current guess), and who consulted a guess


def arity(t, depth=0):
    """The argument registers (and stack argument slots, as 100 + byte offset from the caller's sp) that function t
    reads before writing: liveness over its code in the ROM image. None if its code is not known.

    Functions that call each other (80097F10 -> 80137228 -> 80097F10) are worked out to a fixed point: a function
    still being worked out answers with its guess so far (starting from no arguments), and is worked out again
    until the guess holds. (Answering "all of them" instead made callers compare stale registers that nothing
    reads: a false DIFF.) A result that leaned on another function's unfinished guess is not cached."""
    if t in _arity:
        return _arity[t]
    if t in _guess:
        if _deps:
            _deps[-1].add(t)
        return _guess[t]
    size = cc.target_size(t)
    img = image()
    if not size or not (VRAM <= t < VRAM + len(img)) or depth > 6:
        return None
    _guess[t] = frozenset()
    while True:
        _deps.append(set())
        res = _arity_body(t, size, img, depth)
        deps = _deps.pop()
        if t in deps and res != _guess[t]:
            _guess[t] = res
            continue
        break
    del _guess[t]
    deps.discard(t)
    if deps and _deps:
        _deps[-1].update(deps)   # still depends on an unfinished guess further out
    else:
        _arity[t] = res
    return res


def _arity_body(t, size, img, depth):
    n = size // 4
    words = [_I.unpack_from(img, t - VRAM + 4 * i)[0] for i in range(n)]
    info = [uses_defs(w, t + 4 * i) for i, w in enumerate(words)]
    frame = 0
    uses, defs, succ = [], [], []
    callu = [None] * (n + 1)   # on a call's delay slot: what the call reads (it happens after the delay slot)
    starts = {0}
    for i, (u, d, kind, tgt) in enumerate(info):
        w = words[i]
        u, d = set(u), set(d)
        if w >> 26 == 9 and (w >> 21) & 31 == 29 and (w >> 16) & 31 == 29 and not frame:   # addiu sp,sp,-N
            frame = -((w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF)
        if w >> 26 in (0x23, 0x31) and (w >> 21) & 31 == 29:    # lw/lwc1 from sp: a stack argument?
            off = ((w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF) - frame
            if off >= 16:
                u.add(100 + off)
        if kind in ("jal", "jalr") or (kind == "j" and not (t <= tgt < t + size)):
            callee = arity(tgt, depth + 1) if tgt is not None else None
            # the callee's stack arguments are ours to set, not to read
            callu[i + 1] = {x for x in (callee or ()) if x < 100}
        uses.append(u)
        defs.append(d)
        s = []
        if kind in ("br", "j", "jal", "jalr", "jr"):
            s = [i + 1]
        elif kind == "brl":
            s = [i + 1, i + 2]
        elif i > 0 and info[i - 1][2] in ("br", "brl", "j", "jr"):
            k, tg = info[i - 1][2], info[i - 1][3]
            tj = [(tg - t) // 4] if tg is not None and t <= tg < t + size else []
            if k == "br":
                s = tj + [i + 1]
            elif k == "brl":
                s = tj
            elif k == "j":
                s = tj
            else:   # jr: return, or a jump table (its entries: words in the image that point into t)
                s = None if (words[i - 1] >> 21) & 31 == 31 else ([(x - t) // 4 for x in code_ptrs(t, size)] or None)
            starts.update(x for x in tj)
            starts.add(i + 1)
        else:
            s = [i + 1]
        succ.append(s)
    live = [set() for _ in range(n + 1)]
    changed = True
    while changed:
        changed = False
        for i in range(n - 1, -1, -1):
            s = succ[i]
            if s is None:
                jr_ra = (words[i - 1] >> 21) & 31 == 31
                out = set() if jr_ra else set().union(*(live[k] for k in starts if k < n))
            else:
                out = set().union(*(live[k] for k in s if k < n)) if s else set()
            if callu[i] is not None:
                out = callu[i] | (out - _CS)
            new = uses[i] | (out - defs[i])
            if new != live[i]:
                live[i] = new
                changed = True
    res = {x for x in live[0] if x in ARG_REGS or x >= 100}
    # o32: floating-point registers carry arguments only when the first argument is floating-point (then a0 is not
    # one), and $f14 only after $f12; anything else read there is a stale value, not an argument
    if 4 in res or 44 not in res:
        res -= {44, 45, 46, 47}
    return frozenset(res)


_code_ptrs = None


def code_ptrs(t, size):
    """Words in the image that point inside function t (jump table entries)."""
    global _code_ptrs
    if _code_ptrs is None:
        img = image()
        n = len(img) // 4
        ws = struct.unpack(">%dI" % n, img[:4 * n])
        hi = VRAM + len(img)
        _code_ptrs = sorted({w for w in ws if VRAM <= w < hi and not w & 3})
    import bisect
    lo = bisect.bisect_right(_code_ptrs, t)
    out = []
    for w in _code_ptrs[lo:]:
        if w >= t + size:
            break
        out.append(w)
    return out


def ret_used(t):
    """(v0 used, v1 used, f0 used, f1 used) by any caller of t in the ROM image (read after the call before being
    written), i.e. whether t returns a value."""
    global _sites
    img = image()
    if _sites is None:
        _sites = {}
        for i in range(0, len(img) - 3, 4):
            w, = _I.unpack_from(img, i)
            if w >> 26 == 3:
                pc = VRAM + i
                _sites.setdefault(((pc + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2), []).append(pc)
    used = [False] * 4
    regs = (2, 3, 32, 33)
    for s in _sites.get(t, []):
        dead = set()
        for k in range(2, 14):
            a = s + 4 * k - VRAM
            if a + 4 > len(img):
                break
            w, = _I.unpack_from(img, a)
            u, d, kind, _ = uses_defs(w, s + 4 * k)
            for j, r in enumerate(regs):
                if r in u and r not in dead:
                    used[j] = True
            dead |= set(d)
            if kind:
                break
    return tuple(used)


# ------------------------------------------------------------------ the draft, compiled and placed
def load_draft(src, func, flags="-O2 -ffast-math"):
    ctx = os.path.join(ROOT, "include", "common.h")
    os.environ["CC_TAG"] = "_eq"
    (s, base, err), = cc.build([src], ctx, flags)
    if err or not base or not os.path.exists(base + ".o"):
        raise Unsupported((err or "object parse error").strip()[:600])
    data = open(base + ".o", "rb").read()
    itext = open(base + ".i").read()
    S, syms, relocs = cc.parse_elf(data)
    idx = {s["name"]: i for i, s in enumerate(S)}
    if ".text" not in idx:
        raise Unsupported("no .text")
    ti = idx[".text"]
    fname = "func_%08X" % func
    me = [y for y in syms if y["name"] == fname and y["shndx"] == ti]
    if not me:
        raise Unsupported(fname + " not defined")
    text_base = func - me[0]["value"]
    secbase = {ti: text_base}
    blobs = {ti: bytearray(data[S[ti]["off"]:S[ti]["off"] + S[ti]["size"]])}
    regions = []
    for nm, b in ((".rodata", MINE_RODATA), (".rdata", MINE_RODATA), (".data", MINE_DATA), (".bss", MINE_BSS)):
        if nm in idx:
            i = idx[nm]
            secbase[i] = b
            blobs[i] = bytearray(S[i]["size"]) if S[i]["type"] == 8 else bytearray(data[S[i]["off"]:S[i]["off"] + S[i]["size"]])
    undef = {}
    jtab = {}

    def addr_of(sym):
        if sym["name"]:
            a = cc.symaddr(sym["name"])
            if a is not None:
                return a
            if sym["shndx"] in secbase:
                return secbase[sym["shndx"]] + sym["value"]
            return undef.setdefault(sym["name"], MINE_UNDEF + 0x1000 * len(undef))
        if sym["shndx"] in secbase:
            return secbase[sym["shndx"]] + sym["value"]
        raise Unsupported("relocation against section %d" % sym["shndx"])

    for i in list(blobs):
        rel = relocs.get(S[i]["name"], [])
        blob, sb = blobs[i], secbase[i]
        hi_pending, last_hi, last_lo = {}, {}, {}
        for off, si, typ, add in sorted(rel):
            sym = syms[si]
            A = addr_of(sym)
            w, = _I.unpack_from(blob, off)
            if typ == cc.R_MIPS_26:   # j/jal: the target goes in a side table (it may lie in another 256 MB region)
                jtab[sb + off] = (A + ((w & 0x3FFFFFF) << 2)) & M32
                continue
            if typ == cc.R_MIPS_HI16:
                hi_pending.setdefault(si, []).append(off)
                continue
            if typ == cc.R_MIPS_LO16:
                lo = w & 0xFFFF
                los = lo - 0x10000 if lo & 0x8000 else lo
                his = hi_pending.pop(si, [])
                hiimm = None
                for h in his:
                    hiimm = _I.unpack_from(blob, h)[0] & 0xFFFF
                if hiimm is None:
                    hiimm = last_hi.get(si, 0)
                last_hi[si] = hiimm
                last_lo[si] = los
                V = (A + (hiimm << 16) + los) & M32
                for h in his:
                    hw, = _I.unpack_from(blob, h)
                    _I.pack_into(blob, h, (hw & 0xFFFF0000) | (((V + 0x8000) >> 16) & 0xFFFF))
                _I.pack_into(blob, off, (w & 0xFFFF0000) | (V & 0xFFFF))
                continue
            if typ == cc.R_MIPS_32:
                _I.pack_into(blob, off, (A + w) & M32)
                continue
            raise Unsupported("relocation type %d" % typ)
        # a %hi whose %lo comes earlier in the code (loops): pair it with that symbol's %lo
        for si, his in hi_pending.items():
            A = addr_of(syms[si])
            for h in his:
                hw, = _I.unpack_from(blob, h)
                V = (A + ((hw & 0xFFFF) << 16) + last_lo.get(si, 0)) & M32
                _I.pack_into(blob, h, (hw & 0xFFFF0000) | (((V + 0x8000) >> 16) & 0xFFFF))
    for i, b in blobs.items():
        if i != ti:
            regions.append((secbase[i], bytes(b)))
    entries = {text_base + y["value"] for y in syms if y["shndx"] == ti and y["name"] and
               not y["name"].startswith((".", "gcc2", "__gnu", "L"))}
    entries.add(func)
    protos, rets = parse_protos(itext)
    cc.remove_intermediates(base)
    return dict(text=bytes(blobs[ti]), text_base=text_base, regions=regions, jtab=jtab, entries=entries,
                protos=protos, ret=rets.get(func, "i"), undef=undef)


# ------------------------------------------------------------------ the interpreter
class Side:
    """One run: the original (code from the ROM image) or the draft (compiled code placed at the same address)."""

    def __init__(self, image, seed, bias, protos, mine=None, func=0, tsize=0):
        self.image, self.seed, self.bias, self.protos, self.mine = image, seed, bias, protos, mine
        self.func, self.tsize = func, tsize
        self.w = {}            # written words
        self.h = 0             # hash of the comparable memory that differs from its initial value
        self.r = [0] * 32
        self.f = [0] * 32
        self.hi = self.lo = 0
        self.fcsr = 0
        self.events = []
        self.ncalls = 0
        self.cover = set()
        self.dec = {}
        self.fresh = set()     # argument registers written since the last call
        self.fresh_stack = {}  # outgoing stack argument words written since the last call
        self.regions = mine["regions"] if mine else []
        self.priv = [(lo, lo + len(b)) for lo, b in self.regions]
        if mine:
            self.code, self.code_lo = mine["text"], mine["text_base"]
        else:
            self.code, self.code_lo = image, VRAM

    trace = None

    def trace_step(self, pc, w):
        """Debugging (--trace): log the previous instruction's register changes, then this instruction."""
        r, f = self.r, self.f
        prev = getattr(self, "_tprev", None)
        if prev is not None:
            ch = ["%s=%X" % (cc.mipsdis.R[k], r[k] & M32) for k in range(32) if r[k] != prev[0][k]]
            ch += ["f%d=%X(%g)" % (k, f[k], u2f(f[k])) for k in range(32) if f[k] != prev[1][k]]
            self.trace[-1] += "    " + " ".join(ch)
        self._tprev = (list(r), list(f))
        self.trace.append("%08X %s" % (pc, cc.mipsdis.dis(w, pc)[0]))

    # memory
    def base(self, a):
        if VRAM <= a < VRAM + len(self.image) - 3:
            return _I.unpack_from(self.image, a - VRAM)[0]
        for lo, b in self.regions:
            if lo <= a < lo + len(b):
                return _I.unpack_from(b, a - lo)[0] if a + 4 <= lo + len(b) else 0
        if STACK_LO <= a < SP0:
            return UNINIT
        return gen_value(mix(self.seed, a), self.bias)

    wild = False   # an access at the top of the address space: a pointer that wrapped around (see check())

    def rw(self, a):
        a &= 0xFFFFFFFC
        if a >= 0xFFFF0000:
            self.wild = True
        v = self.w.get(a)
        return self.base(a) if v is None else v

    def comparable(self, a):
        if STACK_LO <= a < CALLER_HI:
            return False
        for lo, hi in self.priv:
            if lo <= a < hi:
                return False
        return True

    def nv(self, v):
        """A stored value as compared: pointers into the stack (frame layouts differ) and into the draft's own
        literals (placed elsewhere) are compared by kind/content, not address."""
        if STACK_LO <= v < STACKISH_HI:
            return 0x100000000
        for lo, hi in self.priv:
            if lo <= v < hi:
                return 0x200000000 | cstr_crc(self.read_bytes(v, 32))
        return v

    def read_bytes(self, a, n):
        return b"".join(_I.pack(self.rw(a + k)) for k in range(0, n + 4, 4))[a & 3:(a & 3) + n]

    def ww(self, a, v):
        a &= 0xFFFFFFFC
        if a >= 0xFFFF0000:
            self.wild = True
        old = self.w.get(a)
        self.w[a] = v
        if self.comparable(a):
            b = self.base(a)
            o = b if old is None else old
            if o != b:
                self.h ^= mix(a, self.nv(o))
            if v != b:
                self.h ^= mix(a, self.nv(v))
        if STACK_LO <= a < SP0:
            sp = self.r[29] & M32
            if sp + 16 <= a < sp + 16 + 64:
                self.fresh_stack[a - sp] = True

    def snapshot(self):
        out = {}
        for a, v in self.w.items():
            if self.comparable(a) and v != self.base(a):
                out[a] = self.nv(v)
        return out

    def wbyte(self, a, v, n):
        """Store n (1, 2) bytes big-endian at a (a misaligned halfword is an address error on the N64: aligned
        here, the same way on both sides)."""
        a &= ~(n - 1) & M32
        sh = (4 - n - (a & 3)) * 8
        m = ((1 << (8 * n)) - 1) << sh
        o = self.rw(a)
        self.ww(a, (o & ~m & M32) | ((v << sh) & m))

    def rbyte(self, a, n):
        a &= ~(n - 1) & M32
        sh = (4 - n - (a & 3)) * 8
        return (self.rw(a) >> sh) & ((1 << (8 * n)) - 1)

    # code
    def fetch(self, pc):
        d = self.dec.get(pc)
        if d is None:
            off = pc - self.code_lo
            if not (0 <= off <= len(self.code) - 4):
                raise Unsupported("execution left the code at %08X" % pc)
            w, = _I.unpack_from(self.code, off)
            d = (w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63,
                 (w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF, w & 0xFFFF, w)
            self.dec[pc] = d
        return d

    def internal_call(self, t):
        if self.mine:
            return t in self.mine["entries"]
        return t == self.func

    def jump_ok(self, t):
        if self.mine:
            return self.code_lo <= t < self.code_lo + len(self.code)
        return self.func <= t < self.func + self.tsize

    def jtarget(self, pc, w):
        if self.mine:
            t = self.mine["jtab"].get(pc)
            if t is not None:
                return t
        return ((pc + 4) & 0xF0000000) | ((w & 0x3FFFFFF) << 2)

    # FPU
    def fs(self, i):
        return u2f(self.f[i])

    def fd(self, i):
        return u2d((self.f[i + 1] << 32) | self.f[i])

    # A NaN result gets one fixed pattern: which operand's NaN payload survives depends on operand order, which
    # differs between equivalent compilations (and the R4300 traps NaN operands anyway)
    def setfs(self, i, x):
        self.f[i] = 0x7FBFFFFF if x != x else f2u(x)

    def setfd(self, i, x):
        b = 0x7FF7FFFFFFFFFFFF if x != x else d2u(x)
        self.f[i], self.f[i + 1] = b & M32, b >> 32

    # calls
    def norm_arg(self, v, kind):
        return self.nv(v & M32) if kind == "i" else v & M32

    def call_args(self, target):
        """The arguments the callee reads (liveness over its code in the ROM), or, for a callee whose code is
        unknown (function pointers), the argument registers set since the last call."""
        r, f = self.r, self.f
        sp = r[29] & M32
        ar = arity(target)
        if ar is not None:
            vals = []
            for x in sorted(ar):
                if x < 32:
                    vals.append(("i", x, self.nv(r[x] & M32)))
                elif x < 100:
                    vals.append(("f", x, f[x - 32]))
                else:
                    vals.append(("i", x, self.nv(self.rw(sp + x - 100))))
            return ("P", tuple(vals))
        regs = {k: self.nv(r[k] & M32) for k in (4, 5, 6, 7)}
        regs.update({32 + k: f[k] for k in (12, 13, 14, 15)})
        stk = {o: self.nv(self.rw(sp + o)) for o in self.fresh_stack}
        return ("U", regs, frozenset(self.fresh), stk)

    def stub(self, target, site):
        idx = self.ncalls
        self.ncalls += 1
        args = self.call_args(target)
        self.events.append(("call", target & M32, args, self.h, site))
        r, f, seed = self.r, self.f, self.seed
        # output parameters: the never-written stack words a stack pointer argument points at are "written by the
        # callee" (with the never-written pattern, so both sides read the same whatever their frame layouts)
        if args[0] == "P":
            regs = [x for k, x, v in args[1] if 4 <= x <= 7 and v == 0x100000000]
        else:
            regs = [k for k in self.fresh if 4 <= k <= 7]
        for reg in regs:
            p = r[reg] & M32
            if STACK_LO <= p < SP0:
                for off in range(0, 0x40, 4):
                    a = (p + off) & 0xFFFFFFFC
                    if a < SP0 and a not in self.w:
                        self.w[a] = UNINIT
        for k in (1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25):
            r[k] = sx32(mix(seed, 1, idx, k))
        # the result: often a fresh buffer (allocators, lookups), else a plausible value
        h = mix(seed, 2, idx)
        r[2] = sx32(0x80300000 + (idx % 256) * 0x4000 if h % 10 < 4 else gen_value(h >> 4, max(self.bias, 20)))
        r[3] = sx32(gen_value(mix(seed, 3, idx), self.bias))
        for k in range(0, 20):
            f[k] = mix(seed, 4, idx, k) & M32
        f[0] = gen_value(mix(seed, 5, idx), 0) if mix(seed, 6, idx) % 2 else f2u(((mix(seed, 8, idx) % 2001) - 1000) / 8.0)
        self.hi = mix(seed, 9, idx) & M64
        self.lo = mix(seed, 10, idx) & M64
        self.fresh = set()
        self.fresh_stack = {}

    def run(self, args, fargs, limit=STEP_LIMIT):
        r, f = self.r, self.f
        for k in range(32):
            r[k] = sx32(mix(self.seed, 11, k))
        for k in range(32):
            f[k] = mix(self.seed, 12, k) & M32
        r[0] = 0
        for i, v in enumerate(args):
            r[4 + i] = sx32(v)
        f[12], f[13], f[14], f[15] = fargs
        r[29] = SP0
        r[31] = RA_MAGIC
        saved = [r[k] for k in (16, 17, 18, 19, 20, 21, 22, 23, 30)]
        fsaved = [f[k] for k in (20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31)]
        pc = self.func   # the draft is placed so its function starts at the original's address
        npc = pc + 4
        steps = 0
        rec = self.cover if not self.mine else None
        rw, ww, fetch = self.rw, self.ww, self.fetch
        while True:
            if pc == RA_MAGIC:
                self.events.append(("ret", r[2] & M32, r[3] & M32, f[0], f[1], self.h,
                                    [r[k] for k in (16, 17, 18, 19, 20, 21, 22, 23, 30)] == saved and r[29] == SP0,
                                    [f[k] for k in (20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31)] == fsaved))
                return False
            if pc == EXT:
                self.stub(self.ext_target, self.ext_site)
                pc = r[31] & M32
                npc = pc + 4
                continue
            steps += 1
            if steps > limit:
                return True
            op, rs, rt, rd, sa, fn, simm, uimm, w = fetch(pc)
            if rec is not None:
                rec.add(pc)
            if self.trace is not None:
                self.trace_step(pc, w)
            cur = pc
            pc = npc
            npc = pc + 4
            if op == 0:
                if fn == 0x21 or fn == 0x20:    # addu add
                    if rd: r[rd] = sx32(r[rs] + r[rt])
                elif fn == 0x00:                # sll (nop)
                    if rd: r[rd] = sx32(r[rt] << sa)
                elif fn == 0x25:                # or
                    if rd: r[rd] = r[rs] | r[rt]
                elif fn == 0x23 or fn == 0x22:  # subu sub
                    if rd: r[rd] = sx32(r[rs] - r[rt])
                elif fn == 0x08:                # jr
                    t = r[rs] & M32
                    if t == RA_MAGIC or self.jump_ok(t) or (rs == 31):
                        npc = t
                    else:
                        self.ext_target, self.ext_site = t, cur
                        npc = EXT
                elif fn == 0x09:                # jalr
                    t = r[rs] & M32
                    if rd: r[rd] = cur + 8
                    if self.internal_call(t):
                        npc = t
                    else:
                        self.ext_target, self.ext_site = t, cur
                        npc = EXT
                elif fn == 0x02:                # srl
                    if rd: r[rd] = sx32((r[rt] & M32) >> sa)
                elif fn == 0x03:                # sra
                    if rd: r[rd] = sx32(s32(r[rt]) >> sa)
                elif fn == 0x24:                # and
                    if rd: r[rd] = r[rs] & r[rt]
                elif fn == 0x2A:                # slt
                    if rd: r[rd] = 1 if s64(r[rs]) < s64(r[rt]) else 0
                elif fn == 0x2B:                # sltu
                    if rd: r[rd] = 1 if r[rs] < r[rt] else 0
                elif fn == 0x26:                # xor
                    if rd: r[rd] = r[rs] ^ r[rt]
                elif fn == 0x27:                # nor
                    if rd: r[rd] = ~(r[rs] | r[rt]) & M64
                elif fn == 0x04:                # sllv
                    if rd: r[rd] = sx32(r[rt] << (r[rs] & 31))
                elif fn == 0x06:                # srlv
                    if rd: r[rd] = sx32((r[rt] & M32) >> (r[rs] & 31))
                elif fn == 0x07:                # srav
                    if rd: r[rd] = sx32(s32(r[rt]) >> (r[rs] & 31))
                elif fn == 0x10:
                    if rd: r[rd] = self.hi
                elif fn == 0x12:
                    if rd: r[rd] = self.lo
                elif fn == 0x11:
                    self.hi = r[rs]
                elif fn == 0x13:
                    self.lo = r[rs]
                elif fn == 0x18:                # mult
                    p = s32(r[rs]) * s32(r[rt])
                    self.lo, self.hi = sx32(p), sx32(p >> 32)
                elif fn == 0x19:                # multu
                    p = (r[rs] & M32) * (r[rt] & M32)
                    self.lo, self.hi = sx32(p), sx32(p >> 32)
                elif fn == 0x1A or fn == 0x1B:  # div divu
                    if fn == 0x1A:
                        a, b = s32(r[rs]), s32(r[rt])
                    else:
                        a, b = r[rs] & M32, r[rt] & M32
                    if b == 0:
                        self.lo = self.hi = 0
                    else:
                        q = abs(a) // abs(b)
                        if (a < 0) != (b < 0):
                            q = -q
                        self.lo, self.hi = sx32(q), sx32(a - q * b)
                elif fn == 0x1C or fn == 0x1D:  # dmult dmultu
                    p = s64(r[rs]) * s64(r[rt]) if fn == 0x1C else r[rs] * r[rt]
                    self.lo, self.hi = p & M64, (p >> 64) & M64
                elif fn == 0x1E or fn == 0x1F:  # ddiv ddivu
                    a, b = (s64(r[rs]), s64(r[rt])) if fn == 0x1E else (r[rs], r[rt])
                    if b == 0:
                        self.lo = self.hi = 0
                    else:
                        q = abs(a) // abs(b)
                        if (a < 0) != (b < 0):
                            q = -q
                        self.lo, self.hi = q & M64, (a - q * b) & M64
                elif fn == 0x2D or fn == 0x2C:  # daddu dadd
                    if rd: r[rd] = (r[rs] + r[rt]) & M64
                elif fn == 0x2F or fn == 0x2E:  # dsubu dsub
                    if rd: r[rd] = (r[rs] - r[rt]) & M64
                elif fn == 0x38:
                    if rd: r[rd] = (r[rt] << sa) & M64
                elif fn == 0x3C:
                    if rd: r[rd] = (r[rt] << (sa + 32)) & M64
                elif fn == 0x3A:
                    if rd: r[rd] = r[rt] >> sa
                elif fn == 0x3E:
                    if rd: r[rd] = r[rt] >> (sa + 32)
                elif fn == 0x3B:
                    if rd: r[rd] = (s64(r[rt]) >> sa) & M64
                elif fn == 0x3F:
                    if rd: r[rd] = (s64(r[rt]) >> (sa + 32)) & M64
                elif fn == 0x14:
                    if rd: r[rd] = (r[rt] << (r[rs] & 63)) & M64
                elif fn == 0x16:
                    if rd: r[rd] = r[rt] >> (r[rs] & 63)
                elif fn == 0x17:
                    if rd: r[rd] = (s64(r[rt]) >> (r[rs] & 63)) & M64
                elif fn == 0x0D or fn == 0x0C:  # break syscall
                    self.events.append(("break", (w >> 6) & 0xFFFFF, self.h))
                    return False
                elif fn == 0x0F:                # sync
                    pass
                elif 0x30 <= fn <= 0x36:        # traps
                    a, b = r[rs], r[rt]
                    hit = {0x30: s64(a) >= s64(b), 0x31: a >= b, 0x32: s64(a) < s64(b), 0x33: a < b,
                           0x34: a == b, 0x36: a != b}.get(fn, False)
                    if hit:
                        self.events.append(("break", 0x7000 + fn, self.h))
                        return False
                else:
                    raise Unsupported("SPECIAL %02X at %08X" % (fn, cur))
                if rd in (4, 5, 6, 7):
                    self.fresh.add(rd)
            elif op == 0x09 or op == 0x08:      # addiu addi
                if rt:
                    r[rt] = sx32(r[rs] + simm)
                    if 4 <= rt <= 7: self.fresh.add(rt)
            elif op == 0x23:                    # lw
                v = rw((r[rs] + simm) & M32)
                if rt:
                    r[rt] = sx32(v)
                    if 4 <= rt <= 7: self.fresh.add(rt)
            elif op == 0x2B:                    # sw
                ww((r[rs] + simm) & M32, r[rt] & M32)
            elif op == 0x0F:                    # lui
                if rt:
                    r[rt] = sx32(uimm << 16)
                    if 4 <= rt <= 7: self.fresh.add(rt)
            elif op == 0x31:                    # lwc1
                f[rt] = rw((r[rs] + simm) & M32)
                if 12 <= rt <= 15: self.fresh.add(32 + rt)
            elif op == 0x39:                    # swc1
                ww((r[rs] + simm) & M32, f[rt])
            elif op == 0x04 or op == 0x05 or op == 0x14 or op == 0x15:   # beq bne beql bnel
                take = (r[rs] == r[rt]) == (op == 0x04 or op == 0x14)
                if take:
                    npc = (pc + (simm << 2)) & M32
                elif op >= 0x14:
                    pc = npc
                    npc = pc + 4
            elif op == 0x03 or op == 0x02:      # jal j
                t = self.jtarget(cur, w)
                if op == 0x03:
                    r[31] = cur + 8
                if (op == 0x03 and self.internal_call(t)) or (op == 0x02 and self.jump_ok(t)):
                    npc = t
                else:
                    self.ext_target, self.ext_site = t, cur
                    npc = EXT
            elif op == 0x11:                    # COP1
                self.cop1(cur, rs, rt, rd, sa, fn, simm)
                if rs == 8:                     # bc1x
                    c = (self.fcsr >> 23) & 1
                    take = c == (rt & 1)
                    if take:
                        npc = (pc + (simm << 2)) & M32
                    elif rt & 2:
                        pc = npc
                        npc = pc + 4
                elif rs in (0, 2) and rt:
                    if 4 <= rt <= 7: self.fresh.add(rt)
            elif op in (0x06, 0x07, 0x16, 0x17):  # blez bgtz blezl bgtzl
                v = s64(r[rs])
                take = v <= 0 if op in (0x06, 0x16) else v > 0
                if take:
                    npc = (pc + (simm << 2)) & M32
                elif op >= 0x16:
                    pc = npc
                    npc = pc + 4
            elif op == 0x01:                    # REGIMM
                v = s64(r[rs])
                kind = rt & 0x1F
                if kind in (16, 17):
                    r[31] = cur + 8
                take = v < 0 if kind in (0, 2, 16) else v >= 0
                if kind not in (0, 1, 2, 3, 16, 17):
                    raise Unsupported("REGIMM %d at %08X" % (kind, cur))
                if take:
                    npc = (pc + (simm << 2)) & M32
                elif kind in (2, 3):
                    pc = npc
                    npc = pc + 4
            elif op == 0x0A:                    # slti
                if rt: r[rt] = 1 if s64(r[rs]) < simm else 0
            elif op == 0x0B:                    # sltiu
                if rt: r[rt] = 1 if r[rs] < (simm & M64) else 0
            elif op == 0x0C:                    # andi
                if rt: r[rt] = r[rs] & uimm
            elif op == 0x0D:                    # ori
                if rt:
                    r[rt] = r[rs] | uimm
                    if 4 <= rt <= 7: self.fresh.add(rt)
            elif op == 0x0E:                    # xori
                if rt: r[rt] = r[rs] ^ uimm
            elif op == 0x18 or op == 0x19:      # daddi daddiu
                if rt: r[rt] = (r[rs] + simm) & M64
            elif op == 0x20 or op == 0x24:      # lb lbu
                v = self.rbyte((r[rs] + simm) & M32, 1)
                if rt:
                    r[rt] = (v - 0x100 if (op == 0x20 and v & 0x80) else v) & M64
                    if 4 <= rt <= 7: self.fresh.add(rt)
            elif op == 0x21 or op == 0x25:      # lh lhu
                v = self.rbyte((r[rs] + simm) & M32, 2)
                if rt:
                    r[rt] = (v - 0x10000 if (op == 0x21 and v & 0x8000) else v) & M64
                    if 4 <= rt <= 7: self.fresh.add(rt)
            elif op == 0x28:                    # sb
                self.wbyte((r[rs] + simm) & M32, r[rt] & 0xFF, 1)
            elif op == 0x29:                    # sh
                self.wbyte((r[rs] + simm) & M32, r[rt] & 0xFFFF, 2)
            elif op == 0x27:                    # lwu
                if rt: r[rt] = rw((r[rs] + simm) & M32)
            elif op == 0x37:                    # ld
                a = (r[rs] + simm) & M32
                if rt: r[rt] = (rw(a) << 32) | rw(a + 4)
            elif op == 0x3F:                    # sd
                a = (r[rs] + simm) & M32
                ww(a, (r[rt] >> 32) & M32)
                ww(a + 4, r[rt] & M32)
            elif op == 0x35:                    # ldc1 (FR=0: even register = low word)
                a = (r[rs] + simm) & M32
                f[rt + 1], f[rt] = rw(a), rw(a + 4)
            elif op == 0x3D:                    # sdc1
                a = (r[rs] + simm) & M32
                ww(a, f[rt + 1])
                ww(a + 4, f[rt])
            elif op == 0x22 or op == 0x26:      # lwl lwr
                a = (r[rs] + simm) & M32
                word = rw(a)
                k = a & 3
                old = r[rt] & M32
                if op == 0x22:
                    v = ((word << (8 * k)) & M32) | (old & ((1 << (8 * k)) - 1))
                else:
                    sh = 8 * (3 - k)
                    v = (word >> sh) | (old & ~(M32 >> sh) & M32)
                if rt: r[rt] = sx32(v)
            elif op == 0x2A or op == 0x2E:      # swl swr
                a = (r[rs] + simm) & M32
                word = rw(a)
                k = a & 3
                v = r[rt] & M32
                if op == 0x2A:
                    nw = (word & ~(M32 >> (8 * k)) & M32) | (v >> (8 * k))
                else:
                    sh = 8 * (3 - k)
                    nw = (word & ((1 << sh) - 1)) | ((v << sh) & M32)
                ww(a, nw)
            elif op == 0x2F:                    # cache
                pass
            elif op == 0x10:                    # COP0
                if rs == 0 and rt:
                    r[rt] = 0
            else:
                raise Unsupported("opcode %02X at %08X (%s)" % (op, cur, cc.mipsdis.dis(w, cur)[0]))

    def cop1(self, cur, rs, ft, fs, fd, fn, simm):
        f, r = self.f, self.r
        if rs == 0:                     # mfc1
            if ft: r[ft] = sx32(f[fs])
            return
        if rs == 4:                     # mtc1
            f[fs] = r[ft] & M32
            if 12 <= fs <= 15: self.fresh.add(32 + fs)
            return
        if rs == 2:                     # cfc1
            if ft: r[ft] = sx32(self.fcsr if fs == 31 else 0x0B00)
            return
        if rs == 6:                     # ctc1
            if fs == 31: self.fcsr = r[ft] & M32
            return
        if rs == 1:                     # dmfc1 (FR=0: the pair)
            if ft: r[ft] = (f[fs + 1] << 32) | f[fs] if fs % 2 == 0 else sx32(f[fs])
            return
        if rs == 5:
            f[fs] = r[ft] & M32
            if fs % 2 == 0: f[fs + 1] = (r[ft] >> 32) & M32
            return
        if rs == 8:
            return                      # bc1x: handled by the caller
        if rs not in (16, 17, 20, 21):
            raise Unsupported("COP1 rs=%d at %08X" % (rs, cur))
        dbl = rs == 17
        get = self.fd if dbl else self.fs
        put = self.setfd if dbl else self.setfs
        if rs == 20 or rs == 21:        # from w / l
            if rs == 20:
                v = s32(f[fs])
            else:
                v = s64((f[fs + 1] << 32) | f[fs])
            if fn == 0x20:
                self.setfs(fd, float(v))
            elif fn == 0x21:
                self.setfd(fd, float(v))
            else:
                raise Unsupported("cvt from w/l fn %02X at %08X" % (fn, cur))
            return
        if fn >= 0x30:                  # c.cond
            a, b = get(fs), get(ft)
            un = math.isnan(a) or math.isnan(b)
            res = ((fn & 1) and un) or ((fn & 2) and not un and a == b) or ((fn & 4) and not un and a < b)
            self.fcsr = (self.fcsr | (1 << 23)) if res else (self.fcsr & ~(1 << 23))
            return
        if 12 <= fd <= 15:
            self.fresh.add(32 + fd)
        a = get(fs)
        if fn <= 3:
            b = get(ft)
            try:
                if fn == 0: x = a + b
                elif fn == 1: x = a - b
                elif fn == 2: x = a * b
                else:
                    x = a / b if b != 0 else (math.nan if a == 0 or math.isnan(a) else math.copysign(math.inf, a) * math.copysign(1, b))
            except OverflowError:
                x = math.inf
            put(fd, x)
        elif fn == 4:
            put(fd, math.sqrt(a) if a >= 0 else math.nan)
        elif fn == 5:
            put(fd, abs(a))
        elif fn == 6:
            if dbl:
                f[fd], f[fd + 1] = f[fs], f[fs + 1]
            else:
                f[fd] = f[fs]
        elif fn == 7:
            put(fd, -a)
        elif fn == 0x20:
            self.setfs(fd, a)
        elif fn == 0x21:
            if dbl:
                raise Unsupported("cvt.d.d at %08X" % cur)
            self.setfd(fd, a)
        elif fn in (0x0C, 0x0D, 0x0E, 0x0F, 0x24):
            mode = {0x0C: 0, 0x0D: 1, 0x0E: 2, 0x0F: 3}.get(fn, self.fcsr & 3)
            if not math.isfinite(a):
                v = 0x7FFFFFFF
            else:
                v = round(a) if mode == 0 else int(a) if mode == 1 else math.ceil(a) if mode == 2 else math.floor(a)
                if not -0x80000000 <= v <= 0x7FFFFFFF:
                    v = 0x7FFFFFFF
            f[fd] = v & M32
        else:
            raise Unsupported("COP1 fn %02X at %08X" % (fn, cur))


# ------------------------------------------------------------------ comparing two runs
def cstr_crc(b):
    """A literal compared by content: the C string (or the first 32 bytes) it starts with."""
    n = b.find(b"\0")
    return zlib.crc32(b[:n + 1] if n >= 0 else b)


def same_val(a, b):
    """0 = same, 1 = float last-bits difference, 2 = different."""
    if a == b:
        return 0
    if a >= 0x200000000 and b <= M32:
        a, b = b, a
    if b >= 0x200000000 and a <= M32:   # the draft's literal vs the original's: compare what they point at
        img = image()
        if VRAM <= a < VRAM + len(img) - 32:
            return 0 if (0x200000000 | cstr_crc(img[a - VRAM:a - VRAM + 32])) == b else 2
        return 2
    if isinstance(a, int) and isinstance(b, int) and a <= M32 and b <= M32 and fclose(a, b):
        return 1
    return 2


def cmp_args(x, y, kinds_known):
    worst = 0
    if x[0] == "P" and y[0] == "P":
        for (k1, r1, v1), (k2, r2, v2) in zip(x[1], y[1]):
            d = same_val(v1, v2)
            if d == 1 and k1 == "i":
                d = 2
            worst = max(worst, d)
        return worst, ""
    # unknown callee: compare the argument registers both sides set since the last call
    _, ra, fa, sa = x
    _, rb, fb, sb = y
    for k in sorted(fa & fb):
        if k < 32:   # floating-point registers and stack slots are too often scratch to compare without the
            worst = max(worst, same_val(ra[k], rb[k]))   # callee's code
    return worst, ""


def describe(ev):
    if ev[0] == "call":
        return "call func_%08X at %08X" % (ev[1], ev[4])
    if ev[0] == "ret":
        return "return"
    return ev[0]


def compare(orig, mine, ret_kind):
    """-> (status 0/1/2, message, event index)"""
    worst = 0
    note = ""
    n = min(len(orig.events), len(mine.events))
    for i in range(n):
        a, b = orig.events[i], mine.events[i]
        if a[0] != b[0]:
            return 2, "event %d: original %s, draft %s" % (i, describe(a), describe(b)), i
        if a[0] == "call":
            if a[1] != b[1]:
                return 2, "event %d: original calls func_%08X (at %08X), draft calls func_%08X" % (i, a[1], a[4], b[1]), i
            d, _ = cmp_args(a[2], b[2], True)
            if d == 2:
                return 2, "event %d: %s: arguments differ: original %s, draft %s" % (i, describe(a), fmt_args(a[2]), fmt_args(b[2])), i
            if d == 1 and not note:
                note = "event %d: %s: float argument differs in the last bits" % (i, describe(a))
            worst = max(worst, d)
            if a[3] != b[3]:
                return -1, "memory", i
        elif a[0] == "ret":
            d = 0
            uv0, uv1, uf0, uf1 = ret_kind
            if uv0 and orig.nv(a[1]) != mine.nv(b[1]):
                d = 2
            if uv1 and a[2] != b[2]:
                d = 2
            if uf0:
                d = max(d, same_val(a[3], b[3]) if not uf1 else (0 if (a[3], a[4]) == (b[3], b[4]) else 2))
            if d == 2:
                return 2, "event %d: return value differs: original v0=%08X f0=%08X, draft v0=%08X f0=%08X" % (
                    i, a[1], a[3], b[1], b[3]), i
            if d == 1 and not note:
                note = "return value differs in the last bits"
            worst = max(worst, d)
            if a[6] != b[6] or a[7] != b[7]:
                return 2, "saved registers or stack pointer not restored the same way", i
            if a[5] != b[5]:
                return -1, "memory", i
        else:
            if a[1] != b[1]:
                return 2, "event %d: break/trap %X vs %X" % (i, a[1], b[1]), i
            if a[2] != b[2]:
                return -1, "memory", i
    return worst, note, n


def regname(x):
    if x < 32:
        return cc.mipsdis.R[x]
    if x < 100:
        return "f%d" % (x - 32)
    return "sp+%d" % (x - 100)


def fmt_args(a):
    if a[0] == "P":
        return "(" + ", ".join("%s=%s" % (regname(x), "%X" % v if v <= M32 else "<stack>") for k, x, v in a[1]) + ")"
    return "regs " + ", ".join("%s=%X" % ({4: "a0", 5: "a1", 6: "a2", 7: "a3"}.get(k, "f%d" % (k - 32)), v)
                               for k, v in sorted(a[1].items()) if k in a[2])


def mem_diff(o, m):
    so, sm = o.snapshot(), m.snapshot()
    out, worst = [], 0
    for a in sorted(set(so) | set(sm)):
        vo = so.get(a, o.base(a))
        vm = sm.get(a, m.base(a))
        d = same_val(vo, vm)
        if d:
            worst = max(worst, d)
            if len(out) < 6:
                out.append("%08X: original %s, draft %s" % (a, "%08X" % vo if vo <= M32 else "<stack/literal ptr>",
                                                            "%08X" % vm if vm <= M32 else "<stack/literal ptr>"))
    return worst, out


# ------------------------------------------------------------------ one function
_IMAGE = None


def image():
    global _IMAGE
    if _IMAGE is None:
        _IMAGE = cc.code_image()
    return _IMAGE


def ret_kind_of(func, declared):
    ret_used(func)
    if declared == "v":    # the draft says void: a caller reading v0 reads whatever was left there
        return (False,) * 4
    if _sites.get(func):   # called directly somewhere: compare what the callers read
        return ret_used(func)
    return {"v": (False,) * 4, "l": (True, True, False, False), "f": (False, False, True, False),
            "d": (False, False, True, True)}.get(declared, (True, False, False, False))


def trial(job, seed):
    func, tsize, mine = job["func"], job["tsize"], job["mine"]
    ret_kind = ret_kind_of(func, mine["ret"])
    img = image()
    bias = -1 if seed % 5 == 0 else (10, 25, 40, 25)[seed % 4]
    args = [0x80600000 + i * 0x10000 if mix(seed, 99, i) % 2 else gen_value(mix(seed, 100, i), max(bias, 20))
            for i in range(4)]
    args = [v & 7 if v >= 0xFFFFFF00 else v for v in args]   # no -1..-4 as an argument (usually a pointer)
    fargs = [f2u(((mix(seed, 101, i) % 4001) - 2000) / 16.0) for i in range(4)]
    o = Side(img, seed, bias, mine["protos"], None, func, tsize)
    m = Side(img, seed, bias, mine["protos"], mine, func, tsize)
    to = o.run(args, fargs)
    tm = m.run(args, fargs)
    st, msg, at = compare(o, m, ret_kind)
    if st == -1:   # memory differs at event `at`: find where (rerun both, stopping there)
        o2 = Side(img, seed, bias, mine["protos"], None, func, tsize)
        m2 = Side(img, seed, bias, mine["protos"], mine, func, tsize)
        stop_o, stop_m = StopAt(o2, at), StopAt(m2, at)
        stop_o.go(args, fargs)
        stop_m.go(args, fargs)
        d, lines = mem_diff(o2, m2)
        if d == 2:
            st, msg = 2, "%s: memory differs:\n      %s" % (describe(o.events[at]), "\n      ".join(lines))
        else:
            st, msg = 1, "%s: a float in memory differs in the last bits (%s)" % (describe(o.events[at]), lines[0] if lines else "")
            if d == 0:
                st, msg = 2, "%s: memory differs (pointer to the stack or to a literal stored)" % describe(o.events[at])
    trunc = to or tm
    if st != 2 and len(o.events) != len(m.events) and not trunc:
        st, msg = 2, "original made %d calls, draft %d" % (len(o.events) - 1, len(m.events) - 1)
    # a pointer that wrapped around the address space (a random -4 used as a pointer): the compiler may assume
    # pointer arithmetic never wraps (strength-reduced loop bounds), so equivalent code can differ here
    return st, msg, trunc, o.cover, o.wild or m.wild


class StopAt:
    """Run a side until it records event number n (then stop, memory as it was at that event)."""

    def __init__(self, side, n):
        self.side, self.n = side, n

    def go(self, args, fargs):
        side, n = self.side, self.n

        class Halt(Exception):
            pass

        lst = type("L", (list,), {})()

        def app(ev):
            list.append(lst, ev)
            if len(lst) > n:
                raise Halt()
        lst.append = app
        side.events = lst
        try:
            side.run(args, fargs)
        except Halt:
            pass


def check(job, trials):
    func = job["func"]
    if job.get("error"):
        return dict(func=func, status="ERROR", msg=job["error"], cover=0.0, trials=0)
    covered = set()
    worst, first, notes, done, truncs, wild = 0, "", "", 0, 0, 0
    try:
        for seed in range(1, trials + 1):
            st, msg, trunc, cov, wrapped = trial(job, seed)
            covered |= cov
            done += 1
            truncs += trunc
            if st == 2 and wrapped:
                wild += 1
                if not notes:
                    notes = "trial %d differs, but only after a pointer wrapped around (ignored): %s" % (seed, msg)
                continue
            if st == 2:
                worst, first = 2, "trial %d: %s" % (seed, msg)
                break
            if st == 1 and not notes:
                notes = "trial %d: %s" % (seed, msg)
            worst = max(worst, st)
    except Unsupported as e:
        return dict(func=func, status="ERROR", msg=str(e), cover=0.0, trials=done)
    except RecursionError:
        return dict(func=func, status="ERROR", msg="recursion", cover=0.0, trials=done)
    except Exception as e:  # a tool bug: report it, keep the other functions going
        import traceback
        return dict(func=func, status="ERROR", msg="tool error: %r %s" % (e, traceback.format_exc().splitlines()[-3].strip()),
                    cover=0.0, trials=done)
    cover = len([a for a in covered if func <= a < func + job["tsize"]]) / max(1, job["tsize"] // 4)
    if worst == 2:
        status = "DIFF"
    elif truncs == done or wild == done:
        status = "UNSURE"
    else:
        status = "SAME~" if worst == 1 else "SAME"
    return dict(func=func, status=status, msg=first or notes, cover=cover, trials=done, truncated=truncs)


def prepare(src, func, flags="-O2 -ffast-math"):
    tsize = cc.target_size(func)
    if not tsize:
        return dict(func=func, error="no size for %08X in asm/*/index.tsv" % func)
    try:
        mine = load_draft(src, func, flags)
    except Unsupported as e:
        return dict(func=func, error=str(e))
    return dict(func=func, tsize=tsize, mine=mine, src=src)


def _work(a):
    job, trials = a
    return check(job, trials)


def main():
    import argparse, glob
    ap = argparse.ArgumentParser()
    ap.add_argument("src", nargs="*")
    ap.add_argument("--pins", action="store_true")
    ap.add_argument("--save", action="store_true")
    ap.add_argument("--trials", type=int, default=60)
    ap.add_argument("-j", type=int, default=max(1, (os.cpu_count() or 2) - 2))
    ap.add_argument("-v", action="store_true")
    ap.add_argument("--flags", default="-O2 -ffast-math",
                    help="compiler flags for the draft; --selftest compiles matched functions with other flags: the "
                         "same C compiled differently must behave the same, so any DIFF there is an interpreter bug")
    ap.add_argument("--selftest", type=int, metavar="N", help="check the interpreter on N matched functions")
    ap.add_argument("--trace", type=int, metavar="SEED",
                    help="debugging: run trial SEED of the one file given and write both instruction traces to "
                         "build/equiv_orig.txt and build/equiv_draft.txt")
    a = ap.parse_args()
    if a.trace:
        m = re.search(r"([0-9A-Fa-f]{8})", os.path.basename(a.src[0]))
        job = prepare(a.src[0], int(m.group(1), 16), a.flags)
        Side.trace = []
        orig_init = Side.__init__

        def init(self, *x, **k):
            orig_init(self, *x, **k)
            self.trace = []
            sides.append(self)
        sides = []
        Side.__init__ = init
        print(trial(job, a.trace)[:2])
        for s, name in zip(sides[:2], ("orig", "draft")):
            open(os.path.join(ROOT, "build", "equiv_%s.txt" % name), "w").write("\n".join(s.trace) + "\n")
        return
    if a.selftest:
        allsrc = sorted(glob.glob(os.path.join(ROOT, "src", "*", "*.c")))
        step = max(1, len(allsrc) // a.selftest)
        a.src = allsrc[::step][:a.selftest]
        if a.flags == "-O2 -ffast-math":
            a.flags = "-O1 -ffast-math"
    files = []
    if a.pins:
        want = {s.upper() for s in a.src}
        for p in sorted(glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))):
            ad = os.path.basename(p)[:8].upper()
            if not want or ad in want:
                files.append(p)
    else:
        files = a.src
    jobs = []
    for p in files:
        m = re.search(r"([0-9A-Fa-f]{8})", os.path.basename(p))
        jobs.append(prepare(p, int(m.group(1), 16), a.flags))
    if a.j > 1 and len(jobs) > 1:
        import multiprocessing as mp
        with mp.Pool(min(a.j, len(jobs))) as pool:
            res = pool.map(_work, [(j, a.trials) for j in jobs], chunksize=1)
    else:
        res = [check(j, a.trials) for j in jobs]
    lines = []
    for r in res:
        line = "%08X %-6s cover %3d%%  %s" % (r["func"], r["status"], round(100 * r["cover"]), r["msg"])
        lines.append(line)
        print(line)
    counts = {}
    for r in res:
        counts[r["status"]] = counts.get(r["status"], 0) + 1
    summary = "  ".join("%s %d" % (k, v) for k, v in sorted(counts.items()))
    print(summary)
    if a.save:
        out = os.path.join(ROOT, "port", "drafts", "EQUIV.txt")
        with open(out, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("# tools/equiv.py --pins --save: pinned drafts vs the original code (see the tool's help)\n")
            fh.write("\n".join(lines) + "\n" + summary + "\n")
    sys.exit(1 if any(r["status"] in ("DIFF", "ERROR") for r in res) else 0)


if __name__ == "__main__":
    main()
