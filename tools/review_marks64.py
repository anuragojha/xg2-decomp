"""review_marks64.py: record pins changed only by the 64-bit marks (docs/PORT_64BIT.md).

The 64-bit marks (include/common.h: P32, PC_FN, PC_LNUM, PC_PARAM_AS, PC_DECL_AS, PC_ARG_AS, PC_STDARG ...) are
nothing in the 32-bit PC build, and drafts are PC-only. A pin passes if the old and new text, parsed as the 32-bit
PC build compiles them (clang, the same forced includes and defines as port/CMakeLists.txt), give the same syntax
tree, parentheses aside. PC_ADDR(x) is a (u32) cast there, the same value: it is read as (x). This still
runs tools/equiv.py on each (in parallel) and records the result in port/drafts/REVIEWS.txt as tools/port_pin.py
promote does. A pin with any other change is refused: it needs a real review.
usage: py tools/review_marks64.py [REV]      pins changed since REV (default HEAD)
"""
import datetime, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
os.chdir(ROOT)
import port_pin  # noqa: E402
import abi64_ast  # noqa: E402

NOTE = "64-bit build marks only (include/common.h: nothing on the N64; the 32-bit PC build's code unchanged)"
AST_ARGS = ["--target=i686-pc-windows-msvc", "-fms-extensions", "-fms-compatibility", "-funsigned-char",
            "-DTARGET_PC=1", "-DAVOID_UB=1", "-fsyntax-only", "-w", "-Wno-everything", "-Xclang", "-ast-dump=json",
            "-include", os.path.join(ROOT, "port", "include", "pc_compat.h"),
            "-include", os.path.join(ROOT, "include", "common.h"), "-I" + os.path.join(ROOT, "include")]
# PC_ADDR(n) is ((u32)(n)) in the 32-bit build: the same value. Read as (n) here, so it adds parentheses only
PRELUDE = "#undef PC_ADDR\n#define PC_ADDR(n) (n)\n"
IGNORE = {"id", "loc", "range", "parentDeclContextId", "previousDecl"}
ADDRESS = re.compile(r"0x[0-9a-f]{6,}$")  # clang's node addresses (typeAliasDeclId ...): different every run


def norm(n):
    """an AST node without ids and source positions, parentheses dropped (they only group: the tree has the order)"""
    if isinstance(n, list):
        return [norm(x) for x in n]
    if not isinstance(n, dict):
        return n
    while n.get("kind") == "ParenExpr" and n.get("inner"):
        n = n["inner"][0]
    return {k: norm(v) for k, v in n.items() if k not in IGNORE and not (isinstance(v, str) and ADDRESS.match(v))}


def pc32_code(text, rel):
    """the draft as the 32-bit PC build compiles it: its syntax tree (headers included), normalised"""
    r = subprocess.run([abi64_ast.CLANG] + AST_ARGS + ["-I" + os.path.join(ROOT, os.path.dirname(rel)), "-x", "c", "-"],
                       input=PRELUDE + text, capture_output=True, text=True, encoding="utf-8")
    return None if r.returncode else norm(json.loads(r.stdout))


def unchanged(old, new, rel):
    a, b = pc32_code(old, rel), pc32_code(new, rel)
    return a is not None and a == b


def main():
    rev = sys.argv[1] if len(sys.argv) > 1 else "HEAD"
    rels = subprocess.run([port_pin.GIT, "diff", "--name-only", rev, "--", "port/drafts"], capture_output=True,
                          text=True).stdout.split()
    rels = [r for r in rels if r.endswith(".c")]
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) - 2)) as ex:
        same = list(ex.map(lambda r: unchanged(port_pin.git_show(rev, r) or "", port_pin.read(r), r), rels))
    todo = [r for r, s in zip(rels, same) if s]
    refused = [r for r, s in zip(rels, same) if not s]
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) - 2)) as ex:
        res = list(ex.map(lambda r: port_pin.equiv_status(r), todo))
    with open(port_pin.REVIEWS, "a", encoding="utf-8", newline="\n") as fh:
        for rel, st in zip(todo, res):
            addr = os.path.basename(rel)[:8].upper()
            fh.write("%s %s %s %s %s\n" % (datetime.date.today().isoformat(), addr,
                                         port_pin.content_hash(port_pin.read(rel)), st, NOTE))
    bad = [(r, s) for r, s in zip(todo, res) if s not in ("SAME", "SAME~")]
    print("review_marks64: %d recorded, %d not SAME, %d refused (more than the marks changed)" % (len(todo), len(bad), len(refused)))
    for r, s in bad:
        print("  not SAME: %s %s" % (r, s))
    for r in refused:
        print("  refused: " + r)


if __name__ == "__main__":
    main()
