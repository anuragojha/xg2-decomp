"""fix_nested.py: mark the local pointers whose address goes where a P32 slot is expected (docs/PORT_64BIT.md).

tools/warn64.py lists "nested" mixes: `T **` passed where `T *P32 *` is expected. When the argument is the
address of a local pointer (`&gfx`) or a local array of pointers (`E *list[24]`), that local becomes P32 too
(a 4-byte local pointer: the function writes 4 bytes into it). Anything else (parameters, other directions)
is listed for a person.
usage: py tools/fix_nested.py [--dry]        (reads port/build64/warn64.txt)
"""
import os, re, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    dry = "--dry" in sys.argv
    todo = defaultdict(set)
    manual = []
    for l in open(os.path.join(ROOT, "port", "build64", "warn64.txt")):
        m = re.match(r"(.*?)\((\d+),(\d+)\): nested: passing '[^']*(\*\*|\*\[\d+\])' (\(aka '[^']*'\) )?to parameter of type '[^']*__ptr32", l)
        if not m:
            if "nested" in l:
                manual.append(l.strip())
            continue
        path, line, col = os.path.join(ROOT, m.group(1)), int(m.group(2)), int(m.group(3))
        src = open(path, encoding="utf-8", newline="").read().split("\n")
        a = re.match(r"\s*&?\s*([A-Za-z_]\w*)\s*[,)]", src[line - 1][col - 1:])
        if not a:
            manual.append(l.strip())
            continue
        todo[path].add((line, col, a.group(1)))
    for path, items in sorted(todo.items()):
        s = open(path, encoding="utf-8", newline="").read()
        lines = s.split("\n")
        offs = [0]
        for x in lines:
            offs.append(offs[-1] + len(x) + 1)
        edits = set()
        for line, col, name in sorted(items):
            upto = s[:offs[line - 1] + col - 1]
            decl = None
            for d in re.finditer(r"(\*)(\s*)%s\s*(\[[^\]]*\]\s*)?[;,=]" % re.escape(name), upto):
                decl = d
            if not decl:
                manual.append("%s:%d: no local declaration of %s found" % (os.path.relpath(path, ROOT), line, name))
                continue
            edits.add(decl.start(1))
        for p in sorted(edits, reverse=True):
            s = s[:p + 1] + "P32 " + s[p + 1:].lstrip(" ")
        print("%s: %d locals marked" % (os.path.relpath(path, ROOT), len(edits)))
        if not dry:
            open(path, "w", encoding="utf-8", newline="").write(s)
    for x in manual:
        print("manual: " + x)


if __name__ == "__main__":
    main()
