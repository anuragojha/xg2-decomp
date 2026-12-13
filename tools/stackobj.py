"""stackobj.py: calls that hand a function a local variable smaller than the function takes it to be.

A game function often gets a pointer to a caller's local struct or array (&s, buf) and reads or writes it through
its own declaration of that struct. Where the function's struct is bigger than the caller's local (the decomp of
one side left out a field), it writes past the local. On the N64 that lands in the caller's stack frame as IDO laid
it out (often an unused gap, as in 801343BC: 800F0600 writes the 4 bytes after the caller's 132-byte struct); the PC
compilers lay frames out their own way, so there it lands on another local, a saved register or the stack-protector
cookie, and each PC build (MSVC 32/64, clang) differently. The fix is the complete struct in the caller (with the
ROM still identical: the field sat where the gap was).

This has clang parse every game C file as the N64 sees its data (4-byte pointers: i686) and, for every call passing
&local or a local array to a func_, finds how big the callee takes the object to be: the type its parameter points
at, and, through every call that hands the parameter on, what those callees take it to be (800F1604 passes its TP on
to 800F0600, whose TP is 4 bytes longer). Sizes are clang's own sizeof, in each file's own declarations.
usage: py tools/stackobj.py [FILE ...]     writes port/build64/stackobj.txt; exit 1 if any call is listed
"""
import json, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout64 as L  # noqa: E402
import abi64_ast as A  # noqa: E402

# (caller, callee) pairs checked by hand: the callee's parameter type is bigger, but the path these callers take
# reads only the part they pass. Listed apart, with the reason; they don't fail the check
CHECKED = {
    ("FUNC_80123FE4", "FUNC_8010D09C"): "spawn",
    ("FUNC_80139F24", "FUNC_8010D09C"): "spawn",
}
CHECK_REASONS = {
    "spawn": "8010D09C takes a whole craft (1384 bytes) for its other kinds; kinds 5 and 16, the only ones these "
             "callers pass, read the object through its 60-byte spawn view (q = (SH2 *)o), the record they pass",
}

BASE = ["--target=i686-pc-windows-msvc", "-fms-extensions", "-fms-compatibility", "-ferror-limit=0", "-w",
        "-Wno-everything", "-funsigned-char", "-DTARGET_PC=1", "-DAVOID_UB=1", "-fsyntax-only",
        "-include", os.path.join(L.ROOT, "port", "include", "pc_compat.h"),
        "-include", os.path.join(L.ROOT, "include", "common.h"), "-I" + os.path.join(L.ROOT, "include")]


def objects(text):
    """the JSON objects in clang's dump output, one per top-level declaration"""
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


def pointee(t):
    """the type a one-level object pointer points at, as written ('TP *' -> 'TP'); None for void, function
    pointers and deeper pointers"""
    t = " ".join(re.sub(r"\b(const|volatile|__ptr32|__uptr)\b", " ", t).split())
    if not t.endswith("*") or t.count("*") != 1 or "(" in t:
        return None
    t = t[:-1].strip()
    return None if t in ("void", "") else t


def strip(a):
    while a.get("kind") in ("ImplicitCastExpr", "CStyleCastExpr", "ParenExpr") and a.get("inner"):
        if a.get("kind") == "ImplicitCastExpr" and a.get("castKind") == "ArrayToPointerDecay":
            return a  # (kept: an array argument)
        a = a["inner"][0]
    return a


class Walk(A.Walker):
    def __init__(self, path):
        super().__init__(path)
        self.params = {}   # func -> [pointee type as written, or None]
        self.fwd = []      # (func, param index, callee, arg index): a parameter handed on as it is
        self.locals = []   # (func, where, local name, its type, callee, arg index)
        self.fn, self.pids, self.lids = None, {}, {}

    def visit(self, n, parent=None):
        if not isinstance(n, dict):
            return
        k = n.get("kind")
        if k == "FunctionDecl" and A.FN.match(n.get("name", "")) and \
                any(c.get("kind") == "CompoundStmt" for c in n.get("inner", [])):
            self.fn = n["name"].upper()
            ps = [c for c in n.get("inner", []) if c.get("kind") == "ParmVarDecl"]
            self.pids = {p["id"]: i for i, p in enumerate(ps)}
            self.lids = {}
            self.params[self.fn] = [pointee(p.get("type", {}).get("qualType", "")) for p in ps]
        elif k == "VarDecl" and self.fn and n.get("storageClass") not in ("static", "extern"):
            self.lids[n["id"]] = (n.get("name"), n.get("type", {}).get("qualType", ""))
        elif k == "CallExpr" and self.fn and n.get("inner"):
            callee = A.direct_callee(n["inner"][0])
            if callee and A.FN.match(callee):
                self.loc(n.get("loc"))
                r = n.get("range")
                if isinstance(r, dict):
                    self.loc(r.get("begin"))
                for i, a in enumerate(n["inner"][1:]):
                    a = strip(a)
                    ref = None
                    if a.get("kind") == "UnaryOperator" and a.get("opcode") == "&":
                        ref = strip(a["inner"][0])
                    elif a.get("kind") == "ImplicitCastExpr":  # ArrayToPointerDecay
                        ref = strip(a["inner"][0])
                    elif a.get("kind") == "DeclRefExpr":
                        d = a.get("referencedDecl", {})
                        if d.get("id") in self.pids:
                            self.fwd.append((self.fn, self.pids[d["id"]], callee.upper(), i))
                        continue
                    if ref and ref.get("kind") == "DeclRefExpr":
                        d = ref.get("referencedDecl", {})
                        if d.get("id") in self.lids:
                            name, t = self.lids[d["id"]]
                            self.locals.append((self.fn, self.where(), name, t, callee.upper(), i))
        super().visit(n, parent)


