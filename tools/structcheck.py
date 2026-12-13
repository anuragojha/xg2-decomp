"""structcheck.py [FILE...]: per global struct symbol (extern T D_X...), compare the type a draft gives each USED
offset-named field (fXXX) with the type matched src/ files give the same field of the same global. Matched code
is the reference (it compiled byte-identical while using that field). A disagreement is usually a wrong field
type in the draft (80052F5C had racer f2DC as s32; every matched user has f32).
Default: every draft that docs/skip_pending.txt points at."""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = {"f32": "f32", "float": "f32", "f64": "f64", "double": "f64", "s32": "i32", "u32": "i32", "int": "i32",
        "s16": "s16", "u16": "u16", "short": "s16", "s8": "s8", "u8": "u8", "char": "s8"}


def strip(s):
    s = re.sub(r"/\*.*?\*/|//[^\n]*", "", s, flags=re.S)
    return re.sub(r"(?m)^\s*#.*$", "", s)


def structs(s):
    """typedef name -> {field: type}"""
    out = {}
    for m in re.finditer(r"typedef\s+struct\s*\w*\s*\{", s):
        i, d = m.end(), 1
        while i < len(s) and d:
            d += {"{": 1, "}": -1}.get(s[i], 0)
            i += 1
        body = s[m.end():i - 1]
        nm = re.match(r"\s*(\w+)\s*;", s[i:])
        if not nm:
            continue
        body = re.sub(r"\{[^{}]*\}", "", body)  # nested unions/structs: skip their members
        fields = {}
        for decl in body.split(";"):
            dm = re.match(r"\s*(?:unsigned\s+|signed\s+)?(\w+)\s+(.+)$", decl.strip())
            if not dm:
                continue
            ty = dm.group(1)
            for part in dm.group(2).split(","):
                pm = re.match(r"\s*(\**)\s*(\w+)\s*(\[.*\])?\s*$", part)
                if pm and re.fullmatch(r"f[0-9A-Fa-f]{1,4}", pm.group(2)):
                    fields[pm.group(2).lower()] = ("ptr" if pm.group(1) else BASE.get(ty, ty)) + ("[]" if pm.group(3) else "")
        out[nm.group(1)] = fields
    return out


def globals_(s, sts):
    """global symbol -> {field: type} for globals declared with a local struct typedef"""
    out = {}
    for m in re.finditer(r"extern\s+(\w+)\s+([^;]+);", s):
        if m.group(1) not in sts:
            continue
        for part in m.group(2).split(","):
            g = re.match(r"\s*\**\s*(D_[0-9A-F]{8})", part)
            if g:
                out[g.group(1)] = sts[m.group(1)]
    return out


def used(s, sym, field):
    return re.search(r"%s\b[^;]{0,60}?(?:\.|->)%s\b" % (sym, field), s, re.I) is not None


ref = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
for f in glob.glob(os.path.join(ROOT, "src", "*", "*.c")):
    s = strip(open(f, encoding="utf-8", errors="replace").read())
    for g, flds in globals_(s, structs(s)).items():
        for fld, ty in flds.items():
            if used(s, g, fld):
                ref[g][fld][ty] += 1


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


files = [os.path.abspath(x) for x in sys.argv[1:]] or drafts()
n = 0
for f in files:
    s = strip(open(f, encoding="utf-8", errors="replace").read())
    for g, flds in globals_(s, structs(s)).items():
        for fld, ty in sorted(flds.items()):
            if not used(s, g, fld) or fld not in ref.get(g, {}):
                continue
            want = ref[g][fld]
            if ty not in want:
                n += 1
                print("%s: %s.%s is %s, matched src uses %s" % (os.path.relpath(f, ROOT), g, fld, ty, dict(want)))
print("%d field type disagreements" % n)
