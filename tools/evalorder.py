"""evalorder.py: game code whose result depends on an order the C language leaves open.

C fixes no order for the operands of most operators or for the arguments of a call. IDO picked one for the N64;
MSVC and clang each pick their own, and where the order changes the result the builds play differently
(80116940: `f(&mm[cnt - k], &mm[cnt++])`: the N64 reads cnt for both before the increment, MSVC increments
first and multiplied the wrong matrix). Two kinds are listed:
  - a variable changed in one part and used or changed in another (clang's -Wunsequenced)
  - calls in two parts evaluated in no fixed order, at least one of which changes something, such as
    f(rand(), rand()) or rand() + rand(): which runs first decides which part gets which random number (or
    which allocation, ...). Whether a function changes anything is worked out from the game C itself: it does if
    it writes anything but its own local variables, or calls a function that does (or one outside the game C).
Each listed place is compared with the N64 code (asm/); where a PC compiler's order differs, the PC builds get the
N64's (#ifdef TARGET_PC), with the ROM still identical.
usage: py tools/evalorder.py [FILE ...]     writes port/build64/evalorder.txt; exit 1 if any are listed
"""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout64 as L  # noqa: E402
import abi64_ast as A  # noqa: E402

# outside the game C, but changing nothing (the port's N64 maths: port/src/ultra.cpp; the C library's).
# XG2_STRAY_VIEW (port/src/assets.cpp, the NV / SV macros): what it returns depends only on the memory it is asked
# about; it writes nothing of the game's, and every call gets a copy of its own (a ring of 16), so two or three
# of them as the arguments of one call come out the same in any order
MATH = {"FUNC_8007B5A8", "FUNC_80079DB8", "SQRTF", "FABSF", "SINF", "COSF", "SQRT", "FABS", "XG2_STRAY_VIEW"}

# places compared with the N64 code where every build already has the N64's order (or it can't matter):
# (file name, the listed line's text after the file name) -> reason
REVIEWED = {
    ("800A9AE8.c", "D_8018D7F0 changed in one part, used in another"):
        "a[1] = a[0] = f(): two different elements; the one value goes to both",
}

BASE = ["--target=i686-pc-windows-msvc", "-fms-extensions", "-fms-compatibility", "-ferror-limit=0",
        "-funsigned-char", "-DTARGET_PC=1", "-DAVOID_UB=1", "-fsyntax-only", "-fno-color-diagnostics",
        "-include", os.path.join(L.ROOT, "port", "include", "pc_compat.h"),
        "-include", os.path.join(L.ROOT, "include", "common.h"), "-I" + os.path.join(L.ROOT, "include")]
WARN = re.compile(r"^(.*?):(\d+):(\d+): warning: (.*?) \[-W([\w-]+)\]$")
STATIC_FN = re.compile(r"^static\b[^;{=]*?\b(\w+)\s*\(", re.M)
SEQUENCED = {"&&", "||", ","}  # operators whose left part is evaluated first (and ?: below)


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


def strip(e):
    while e.get("kind") in ("ParenExpr", "ImplicitCastExpr", "CStyleCastExpr") and e.get("inner"):
        if e.get("castKind") == "ArrayToPointerDecay":
            return e
        e = e["inner"][0]
    return e


def is_write(n):
    """an assignment or ++/--: its target node, else None"""
    k, op = n.get("kind"), n.get("opcode", "")
    if k in ("BinaryOperator", "CompoundAssignOperator") and op.endswith("=") and op not in ("==", "!=", "<=", ">="):
        return n["inner"][0]
    if k == "UnaryOperator" and op in ("++", "--"):
        return n["inner"][0]
    return None


