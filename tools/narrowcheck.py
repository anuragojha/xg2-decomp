"""narrowcheck.py [FILE...]: flag draft locals declared with a narrow integer type (s8/u8/s16/u16) that are used
in a way that needs more bits: cast to a pointer, masked / or-ed / compared with a constant that does not fit
the type. typeswap.py (greedy type search) can narrow a local because it scores better even when the value is
wider: 8004F4AC had 's16 p' holding a model pointer ('p & 0x80000000', '(u8 *)p + r * 6'). Default: drafts/."""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RANGE = {"s8": (-128, 127), "u8": (0, 255), "s16": (-32768, 32767), "u16": (0, 65535)}
files = sys.argv[1:] or sorted(glob.glob(os.path.join(ROOT, "drafts", "**", "*.c"), recursive=True))
n = 0
for f in files:
    s = open(f, encoding="utf-8", errors="replace").read()
    s = re.sub(r"/\*.*?\*/|//[^\n]*", "", s, flags=re.S)
    for fm in re.finditer(r"\n[A-Za-z_][\w \*]*\b(func_[0-9A-Fa-f]{8}\w*)\s*\([^)]*\)\s*\{", s):
        i = fm.end() - 1
        d, j = 0, i
        while j < len(s):
            d += {"{": 1, "}": -1}.get(s[j], 0)
            if d == 0:
                break
            j += 1
        body = s[i:j]
        for dm in re.finditer(r"(?m)^\s*(s8|u8|s16|u16)\s+([^;()=]+);", body):
            ty = dm.group(1)
            lo, hi = RANGE[ty]
            for name in [x.strip() for x in dm.group(2).split(",")]:
                if not re.fullmatch(r"[A-Za-z_]\w*", name):
                    continue
                v = re.escape(name)
                why = []
                if re.search(r"\(\s*[\w ]+\*\s*\)\s*%s\b" % v, body):
                    why.append("cast to pointer")
                for cm in re.finditer(r"(?<![.>\w])%s\s*(?:[&|^]=?|[<>]=?|[!=]=)\s*(0x[0-9A-Fa-f]+|\d+)\b" % v, body):
                    c = int(cm.group(1), 0)
                    if c > hi * (2 if ty[0] == "s" else 1) + 1 or c < lo:
                        why.append("constant %s" % cm.group(1))
                # plain assignment of a constant that does not fit (800CD200: 's16 k125_7 = 359999')
                for cm in re.finditer(r"(?<![.>\w])%s\s*=(?!=)\s*(-?)(0x[0-9A-Fa-f]+|\d+)\s*;" % v, body):
                    c = int(cm.group(2), 0) * (-1 if cm.group(1) else 1)
                    if c > hi or c < lo:
                        why.append("assigned %s%s" % (cm.group(1), cm.group(2)))
                if why:
                    print("%s: %s: %s %s: %s" % (os.path.relpath(f, ROOT), fm.group(1), ty, name, ", ".join(sorted(set(why)))))
                    n += 1
print("%d suspicious narrow locals" % n)
