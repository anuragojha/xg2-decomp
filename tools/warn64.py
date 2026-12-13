"""warn64.py: the 64-bit build's warnings that matter for the game code (docs/PORT_64BIT.md).

Compiles every game C file as the 64-bit PC build does, with the warnings that show
  - a 32-bit signed number turned into an address (C4312 from int/s32, C4047 'T *' from 'int'): in the 64-bit
    build that sign-extends, and the game's addresses are "negative" (0x90000000 up), so it breaks;
  - a 4-byte (P32) and an 8-byte pointer level mixed ('T *P32 *' and 'T **'): one side writes or reads the
    wrong size. MSVC says nothing about these; a second pass runs clang's front end (clang-tidy) for them
    ("nested").
usage: py tools/warn64.py [FILE ...]        writes port/build64/warn64.txt, prints counts
"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout64 as L  # noqa: E402

CODES = ("C4312", "C4047")


def one(env, f):
    fl = [x for x in L.FLAGS if x not in ("/w", "/c")] + ["/W4", "/Zs", "/diagnostics:column"]
    r = subprocess.run([env["XG2_CL"]] + fl + [f], capture_output=True, text=True, env=env)
    return [l.replace(L.ROOT + "\\", "") for l in r.stdout.splitlines() if any(c in l for c in CODES)]


def interesting(l):
    if "C4312" in l:
        return "from 'unsigned" not in l and "from 'u32'" not in l
    if "C4047" in l:  # number -> pointer only (pointer -> number truncates to 4 bytes: fine)
        return re.search(r"'[^']*\*[^']*' differs in levels of indirection from '(int|s32|s16|s8|long|short|char)'", l) is not None
    # other type mismatches (V3 * to f32 *, Gfx ** to G **) are the decomp's own and harmless; MSVC doesn't
    # show the pointer-size ones at all (the clang pass does)
    return False


TIDY = os.path.join(L.VS, "VC", "Tools", "Llvm", "x64", "bin", "clang-tidy.exe")


def nested(f):
    """MSVC converts between 'T **' and 'T *P32 *' silently; clang's front end (in clang-tidy, which comes
    with Visual Studio) reports it in both directions"""
    args = ["--target=x86_64-pc-windows-msvc", "-fms-extensions", "-fms-compatibility", "-ferror-limit=0",
            "-w", "-funsigned-char", "-DTARGET_PC=1", "-DAVOID_UB=1", "-Wno-everything",
            "-include", os.path.join(L.ROOT, "port", "include", "pc_compat.h"),
            "-include", os.path.join(L.ROOT, "include", "common.h"), "-I" + os.path.join(L.ROOT, "include")]
    r = subprocess.run([TIDY, "--checks=-*,bugprone-sizeof-expression", "--quiet", f, "--"] + args,
                       capture_output=True, text=True)
    out = []
    for l in r.stdout.splitlines():
        if "address space of nested pointer" in l:
            l = l.replace(L.ROOT + "\\", "")
            l = re.sub(r"^(.*?):(\d+):(\d+): error: ", r"\1(\2,\3): nested: ", l)
            out.append(l.split(" [clang")[0])
    return out


def main():
    env = L.env_for(64)
    files = [os.path.abspath(f) for f in sys.argv[1:]] or L.game_files()
    out = []
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for res in ex.map(lambda f: one(env, f), files):
            out += [l for l in res if interesting(l)]
        for res in ex.map(nested, files):
            out += res
    out = sorted(set(out))
    os.makedirs(os.path.join(L.ROOT, "port", "build64"), exist_ok=True)
    with open(os.path.join(L.ROOT, "port", "build64", "warn64.txt"), "w") as o:
        o.write("\n".join(out) + "\n")
    counts = {}
    for l in out:
        c = re.search(r"warning (C\d+)|(nested):", l)
        k = (c.group(1) or c.group(2)) if c else "?"
        counts[k] = counts.get(k, 0) + 1
    print("warn64: %d warnings in %d files: %s" % (len(out), len({l.split("(")[0] for l in out}),
                                                  ", ".join("%s %d" % kv for kv in sorted(counts.items()))))
    return 1 if out else 0


if __name__ == "__main__":
    sys.exit(main())