class Walk(A.Walker):
    def __init__(self, path, statics):
        super().__init__(path)
        self.statics = statics  # this file's own static functions
        self.base = os.path.basename(path)
        self.sites = []         # (where, [per part: (callee keys, globals it writes, globals it reads)])
        self.funcs = {}         # key -> [writes outside its locals, callee keys, globals written, globals read]
        self.fn, self.mine, self.static_locals = None, set(), {}

    def key(self, name):
        return "%s:%s" % (self.base, name) if name in self.statics else name.upper()

    def var(self, d):
        """a variable reference: None for this function's own locals, else the global's name"""
        if d.get("kind") != "VarDecl" or d.get("id") in self.mine:
            return None
        if d.get("id") in self.static_locals:
            return self.static_locals[d["id"]]
        return d.get("name")

    def target(self, e):
        """an assignment's target: ("local", None), ("global", name) or ("memory", None) (through a pointer)"""
        e = strip(e)
        k = e.get("kind")
        if k == "DeclRefExpr":
            g = self.var(e.get("referencedDecl", {}))
            return ("global", g) if g else ("local", None)
        if k == "MemberExpr" and not e.get("isArrow"):
            return self.target(e["inner"][0])
        if k == "ArraySubscriptExpr":
            b = e["inner"][0]
            while b.get("kind") == "ParenExpr" and b.get("inner"):
                b = b["inner"][0]
            if b.get("kind") == "ImplicitCastExpr" and b.get("castKind") == "ArrayToPointerDecay":
                return self.target(b["inner"][0])
        return ("memory", None)

    def part(self, n):
        """what one part of an expression does: (calls in it, globals it writes itself, globals it reads itself)"""
        calls, writes, reads, stack = [], set(), set(), [n]
        while stack:
            x = stack.pop()
            if not isinstance(x, dict):
                continue
            if x.get("kind") == "CallExpr" and x.get("inner"):
                name = A.direct_callee(x["inner"][0])
                calls.append(self.key(name) if name else "(pointer)")
            elif x.get("kind") == "DeclRefExpr":
                g = self.var(x.get("referencedDecl", {}))
                if g:
                    reads.add(g)
            t = is_write(x)
            if t is not None:
                kind, g = self.target(t)
                if kind == "global":
                    writes.add(g)
            stack.extend(reversed(x.get("inner", [])))
        return calls, writes, reads

    def visit(self, n, parent=None):
        if not isinstance(n, dict):
            return
        k = n.get("kind")
        if k == "FunctionDecl" and any(c.get("kind") == "CompoundStmt" for c in n.get("inner", [])):
            self.fn = self.key(n.get("name", ""))
            self.funcs[self.fn] = [False, set(), set(), set()]
            self.mine = {c["id"] for c in n.get("inner", []) if c.get("kind") == "ParmVarDecl"}
        elif self.fn:
            f = self.funcs[self.fn]
            if k == "VarDecl" and n.get("storageClass") == "static":
                self.static_locals[n["id"]] = "%s:%s" % (self.fn, n.get("name"))
            elif k == "VarDecl" and n.get("storageClass") != "extern":
                self.mine.add(n["id"])
            elif k == "CallExpr" and n.get("inner"):
                name = A.direct_callee(n["inner"][0])
                f[1].add(self.key(name) if name else "(pointer)")
            elif k == "DeclRefExpr":
                g = self.var(n.get("referencedDecl", {}))
                if g:
                    f[3].add(g)
            t = is_write(n)
            if t is not None:
                kind, g = self.target(t)
                if kind != "local":
                    f[0] = True
                if kind == "global":
                    f[2].add(g)
        parts = None
        if k == "CallExpr" and n.get("inner"):
            parts = n["inner"][1:]
        elif k in ("BinaryOperator", "CompoundAssignOperator") and n.get("opcode") not in SEQUENCED:
            parts = n.get("inner", [])
        elif k == "ArraySubscriptExpr":
            parts = n.get("inner", [])
        if parts and len(parts) >= 2 and self.fn:
            self.loc(n.get("loc"))
            r = n.get("range")
            if isinstance(r, dict):
                self.loc(r.get("begin"))
            info = [self.part(p) for p in parts]
            if sum(1 for c, w, r_ in info if c or w) >= 1 and len([i for i in info if i[0] or i[1] or i[2]]) >= 2:
                self.sites.append((self.where(), info))
        super().visit(n, parent)


