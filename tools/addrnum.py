"""addrnum.py: game code that uses a memory address as a number.

On the N64 every object has a fixed address, and the game sometimes computes with it: 80147910 takes
`(s32)o & 0xFFFF` as an animation phase, so each object of a kind moves out of step with the others. A PC build
puts the object somewhere else, a different place in each build, so the phase (and the object's position) differs
from the N64 and between the PC builds. The fix: the N64 address, PC_N64ADDR(p) (include/common.h; on the N64 it
is the plain (s32) cast, so the ROM is unchanged).
Listed: an address turned into a number (a cast from a pointer to an integer) and then
  - masked, shifted, multiplied, divided or taken modulo (`&`, `|`, `^`, `>>`, `<<`, `*`, `/`, `%`),
  - turned into a float,
  - compared with a number other than 0 (N64 addresses mean nothing on PC), or
  - used as the value of a switch,
unless the result becomes an address again (rounding an address up: the same on PC, whose memory keeps each N64
address's place within a 4 KB page), or the other operand is an address too (their distance: the same on PC).
Each listed place is compared with the N64 code and fixed, or listed in REVIEWED with the reason it can't matter.
usage: py tools/addrnum.py [FILE ...]     writes port/build64/addrnum.txt; exit 1 if any are listed
"""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout64 as L  # noqa: E402
import abi64_ast as A  # noqa: E402

# (file name, the listed line's text after the file name) -> why it can't matter
TWO = "compares two addresses (the other one kept as a number: %s)"
ITEM = "for this message the parameter holds a menu item's number, not an address"
TAG = ("a flag in bit 31 of a stored address, set again before the address is used: every address the game uses "
       "has bit 31 set on PC too (docs/PORT_64BIT.md rule 7)")
REVIEWED = {
    ("800503F8.c", "an address used as a number (&)"): TAG,
    ("800503F8.c", "an address used as a number (|)"): TAG,
    ("8004D3A8.c", "an address used as a number (&)"):
        "rounds the heap's start up to 16 bytes: PC memory keeps each N64 address's place within a 4 KB page "
        "(port/gen_data.py pads each segment's start), so the same bytes are skipped",
    ("800619B0.c", "an address used as a number (&)"): "picks word or byte copying: both copy the same bytes",
    ("8004D434.c", "an address compared with a number"): TWO % "the heap's next free byte",
    ("8004D808.c", "an address compared with a number"): TWO % "the heap's next free byte",
    ("800C5C9C.c", "an address compared with a number"): TWO % "func_80062278's result",
    ("80062B0C.c", "an address compared with a number"): TWO % "func_800621C0's result",
    ("80062D98.c", "an address compared with a number"): TWO % "the parameter a0",
    ("800705F0.c", "an address compared with a number"): TWO % "func_80062278's result",
    ("800CA014.c", "an address compared with a number"): ITEM,
    ("800D479C.c", "an address as a switch value"): ITEM,
}

BASE = ["--target=i686-pc-windows-msvc", "-fms-extensions", "-fms-compatibility", "-ferror-limit=0",
        "-funsigned-char", "-DTARGET_PC=1", "-DAVOID_UB=1", "-fsyntax-only", "-fno-color-diagnostics", "-w",
        "-include", os.path.join(L.ROOT, "port", "include", "pc_compat.h"),
        "-include", os.path.join(L.ROOT, "include", "common.h"), "-I" + os.path.join(L.ROOT, "include")]
STATIC_FN = re.compile(r"^static\b[^;{=]*?\b(\w+)\s*\(", re.M)
THROUGH = {"ParenExpr"}
INT_CASTS = {"IntegralCast", "NoOp"}
NUMBER_OPS = {"&", "|", "^", "%", "/", "*", "<<", ">>", "&=", "|=", "^=", "%=", "/=", "*=", "<<=", ">>="}
ARITH = NUMBER_OPS | {"+", "-", "+=", "-="}
COMPARE = {"<", ">", "<=", ">=", "==", "!="}


def objects(text):
    dec, i = json.JSONDecoder(), 0
    while True:
        j = text.find("{", i)
        if j < 0:
            return
        try:
            obj, i = dec.raw_decode(text, j)
        except ValueError:
            i = j + 1
            continue
        yield obj


def is_cast(n, kinds):
    return n.get("kind") in ("ImplicitCastExpr", "CStyleCastExpr") and n.get("castKind") in kinds


def from_address(n):
    """1 if the expression's value is an address made a number (through casts and parentheses)"""
    while n.get("kind") in THROUGH or is_cast(n, INT_CASTS):
        if not n.get("inner"):
            return False
        n = n["inner"][0]
    return is_cast(n, {"PointerToIntegral"})


