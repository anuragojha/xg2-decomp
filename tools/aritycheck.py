"""aritycheck.py [FILE...]: compare the argument count of every func_XXXXXXXX call in the drafts with how matched
src/ code calls (or defines) the same function. A draft calling with a different count usually has a wrong
prototype guessed by m2c from live argument registers (8004DC24 passed four invented values to
osWritebackDCacheAll(void)). Default: every draft that docs/skip_pending.txt points at."""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def strip(s):
    s = re.sub(r"/\*.*?\*/|//[^\n]*", "", s, flags=re.S)
    return re.sub(r"(?m)^\s*#.*$", "", s)


def calls(s):
    """(name, argc) for every call 'func_X(...)' that is not a declaration/definition."""
    out = []
    for m in re.finditer(r"\b(func_[0-9A-F]{8})\s*\(", s):
        pre = s[max(0, m.start() - 40):m.start()]
        if re.search(r"(?:\b(?:void|s8|u8|s16|u16|s32|u32|f32|f64|int|char|short|long)\b[\s\*]*|\*\s*)$", pre):
            continue  # declaration / definition / function pointer type
        i, d, args, cur = m.end(), 1, 0, ""
        while i < len(s) and d:
            ch = s[i]
            if ch in "([{":
                d += 1
            elif ch in ")]}":
                d -= 1
            elif ch == "," and d == 1:
                args += 1
            if d:
                cur += ch
            i += 1
        out.append((m.group(1), 0 if not cur.strip() else args + 1))
    return out


def defs(s):
    out = {}
    for m in re.finditer(r"\b(func_[0-9A-F]{8})\s*\(([^()]*)\)\s*\{", s):
        p = m.group(2).strip()
        out[m.group(1)] = 0 if p in ("", "void") else p.count(",") + 1
    return out


ref = collections.defaultdict(collections.Counter)
known_def = {}
for f in glob.glob(os.path.join(ROOT, "src", "*", "*.c")):
    s = strip(open(f, encoding="utf-8", errors="replace").read())
    for n, c in calls(s):
        ref[n][c] += 1
    known_def.update(defs(s))


def drafts():
    out = []
    for l in open(os.path.join(ROOT, "docs", "skip_pending.txt"), encoding="utf-8"):
        if not re.match(r"[0-9A-F]{8}\b", l):
            continue
        for rel in re.findall(r"build/(\S+?\.c)\b", l):
            p = os.path.join(ROOT, "build", rel)
            if os.path.exists(p) and p not in out:
                out.append(p)
    return out


if sys.argv[1:] == ["--src"]:
    # matched code: a byte-identical call can still pass too FEW args if the values happen to sit in $a0-$a3
    # already (works on N64 by accident, breaks a native PC build) - audit those too
    files = sorted(glob.glob(os.path.join(ROOT, "src", "*", "*.c")))
else:
    files = [os.path.abspath(x) for x in sys.argv[1:]] or drafts()
n = 0
for f in files:
    s = strip(open(f, encoding="utf-8", errors="replace").read())
    seen = set()
    for name, c in calls(s):
        want = known_def.get(name)
        src = "definition"
        if want is None and ref[name]:
            want, cnt = ref[name].most_common(1)[0]
            src = "src calls x%d" % cnt
        if want is not None and c != want and (name, c) not in seen:
            seen.add((name, c))
            print("%s: %s(%d args) but %s has %d" % (os.path.relpath(f, ROOT), name, c, src, want))
            n += 1
print("%d arity mismatches" % n)