def clang(args):
    return subprocess.run([A.CLANG] + BASE + args, capture_output=True, text=True, encoding="utf-8",
                          errors="replace")


def scan(path):
    unseq = []
    for line in clang(["-Wno-everything", "-Wunsequenced", path]).stderr.splitlines():
        m = WARN.match(line)
        if m and m.group(5) == "unsequenced":
            unseq.append("%s:%s: %s" % (os.path.relpath(m.group(1), L.ROOT), m.group(2), m.group(4)))
    statics = {s for s in STATIC_FN.findall(open(path, encoding="utf-8", errors="replace").read())
               if not A.FN.match(s)}
    w = Walk(path, statics)
    for flt in sorted(statics) + ["func_"]:  # (helpers first: a function's own helpers are usually above it)
        for o in objects(clang(["-w", "-Xclang", "-ast-dump=json", "-Xclang", "-ast-dump-filter=" + flt,
                                path]).stdout):
            if o.get("kind") == "FunctionDecl" and (flt == "func_" or o.get("name") == flt):
                w.fn = None
                w.visit(o)
    return unseq, w.sites, w.funcs


def reviewed(line):
    f, _, rest = line.partition(": ")
    return REVIEWED.get((os.path.basename(f.split(":")[0]), rest))


def main():
    if not os.path.exists(A.CLANG):
        print("evalorder: needs clang (Visual Studio Installer: C++ Clang Compiler for Windows)")
        return 2
    files = [os.path.abspath(f) for f in sys.argv[1:]] or L.game_files()
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as ex:
        scans = list(ex.map(scan, files))
    funcs = {}
    for _, _, fs in scans:
        funcs.update(fs)
    # which functions change something (their own writes, or through what they call), and which globals each
    # writes and reads, through what it calls (to a fixed point)
    changes = {f for f, v in funcs.items() if v[0]}
    gw = {f: set(v[2]) for f, v in funcs.items()}
    gr = {f: set(v[3]) for f, v in funcs.items()}
    grew = True
    while grew:
        grew = False
        for f, v in funcs.items():
            for c in v[1]:
                if f not in changes and (c in changes or (c not in funcs and c not in MATH)):
                    changes.add(f)
                    grew = True
                if c in funcs and not (gw[c] <= gw[f] and gr[c] <= gr[f]):
                    gw[f] |= gw[c]
                    gr[f] |= gr[c]
                    grew = True
    impure = lambda c: c in changes or (c not in funcs and c not in MATH)  # noqa: E731
    found = set()
    for unseq, sites, _ in scans:
        found.update(unseq)
        for where, info in sites:
            # per part: the calls in it, whether one changes something, and the globals it writes and reads
            parts = []
            for calls, w, r in info:
                w = set(w).union(*[gw.get(c, set()) for c in calls])
                r = set(r).union(*[gr.get(c, set()) for c in calls])
                parts.append((calls, any(impure(c) for c in calls), w, r))
            why = None
            for i, (ci, xi, wi, ri) in enumerate(parts):
                for j, (cj, xj, wj, rj) in enumerate(parts):
                    if i == j:
                        continue
                    if xi and cj:
                        why = "calls in no fixed order: %s" % " | ".join(", ".join(p[0]) for p in parts if p[0])
                    elif wi & (rj | wj) and (ci or cj):
                        why = "%s changed in one part, used in another" % ", ".join(sorted(wi & (rj | wj)))
                    if why:
                        break
                if why:
                    break
            if why:
                found.add("%s: %s" % (where, why))
    found = sorted(found)
    new = [x for x in found if reviewed(x) is None]
    checked = ["%s [checked: %s]" % (x, reviewed(x)) for x in found if reviewed(x) is not None]
    path = os.path.join(L.ROOT, "port", "build64", "evalorder.txt")
    with open(path, "w") as o:
        o.write("\n".join(new + checked) + "\n")
    print("\n".join(new))
    print("evalorder: %d files, %d places, %d checked by hand (%s)" % (len(files), len(new), len(checked),
                                                                      os.path.relpath(path, L.ROOT)))
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