def sizes_of(path, types):
    """type as written in this file -> clang's sizeof (types it can't size, such as incomplete ones, left out)"""
    types = sorted(set(types))
    if not types:
        return {}
    src = '#include "%s"\n' % path.replace("\\", "/")
    src += "".join("extern char stackobj_%d[sizeof(%s)];\n" % (i, t) for i, t in enumerate(types))
    fd, tmp = tempfile.mkstemp(suffix=".c")
    with os.fdopen(fd, "w") as f:
        f.write(src)
    try:
        r = subprocess.run([A.CLANG] + BASE + ["-Xclang", "-ast-dump=json", "-Xclang", "-ast-dump-filter=stackobj_",
                                               tmp], capture_output=True, text=True, encoding="utf-8", errors="replace")
    finally:
        os.remove(tmp)
    out = {}
    for o in objects(r.stdout):
        m = re.match(r"stackobj_(\d+)$", o.get("name", ""))
        n = re.search(r"\[(\d+)\]", o.get("type", {}).get("qualType", ""))
        if m and n:
            out[types[int(m.group(1))]] = int(n.group(1))
    return out


def scan(path):
    r = subprocess.run([A.CLANG] + BASE + ["-Xclang", "-ast-dump=json", "-Xclang", "-ast-dump-filter=func_", path],
                       capture_output=True, text=True, encoding="utf-8", errors="replace")
    w = Walk(path)
    for o in objects(r.stdout):
        w.visit(o)
    sz = sizes_of(path, [t for ps in w.params.values() for t in ps if t] + [c[3] for c in w.locals])
    params = {f: [sz.get(t) if t else None for t in ps] for f, ps in w.params.items()}
    calls = [(f, where, name, sz.get(t), g, j) for f, where, name, t, g, j in w.locals if sz.get(t)]
    return params, w.fwd, calls


def main():
    if not os.path.exists(A.CLANG):
        print("stackobj: needs clang (Visual Studio Installer: C++ Clang Compiler for Windows)")
        return 2
    files = [os.path.abspath(f) for f in sys.argv[1:]] or L.game_files()
    with ThreadPoolExecutor(max_workers=os.cpu_count() or 8) as ex:
        scans = list(ex.map(scan, files))
    params, fwd, calls = {}, [], []
    for p, f, c in scans:
        params.update(p)
        fwd += f
        calls += c
    # how big each function takes the object behind each pointer parameter to be: its own type, and what every
    # function it hands the pointer to takes it to be (to a fixed point)
    need = {(f, i): (s, f) for f, ps in params.items() for i, s in enumerate(ps) if s}
    changed = True
    while changed:
        changed = False
        for f, i, g, j in fwd:
            if (g, j) in need and need[(g, j)][0] > need.get((f, i), (0, None))[0]:
                need[(f, i)] = need[(g, j)]
                changed = True
    out, checked = [], []
    for f, where, name, sz, g, j in calls:
        n = need.get((g, j))
        if n and n[0] > sz:
            line = "%s: %s passes %s (%d bytes) to %s, which takes %d bytes%s" % (
                where, f, name, sz, g, n[0], "" if n[1] == g else " (through %s)" % n[1])
            if (f, g) in CHECKED:
                checked.append("%s [checked: %s]" % (line, CHECKED[(f, g)]))
            else:
                out.append(line)
    out.sort()
    checked.sort()
    path = os.path.join(L.ROOT, "port", "build64", "stackobj.txt")
    with open(path, "w") as o:
        o.write("\n".join(out + checked) + "\n\n")
        o.write("".join("checked %s: %s\n" % kv for kv in sorted(CHECK_REASONS.items())))
    print("\n".join(out))
    print("stackobj: %d files, %d calls with a local by address, %d too small, %d checked by hand (%s)" % (
        len(files), len(calls), len(out), len(checked), os.path.relpath(path, L.ROOT)))
    return 1 if out else 0


if __name__ == "__main__":
    sys.exit(main())
