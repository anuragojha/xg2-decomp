"""deadvar.py [FILE...]: flag locals in drafts that are written but never read. In a draft that usually means
the C is semantically wrong (800D1454: case 0 stored the icon into 'icon_80' instead of 'icon', so that icon was
never drawn; a permuter/tool hack had kept it because it scored better). Default: every draft in drafts/."""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KW = {"if", "for", "while", "return", "switch", "case", "sizeof", "else", "do", "goto", "break", "continue"}


DECL = re.compile(r"(?m)^\s*(?:register\s+)?(?:const\s+)?(?:unsigned\s+|signed\s+)?(?:struct\s+)?"
                  r"([A-Za-z_]\w*)\s+((?:\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?\s*,\s*)*"
                  r"\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?)\s*;")


def locals_of(body):
    # uninitialised declarations 'type [*]name[, name...];' (initialised ones count as used: skipped)
    out = set()
    for m in DECL.finditer(body):
        if m.group(1) in KW or m.group(1) == "goto":
            continue
        for part in m.group(2).split(","):
            n = re.match(r"\s*\**\s*([A-Za-z_]\w*)", part)
            if n and n.group(1) not in KW:
                out.add(n.group(1))
    return out


def check(path):
    s = open(path, encoding="utf-8", errors="replace").read()
    s = re.sub(r"/\*.*?\*/|//[^\n]*", "", s, flags=re.S)
    hits = []
    for fm in re.finditer(r"\n[A-Za-z_][\w \*]*\b(func_[0-9A-Fa-f]{8}\w*)\s*\(([^)]*)\)\s*\{", s):
        i = fm.end() - 1
        d, j = 0, i
        while j < len(s):
            d += {"{": 1, "}": -1}.get(s[j], 0)
            if d == 0:
                break
            j += 1
        body = s[i:j]
        names = locals_of(body)
        body = DECL.sub(lambda m: m.group(0) if m.group(1) in KW else "", body)
        for v in sorted(names):
            occ = [m for m in re.finditer(r"(?<![.\w>])%s\b" % re.escape(v), body)]
            reads = 0
            writes = 0
            for m in occ:
                after = body[m.end():m.end() + 3]
                before = body[max(0, m.start() - 2):m.start()]
                if re.match(r"\s*=(?!=)", after) and not re.search(r"[&*]\s*$", body[:m.start()]):
                    writes += 1
                elif re.match(r"\s*([-+*/|&^]=|<<=|>>=)", body[m.end():]):
                    writes += 1  # compound update alone is not a real read of the result
                elif re.match(r"\s*(\+\+|--)\s*[;,)]", body[m.end():]) and re.search(r"(^|[;{}])\s*$", body[:m.start()]):
                    writes += 1  # bare 'v++;' statement / for-increment
                elif re.search(r"(^|[;{}])\s*(\+\+|--)\s*$", body[:m.start()]) and re.match(r"\s*[;,)]", body[m.end():]):
                    writes += 1  # bare '++v;'
                else:
                    reads += 1
            if writes > 0 and reads == 0:
                hits.append((fm.group(1), v, writes))
    return hits


files = sys.argv[1:] or sorted(glob.glob(os.path.join(ROOT, "drafts", "**", "*.c"), recursive=True))
n = 0
for f in files:
    for fn, v, w in check(f):
        print("%s: %s: '%s' written %d time(s), never read" % (os.path.relpath(f, ROOT), fn, v, w))
        n += 1
print("%d suspicious locals" % n)