def literal(n):
    """the value of an integer literal (through casts, parentheses and unary minus), else None"""
    neg = False
    while True:
        k = n.get("kind")
        if k in THROUGH or k in ("ImplicitCastExpr", "CStyleCastExpr"):
            n = n["inner"][0]
        elif k == "UnaryOperator" and n.get("opcode") == "-":
            neg, n = not neg, n["inner"][0]
        else:
            break
    if n.get("kind") == "IntegerLiteral":
        v = int(n.get("value", "0"))
        return -v if neg else v
    return None


class Walk(A.Walker):
    def __init__(self, path):
        super().__init__(path)
        self.found = []
        self.up = []   # the ancestors of the node being visited

    def judge(self, n):
        """n is a pointer-to-integer cast: how its value is used"""
        chain = self.up[::-1]   # nearest ancestor first
        child, i = n, 0
        while i < len(chain) and (chain[i].get("kind") in THROUGH or is_cast(chain[i], INT_CASTS)):
            child, i = chain[i], i + 1
        if i == len(chain):
            return None
        top = chain[i]
        k, op = top.get("kind"), top.get("opcode", "")
        if is_cast(top, {"IntegralToFloating"}):
            return "an address made a float"
        if k == "SwitchStmt" and top.get("inner") and top["inner"][0] is child:
            return "an address as a switch value"
        if k in ("BinaryOperator", "CompoundAssignOperator"):
            parts = top.get("inner", [])
            other = parts[1] if len(parts) == 2 and parts[0] is child else parts[0] if len(parts) == 2 else None
            if other is not None and from_address(other):
                return None   # two addresses: their distance or order
            if op in COMPARE:
                v = literal(other) if other is not None else None
                return None if v == 0 else "an address compared with a number"
            if op in ARITH:
                # the result: back to an address (fine), or on to a number
                j, last = i, top
                while j + 1 < len(chain):
                    a = chain[j + 1]
                    if a.get("kind") in THROUGH or is_cast(a, INT_CASTS):
                        j, last = j + 1, a
                        continue
                    if a.get("kind") in ("BinaryOperator", "CompoundAssignOperator") and a.get("opcode") in ARITH:
                        j, last = j + 1, a
                        continue
                    if is_cast(a, {"IntegralToPointer"}):
                        return None
                    if is_cast(a, {"IntegralToFloating"}):
                        return "an address made a float"
                    break
                if op in NUMBER_OPS:
                    return "an address used as a number (%s)" % op
        return None

    def visit(self, n, parent=None):
        if not isinstance(n, dict):
            return
        self.loc(n.get("loc"))
        r = n.get("range")
        if isinstance(r, dict):
            self.loc(r.get("begin"))
        if is_cast(n, {"PointerToIntegral"}):
            why = self.judge(n)
            if why:
                self.found.append("%s: %s" % (self.where(), why))
        self.up.append(n)
        for c in n.get("inner", []):
            self.visit(c, n.get("kind"))
        self.up.pop()
        if isinstance(r, dict):
            self.loc(r.get("end"))


def clang(args):
    return subprocess.run([A.CLANG] + BASE + args, capture_output=True, text=True, encoding="utf-8",
                          errors="replace")


def scan(path):
    statics = {s for s in STATIC_FN.findall(open(path, encoding="utf-8", errors="replace").read())
               if not A.FN.match(s)}
    w = Walk(path)
    for flt in sorted(statics) + ["func_"]:
        for o in objects(clang(["-Xclang", "-ast-dump=json", "-Xclang", "-ast-dump-filter=" + flt, path]).stdout):
            if o.get("kind") == "FunctionDecl" and (flt == "func_" or o.get("name") == flt):
                w.visit(o)
    return w.found


def reviewed(line):
    f, _, rest = line.partition(": ")
    return REVIEWED.get((os.path.basename(f.split(":")[0]), rest))


def main():
    if not os.path.exists(A.CLANG):
        print("addrnum: needs clang (Visual Studio Installer: C++ Clang Compiler for Windows)")
        return 2
    files = [os.path.abspath(f) for f in sys.argv[1:]] or L.game_files()
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as ex:
        found = sorted(set(x for fs in ex.map(scan, files) for x in fs))
    new = [x for x in found if reviewed(x) is None]
    checked = ["%s [checked: %s]" % (x, reviewed(x)) for x in found if reviewed(x) is not None]
    path = os.path.join(L.ROOT, "port", "build64", "addrnum.txt")
    with open(path, "w") as o:
        o.write("\n".join(new + checked) + "\n")
    print("\n".join(new))
    print("addrnum: %d files, %d places, %d checked by hand (%s)" % (len(files), len(new), len(checked),
                                                                    os.path.relpath(path, L.ROOT)))
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
