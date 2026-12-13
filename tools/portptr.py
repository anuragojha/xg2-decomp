"""portptr.py: port code that reads a pointer the game keeps in memory as a full-size (8-byte) pointer.

The game keeps its pointers in 4-byte slots, also in the 64-bit build (P32, docs/PORT_64BIT.md). The game C is
marked and checked by the compiler; the port's own code (port/src, the libultraship patch) reaches the game's
memory through casts, and a cast to a plain pointer-to-pointer reads 8 bytes there: the pointer plus whatever
follows it. romdata.cpp's xg2_is_native16 did, so no HUD palette was recognised and the speed and shield bars were
drawn in scrambled colours (2026-12-09). The 32-bit build read 4 bytes either way, so nothing showed there.
Listed:
  - a dereference of a cast to a pointer to a pointer whose inner pointer is not P32: *(T**)p, *(T* const*)p,
    reinterpret_cast<T**>(p)[i], ...
  - a game global (D_xxxxxxxx) declared with a pointer type that is not P32
Each listed place is fixed (P32 on the inner pointer: *(T* P32*)p), or listed in REVIEWED with the reason it is not
the game's memory.
usage: py tools/portptr.py      exit 1 if any are listed
"""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# (file name, the line's code, stripped) -> why it is not a pointer in the game's memory
REVIEWED = {
    ("ultra.cpp", "*(void**)((uint8_t*)tib + 0x1478) = base;"):
        "Windows' own thread block (TEB64 DeallocationStack): native 8-byte pointers",
}

PTR = r"(?:const\s+)?[\w:]+(?:\s+const)?\s*\*(?P<inner>[^*()<>;]*?)\*\s*(?:const\s*)?"
DEREF_CAST = re.compile(r"\*\s*\(\s*" + PTR + r"\)")          # *(T* ... *)expr
REINTERPRET = re.compile(r"reinterpret_cast<\s*" + PTR + r">")  # reinterpret_cast<T* ... *>(expr)
GLOBAL = re.compile(r"\bextern\b[^;(]*?\*(?P<inner>[^*;,]*?)\bD_[0-9A-Fa-f]{8}")


def code_lines(path):
    """(line number, code without comments) of a C/C++ file, or of the added lines of a patch"""
    text = open(path, encoding="utf-8", errors="replace").read()
    patch = path.endswith(".patch")
    out, in_block = [], False
    for n, line in enumerate(text.splitlines(), 1):
        if patch:
            if not line.startswith("+") or line.startswith("+++"):
                continue
            line = line[1:]
        s, i, res = line, 0, []
        while i < len(s):
            if in_block:
                j = s.find("*/", i)
                if j < 0:
                    i = len(s)
                    break
                in_block, i = False, j + 2
            elif s.startswith("/*", i):
                in_block, i = True, i + 2
            elif s.startswith("//", i):
                break
            else:
                res.append(s[i])
                i += 1
        out.append((n, "".join(res)))
    return out


def scan(path):
    found = []
    for n, code in code_lines(path):
        code = re.sub(r'"(\\.|[^"\\])*"', '""', code)
        for rx, what in ((DEREF_CAST, "a pointer read through a cast to T**"),
                         (REINTERPRET, "a pointer read through reinterpret_cast<T**>"),
                         (GLOBAL, "a game global declared as a full-size pointer")):
            for m in rx.finditer(code):
                if "P32" in m.group("inner"):
                    continue
                if rx is DEREF_CAST and m.start() > 0 and re.search(r"[\w)\]]\s*$", code[:m.start()]):
                    continue  # a multiplication by a cast value, not a dereference
                found.append((n, what, code.strip()))
    return found


def main():
    files = sorted(glob.glob(os.path.join(ROOT, "port", "src", "*.c")) + glob.glob(os.path.join(ROOT, "port", "src", "*.cpp"))
                   + glob.glob(os.path.join(ROOT, "port", "src", "*.h")) + glob.glob(os.path.join(ROOT, "port", "patches", "*.patch")))
    listed, checked = [], 0
    for f in files:
        for n, what, code in scan(f):
            if (os.path.basename(f), code) in REVIEWED:
                checked += 1
                continue
            listed.append("%s:%d: %s: %s" % (os.path.relpath(f, ROOT), n, what, code))
    for l in listed:
        print(l)
    print("portptr: %d files, %d places, %d checked by hand" % (len(files), len(listed), checked))
    return 1 if listed else 0


if __name__ == "__main__":
    sys.exit(main())
