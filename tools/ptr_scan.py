"""ptr_scan.py: how many pointers the game code keeps in memory (64-bit work, docs/PORT_64BIT.md).

A pointer the game stores in memory (a struct field, a global, an array element) is 4 bytes on the N64. The
64-bit build keeps it at 4 bytes (P32, include/common.h), so the game's data layouts stay the N64's. This counts
the declarations that need it, per kind, so progress on marking them can be tracked:
  struct fields   pointer fields inside struct/union bodies
  fn fields       function-pointer fields (clang before 24 miscompiles calls through these: see the doc)
  globals         extern/global pointer declarations (D_ globals and other file-scope data)
  ptr-to-ptr      locals/params of type T ** (pointing at stored pointers: the inner level needs P32)
usage: py tools/ptr_scan.py [--files]
"""
import glob, os, re, sys
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def strip(s):
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    s = re.sub(r"//[^\n]*", " ", s)
    return re.sub(r'"(\\.|[^"\\])*"', '""', s)


def bodies(s):
    """(start, end) of every struct/union body"""
    out = []
    for m in re.finditer(r"\b(struct|union)\b[^;{}()]*\{", s):
        depth, i = 1, m.end()
        while i < len(s) and depth:
            depth += {"{": 1, "}": -1}.get(s[i], 0)
            i += 1
        out.append((m.end(), i - 1))
    return out


def scan(path):
    s = strip(open(path, encoding="utf-8", errors="replace").read())
    s = re.sub(r"(?m)^\s*#.*$", " ", s)
    c = Counter()
    for a, b in bodies(s):
        body = s[a:b]
        # drop nested bodies so a field counts once
        for st in re.split(r";", body):
            st = st.strip()
            if not st or "{" in st:
                continue
            if re.search(r"\(\s*\*\s*\w+\s*\)\s*\(", st):
                c["fn fields"] += 1
            elif re.search(r"\*\s*\w+\s*(\[|$|,)", st):
                c["struct fields"] += len(re.findall(r"\*+\s*\w+\s*(?:\[[^\]]*\])*\s*(?:,|$)", st))
    top = s
    for a, b in reversed(bodies(s)):
        top = top[:a] + " " * (b - a) + top[b:]
    depth, flat = 0, []
    for ch in top:  # file scope only
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        elif depth == 0:
            flat.append(ch)
    for st in "".join(flat).split(";"):
        if re.search(r"\(\s*\*\s*D_\w+", st) or re.search(r"\*\s*D_[0-9A-Fa-f]{8}\w*", st):
            if "(" not in st.split("D_")[0] or "extern" in st:
                c["globals"] += len(re.findall(r"\*\s*\(?\s*D_[0-9A-Fa-f]{8}", st))
    c["ptr-to-ptr"] += len(re.findall(r"\w+\s*\*\s*\*\s*\w+\s*[;,=)]", s))
    return c


def main():
    files = sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True))
    drafts = {os.path.basename(f) for f in glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))}
    files = [f for f in files if os.path.basename(f) not in drafts]
    files += sorted(glob.glob(os.path.join(ROOT, "port", "drafts", "*.c")))
    total, per = Counter(), []
    for f in files:
        c = scan(f)
        total += c
        per.append((sum(c.values()), os.path.relpath(f, ROOT), c))
    print("%d game C files (matched + pinned drafts)" % len(files))
    for k in ("struct fields", "fn fields", "globals", "ptr-to-ptr"):
        print("  %-14s %5d" % (k, total[k]))
    print("  files with any: %d" % sum(1 for n, _, _ in per if n))
    if "--files" in sys.argv:
        for n, f, c in sorted(per, reverse=True)[:30]:
            print("  %4d %s %s" % (n, f, dict(c)))


if __name__ == "__main__":
    main()
