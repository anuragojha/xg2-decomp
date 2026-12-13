"""audit.py: bookkeeping sanity checks over the function indexes and src/.
 1. fake functions: index entries that are tiny, contain .word / impossible opcodes, or have no jr $ra
 2. split problems: entries whose code falls through into the next entry (no jr ra / j before the end),
    and entries with a second `addiu sp, sp, -N` prologue in the middle (two functions glued)
 3. src/ files whose address is not in any index, or that are present twice
 4. matched-count summary"""
import collections, glob, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
BLOCKS = ["funcs", "overlay_0", "overlay_1", "overlay_2"]
LO, HI = 0x8004D138, 0x80074E00
idx = {}
for b in BLOCKS:
    for l in open(f"asm/{b}/index.tsv").readlines()[1:]:
        p = l.split()
        a = int(p[0], 16)
        if b == "funcs" and not (LO <= a < HI):
            continue
        idx["%08X" % a] = (b, int(p[1]))

def body(b, a):
    for f in (f"asm/{b}/{a}.s", f"asm/{b}/func_{a}.s"):
        if os.path.exists(f):
            return [l.strip() for l in open(f, errors="ignore") if l.strip() and not l.strip().startswith((".", "func_", "glabel"))]
    return None

src = collections.defaultdict(list)
for f in glob.glob("src/**/*.c", recursive=True):
    b = os.path.basename(f)[:8]
    if re.fullmatch(r"[0-9A-F]{8}", b):
        src[b].append(f)
    for m in re.findall(r"\bfunc_([0-9A-F]{8})\s*\([^;{)]*\)\s*\{", open(f, encoding="utf-8", errors="ignore").read()):
        if f not in src[m]:
            src[m].append(f)

fake, fall, glued, noasm = [], [], [], []
BAD = re.compile(r"^(\.word|tge|tgeu|teq|tne|tlt|daddi|daddiu|ldl|ldr|sdl|sdr|lwu|ld |sd |dsll|dsra|dsrl|syscall|break)")
for a, (b, size) in sorted(idx.items()):
    ins = body(b, a)
    if ins is None:
        noasm.append(a); continue
    ins = [i for i in ins if not i.endswith(":")]
    bad = [i for i in ins if BAD.match(i)]
    has_ret = any(re.match(r"^jr \$ra", i) for i in ins)
    if size <= 8 or (bad and len(bad) * 4 >= len(ins)) or (len(ins) <= 2 and not has_ret):
        fake.append((a, b, size, ins[:2])); continue
    # last control transfer must be in the last two insns (jr/j + delay slot)
    tail = ins[-2:] if len(ins) >= 2 else ins
    if not any(re.match(r"^(jr|j |b |beq \$zero, \$zero)", t) for t in tail):
        fall.append((a, b, size, ins[-2:]))
    pro = [k for k, i in enumerate(ins) if re.match(r"^addiu \$sp, \$sp, -\d+", i)]
    if len(pro) > 1:
        glued.append((a, b, size, len(pro)))

print("== 1. fake / non-code entries:", len(fake))
for a, b, s, i in fake:
    print("  ", a, b, s, " | ".join(i), " [matched]" if a in src else "")
print("== 2a. entries that fall through (no return/jump at the end):", len(fall))
for a, b, s, i in fall:
    print("  ", a, b, s, " | ".join(i), " [matched]" if a in src else "")
print("== 2b. entries with more than one stack-frame prologue (possibly glued):", len(glued))
for a, b, s, n in glued:
    print("  ", a, b, s, n, " [matched]" if a in src else "")
print("== 3. src files not in any index:", [a for a in src if a not in idx and not a.startswith("800")][:20],
      len([a for a in src if a not in idx]))
dups = {a: fs for a, fs in src.items() if len(set(fs)) > 1}
print("== 3b. defined in more than one src file:", len(dups))
for a, fs in list(dups.items())[:20]:
    print("  ", a, sorted(set(fs)))
real = [a for a in idx if a not in {x[0] for x in fake}]
m = [a for a in real if a in src]
print("== 4. real functions %d, matched %d (%.1f%%)" % (len(real), len(m), 100 * len(m) / len(real)))
