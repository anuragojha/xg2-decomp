"""uninit.py: game code that reads a local variable before anything has set it.

The N64 (IDO) gave such a variable whatever its register or stack slot last held, and the game was built around
that. On PC each compiler gives its own leftovers, so the builds can play differently; worse, clang treats a read
of an unset value as impossible and deletes the code that depends on it (8009DF20: a loop testing an unset
pointer was dropped, and the title screen's effects were never made). Each place gets a definite value on PC with
PC_DEFINED (include/common.h): the value the N64 had where it matters, else any (with the ROM still identical).

This has clang parse every game C file as the N64 sees its data (i686) with its uninitialised-variable checks on.
usage: py tools/uninit.py [FILE ...]     writes port/build64/uninit.txt; exit 1 if any are listed
"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout64 as L  # noqa: E402
import abi64_ast as A  # noqa: E402

# places checked by hand where clang's flow check can't see that the value is always set first: (file, variable)
REVIEWED = {
    ("8004F4AC.c", "sgn"): "axis is always 0, 1 or 2, and every case sets sgn",
    ("80072550.c", "used"): "read only while f168 is still set, which means func_8008B708 has set it",
    ("800FABA4.c", "d1"): "leaf",
    ("800FABA4.c", "d2"): "leaf",
    ("800FABA4.c", "nm"): "leaf",
    ("800FABA4.c", "v0"): "leaf",
    ("800FBACC.c", "d1"): "leaf",
    ("800FBACC.c", "d2"): "leaf",
    ("800FBACC.c", "nm"): "leaf",
    ("800FBACC.c", "v0"): "leaf",
    ("800FC808.c", "d1"): "leaf",
    ("800FC808.c", "d2"): "leaf",
    ("800FC808.c", "nm"): "leaf",
    ("800FC808.c", "v0"): "leaf",
    ("800FD140.c", "d1"): "leaf",
    ("800FD140.c", "d2"): "leaf",
}
REASONS = {
    "leaf": "used only when leaf is 0, and then the loop's one pass (count 1) always sets it",
}

FLAGS = ["--target=i686-pc-windows-msvc", "-fms-extensions", "-fms-compatibility", "-ferror-limit=0",
         "-Wno-everything", "-Wuninitialized", "-Wsometimes-uninitialized", "-Wconditional-uninitialized",
         "-funsigned-char", "-DTARGET_PC=1", "-DAVOID_UB=1", "-fsyntax-only", "-fno-color-diagnostics",
         "-include", os.path.join(L.ROOT, "port", "include", "pc_compat.h"),
         "-include", os.path.join(L.ROOT, "include", "common.h"), "-I" + os.path.join(L.ROOT, "include")]
WARN = re.compile(r"^(.*?):(\d+):(\d+): warning: (.*?) \[-W([\w-]+)\]$")


def scan(path):
    r = subprocess.run([A.CLANG] + FLAGS + [path], capture_output=True, text=True, encoding="utf-8",
                       errors="replace")
    out = []
    for line in r.stderr.splitlines():
        m = WARN.match(line)
        if m and "uninitialized" in m.group(5):
            v = re.search(r"'(\w+)'", m.group(4))
            why = REVIEWED.get((os.path.basename(m.group(1)), v.group(1) if v else ""))
            out.append((why is not None, "%s:%s: %s%s" % (os.path.relpath(m.group(1), L.ROOT), m.group(2),
                        m.group(4), " [checked: %s]" % REASONS.get(why, why) if why else "")))
    return out


def main():
    if not os.path.exists(A.CLANG):
        print("uninit: needs clang (Visual Studio Installer: C++ Clang Compiler for Windows)")
        return 2
    files = [os.path.abspath(f) for f in sys.argv[1:]] or L.game_files()
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as ex:
        found = sorted(set(w for ws in ex.map(scan, files) for w in ws))
    new = [t for ok, t in found if not ok]
    checked = [t for ok, t in found if ok]
    path = os.path.join(L.ROOT, "port", "build64", "uninit.txt")
    with open(path, "w") as o:
        o.write("\n".join(new + checked) + "\n")
    print("\n".join(new))
    print("uninit: %d files, %d reads of an unset local, %d checked by hand (%s)" % (
        len(files), len(new), len(checked), os.path.relpath(path, L.ROOT)))
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
