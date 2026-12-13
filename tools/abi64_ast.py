"""abi64_ast.py: the 64-bit build's calling-convention check, from clang's own view of the code (docs/PORT_64BIT.md).

The game code often calls a function through a declaration that doesn't match the function's definition (no
prototype, `s32` for an address, `int` for a float). On the N64 and in the 32-bit PC build every such value is 4
bytes in the same place, so it works; in the 64-bit build it may not. This has clang (the C++ Clang component of
Visual Studio) parse every game C file as the 64-bit build does, and compares every call of a func_XXXXXXXX with
that function's definition, wherever it is:
  64-bit hazards (must be none):
    param8    the definition takes an 8-byte value (a full pointer, a 64-bit number), the call passes 4 bytes:
              the upper half is undefined
    class     the call passes a number where the definition takes a float, or the reverse: 64-bit conventions
              pass them in different registers (the 32-bit build passes both on the stack)
    ret8      the call reads an 8-byte value (a full pointer) where the definition returns 4 bytes
    fnret8    a call through a function pointer whose type returns a full pointer (the function behind it
              returns 4 bytes: every game function's pointer return is P32)
    signext   a signed 32-bit number turned into a full pointer: sign extension (PC_ADDR widens with zero)
    fnp32     a call straight through a 4-byte (P32) function pointer: the compilers read 8 bytes (PC_FN)
  already wrong in the 32-bit build too (listed, for a person):
    count     fewer arguments passed than the definition takes
    float8    a float passed as a double (no prototype) or the reverse
    retclass  a number read where the definition returns a float, or the reverse
  audit (port code only):
    narrow    a full pointer stored as a 4-byte one: right only if it points below 4 GB (port/src/lowmem.cpp).
              Implicit ones only: an explicit cast (T *P32)p marks one checked; files audited whole: AUDITED
usage: py tools/abi64_ast.py [FILE ...]     writes port/build64/abi64_ast.txt; exit 1 if any 64-bit hazard
"""
import glob, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout64 as L  # noqa: E402

CLANG = os.path.join(L.VS, "VC", "Tools", "Llvm", "x64", "bin", "clang.exe")
FN = re.compile(r"^func_[0-9A-Fa-f]{8}\w*$")
HAZARDS = ("param8", "class", "ret8", "fnret8", "signext", "fnp32")
OLD = ("count", "float8", "retclass")

# port files audited whole for "narrow": every pointer they handle is below 4 GB by construction. The reason is
# checked as far as a tool can: such a file must not call an allocator (its narrowings are listed again if it does)
AUDITED = {
    "audio_alfilters.c": "audio", "audio_alseq.c": "audio", "audio_alsyn.c": "audio",
}
AUDIT_REASONS = {
    "audio": "libultra's audio library on the game's own structures: everything it points at is the game's (the "
             "audio heap the game hands alHeapInit, its sequences, banks and structures), the program image or the "
             "game's audio thread stack, all below 4 GB (port/src/lowmem.cpp); its entry points are the game-facing "
             "func_ wrappers (audio_glue.c, 4-byte pointers); it allocates nothing itself",
}
ALLOCATORS = {"malloc", "calloc", "realloc", "_aligned_malloc", "HeapAlloc", "VirtualAlloc", "SDL_malloc", "SDL_calloc"}

C_ARGS = ["--target=x86_64-pc-windows-msvc", "-fms-extensions", "-fms-compatibility", "-ferror-limit=0", "-w",
          "-funsigned-char", "-DTARGET_PC=1", "-DAVOID_UB=1", "-Wno-everything", "-fsyntax-only",
          "-Xclang", "-ast-dump=json", "-Xclang", "-ast-dump-filter=func_",
          "-include", os.path.join(L.ROOT, "port", "include", "pc_compat.h"),
          "-include", os.path.join(L.ROOT, "include", "common.h"), "-I" + os.path.join(L.ROOT, "include")]


def kind(t):
    """size and register class of a type (clang's desugared spelling): p4 p8 i4 i8 f4 f8 s(truct) v(oid)"""
    t = " ".join(t.split())
    if t == "void":
        return "v"
    if "(" in t and re.search(r"\(\s*\*", t):  # a function pointer: the '*' inside the first parentheses
        return "p4" if re.search(r"\(\s*\*\s*(__uptr\s*)?__ptr32", t) else "p8"
    if "*" in t:
        if re.search(r"\*\s*(__uptr\s*)?__ptr32[^*]*$", t):
            return "p4"
        # clang's expanded spelling puts the qualifier in front ("__uptr __ptr32 void *"): it belongs to the
        # pointer only when there is one level (more levels are read from the written spelling, tstr())
        return "p4" if re.match(r"(__uptr\s+)?__ptr32\b", t) and t.count("*") == 1 else "p8"
    if re.search(r"\b(struct|union)\b", t):
        return "s"
    t = re.sub(r"^(const|volatile)\s+", "", t)
    if t in ("float", "f32"):
        return "f4"
    if t in ("double", "long double", "f64"):
        return "f8"
    if re.search(r"\blong long\b|\b__int64\b", t) or t in ("s64", "u64"):
        return "i8"
    return "i4"


def cls(k):
    return "f" if k.startswith("f") else ("s" if k == "s" else ("v" if k == "v" else "i"))


def tstr(node):
    """the type as written when it spells out its pointers (the qualifier stays beside its '*'), else expanded
    (a typedef name: OSMesg, Gfx *...)"""
    t = node.get("type", {})
    q = t.get("qualType", "")
    return q if ("*" in q or "(" in q) else (t.get("desugaredQualType") or q)


class Walker:
    """walks clang's JSON in document order, keeping the current line (the dump leaves out unchanged fields)"""

    def __init__(self, path):
        self.path, self.file, self.line = path, path, 0
        self.defs, self.calls, self.issues = {}, [], []
        self.argof = {}    # node id of a call argument -> (callee name, index)
        self.signext = []  # (node id, where, text): kept unless the value goes into a 4-byte parameter

    def loc(self, d):
        if not isinstance(d, dict):
            return
        if "spellingLoc" in d:
            self.loc(d["spellingLoc"])
        if "expansionLoc" in d:
            self.loc(d["expansionLoc"])
            return
        if "file" in d:
            self.file = d["file"]
        if "line" in d:
            self.line = d["line"]

    def where(self):
        return "%s:%d" % (os.path.relpath(self.file, L.ROOT) if os.path.isabs(self.file) else self.file, self.line)

    def visit(self, n, parent=None):
        if not isinstance(n, dict):
            return
        self.loc(n.get("loc"))
        r = n.get("range")
        if isinstance(r, dict):
            self.loc(r.get("begin"))
        here = self.where()
        k = n.get("kind")
        if k == "FunctionDecl" and FN.match(n.get("name", "")):
            inner = n.get("inner", [])
            if any(c.get("kind") == "CompoundStmt" for c in inner):
                params = [kind(tstr(c)) for c in inner if c.get("kind") == "ParmVarDecl"]
                # the return type: the part before the parameter list, as written if it spells a pointer, else
                # expanded (`f32 (..)` is "float (..)")
                t = n.get("type", {})
                q = t.get("qualType", "").split("(")[0]
                ret = kind(q if "*" in q else (t.get("desugaredQualType") or t.get("qualType", "")).split("(")[0])
                self.defs[n["name"].upper()] = (params, ret, bool(n.get("variadic")), here)
        elif k == "CallExpr":
            inner = n.get("inner", [])
            if inner:
                callee, args = inner[0], inner[1:]
                name = direct_callee(callee)
                c = callee
                while c.get("kind") == "ParenExpr" and c.get("inner"):
                    c = c["inner"][0]
                if not name and kind(tstr(c)) == "p4":
                    self.issues.append(("fnp32", here, "%s: use PC_FN()" % " ".join(tstr(c).split())))
                # the result is used unless the call is a statement of its own (or cast to void)
                used = parent not in ("CompoundStmt", "LabelStmt", "CaseStmt", "DefaultStmt", "ToVoid")
                self.calls.append((name, [kind(tstr(a)) for a in args], kind(tstr(n)) if used else "v", here,
                                   [literal_zero(a) for a in args]))
                for i, a in enumerate(args):
                    while a.get("kind") == "ParenExpr" and a.get("inner"):
                        a = a["inner"][0]
                    if name and "id" in a:
                        self.argof[a["id"]] = (name, i)
        elif k in ("ImplicitCastExpr", "CStyleCastExpr") and n.get("castKind") == "IntegralToPointer":
            src = n.get("inner", [{}])[0]
            st = " ".join(tstr(src).split())
            if kind(tstr(n)) == "p8" and kind(st) == "i4" and not st.startswith("unsigned") and not literal_nonneg(src):
                self.signext.append((n.get("id"), here, "%s -> %s" % (st, tstr(n))))
        elif k == "ImplicitCastExpr" and n.get("castKind") == "AddressSpaceConversion" and "port" + os.sep + "src" in self.path:
            src = n.get("inner", [{}])[0]
            if kind(tstr(src)) == "p8" and kind(tstr(n)) == "p4":
                self.issues.append(("narrow", here, tstr(src)))
        me = "ToVoid" if k == "CStyleCastExpr" and n.get("castKind") == "ToVoid" else k
        for c in n.get("inner", []):
            self.visit(c, me)
        if isinstance(r, dict):
            self.loc(r.get("end"))


def direct_callee(c):
    """the func_ name a call goes to directly (through the usual decay cast), or None (a call through a pointer)"""
    while c.get("kind") in ("ImplicitCastExpr", "ParenExpr") and c.get("inner"):
        if c.get("kind") == "ImplicitCastExpr" and c.get("castKind") not in ("FunctionToPointerDecay", "BuiltinFnToFnPtr"):
            return None
        c = c["inner"][0]
    if c.get("kind") == "DeclRefExpr":
        d = c.get("referencedDecl", {})
        if d.get("kind") == "FunctionDecl":
            return d.get("name")
    return None


def literal_zero(n):
    while n.get("kind") in ("ImplicitCastExpr", "ParenExpr", "CStyleCastExpr") and n.get("inner"):
        n = n["inner"][0]
    return n.get("kind") == "IntegerLiteral" and n.get("value") == "0"


def literal_nonneg(n):
    """a constant 0..0x7FFFFFFF: sign extension leaves it as it is"""
    while n.get("kind") in ("ImplicitCastExpr", "ParenExpr") and n.get("inner"):
        n = n["inner"][0]
    return n.get("kind") == "IntegerLiteral" and 0 <= int(n.get("value", "-1")) <= 0x7FFFFFFF


def port_c_args():
    """the port's own C files are built without the game's forced includes (port/CMakeLists.txt); dumped whole
    (their functions have the library's names: alSynNew ...)"""
    drop = {"-include", os.path.join(L.ROOT, "port", "include", "pc_compat.h"), os.path.join(L.ROOT, "include", "common.h")}
    a = [x for x in C_ARGS if x not in drop]
    i = a.index("-ast-dump-filter=func_")
    return a[:i - 1] + a[i + 1:] + ["-I" + os.path.join(L.ROOT, "port", "src")]


def parse(path, cpp=False):
    port = os.path.join(L.ROOT, "port", "src") in path
    args = [CLANG] + (cpp_args() if cpp else port_c_args() if port else C_ARGS) + [path]
    r = subprocess.run(args, capture_output=True, text=True, encoding="utf-8", errors="replace")
    w = Walker(path)
    dec, s, i = json.JSONDecoder(), r.stdout, 0
    while True:
        j = s.find("{", i)
        if j < 0:
            break
        try:
            obj, i = dec.raw_decode(s, j)
        except ValueError:
            i = j + 1
            continue
        w.visit(obj)
    return w, r.returncode


def cpp_args():
    a = [x for x in C_ARGS if x not in ("-include", os.path.join(L.ROOT, "include", "common.h"))]
    a = [x for x in a if x != os.path.join(L.ROOT, "port", "include", "pc_compat.h")]
    return ["-x", "c++", "-std=c++20", "-D_WIN64", "-I" + os.path.join(L.ROOT, "port", "src"),
            "-I" + os.path.join(L.ROOT, "port", "include"), "-I" + os.path.join(L.ROOT, "port", "gen")] + a


def main():
    if not os.path.exists(CLANG):
        print("abi64_ast: needs clang (Visual Studio Installer: C++ Clang Compiler for Windows)")
        return 2
    files = [os.path.abspath(f) for f in sys.argv[1:]] or L.game_files()
    port_c = sorted(glob.glob(os.path.join(L.ROOT, "port", "src", "*.c")))
    port_cpp = sorted(glob.glob(os.path.join(L.ROOT, "port", "src", "*.cpp")))
    defs, calls, issues, failed, signext, audited = {}, [], [], [], [], {}
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        jobs = [(f, False) for f in files + [p for p in port_c if p not in files]] + [(f, True) for f in port_cpp]
        for (f, cpp), (w, rc) in zip(jobs, ex.map(lambda j: parse(*j), jobs)):
            defs.update(w.defs)
            if not cpp:  # (calls through pointers in the port's C go to the port's own functions: full returns)
                calls += [c for c in w.calls if c[0] or f not in port_c]
            base = os.path.basename(f)
            if base in AUDITED and not any(c[0] in ALLOCATORS for c in w.calls):
                n = sum(1 for i in w.issues if i[0] == "narrow")
                audited[AUDITED[base]] = audited.get(AUDITED[base], 0) + n
                w.issues = [i for i in w.issues if i[0] != "narrow"]
            issues += w.issues
            signext += [(w.argof.get(i), here, msg) for i, here, msg in w.signext]
            if rc and not cpp:
                failed.append(os.path.relpath(f, L.ROOT))
    out = []
    for name, args, ret, here, zeros in calls:
        if name is None:
            if ret == "p8":
                out.append(("fnret8", here, "call through a pointer whose type returns a full pointer"))
            continue
        d = defs.get(name.upper())
        if not d:
            continue
        params, dret, variadic, dhere = d
        for i, a in enumerate(args):
            if i >= len(params):
                break
            p = params[i]
            if p in ("p8", "i8") and a in ("p4", "i4"):
                out.append(("param8", here, "%s arg %d: passes %s, takes %s (%s)" % (name, i + 1, a, p, dhere)))
            elif cls(p) != cls(a) and "s" not in (cls(p), cls(a)):
                out.append(("class", here, "%s arg %d: passes %s, takes %s (%s)" % (name, i + 1, a, p, dhere)))
            elif {p, a} == {"f4", "f8"}:
                out.append(("float8", here, "%s arg %d: passes %s, takes %s (%s)" % (name, i + 1, a, p, dhere)))
        if len(args) < len(params):
            out.append(("count", here, "%s: %d arguments, takes %d (%s)" % (name, len(args), len(params), dhere)))
        if ret in ("p8", "i8") and dret in ("p4", "i4"):
            out.append(("ret8", here, "%s: reads %s, returns %s (%s)" % (name, ret, dret, dhere)))
        elif ret != "v" and dret != "v" and cls(ret) != cls(dret) and "s" not in (cls(ret), cls(dret)):
            out.append(("retclass", here, "%s: reads %s, returns %s (%s)" % (name, ret, dret, dhere)))
    for arg, here, msg in signext:  # straight into a 4-byte parameter: only the low half is read, harmless
        d = defs.get(arg[0].upper()) if arg else None
        if d and arg[1] < len(d[0]) and d[0][arg[1]] == "p4":
            continue
        out.append(("signext", here, msg))
    out += issues
    # every direct call's argument kinds, for tools/fix_classes.py (which side of a mixed function to change)
    with open(os.path.join(L.ROOT, "port", "build64", "abi64_calls.json"), "w") as o:
        json.dump({"defs": {k: v[0] for k, v in defs.items()},
                   "calls": [(c[0], c[1], c[3]) for c in calls if c[0] and c[0].upper() in defs]}, o)
    out = sorted(set(out), key=lambda x: (x[0] not in HAZARDS, x[0], x[1]))
    os.makedirs(os.path.join(L.ROOT, "port", "build64"), exist_ok=True)
    with open(os.path.join(L.ROOT, "port", "build64", "abi64_ast.txt"), "w") as o:
        for k, here, msg in out:
            o.write("%s: %s: %s\n" % (here, k, msg))
        for f in failed:
            o.write("%s: parse errors (results for it may be incomplete)\n" % f)
        for k, n in sorted(audited.items()):
            o.write("(audited whole: %d narrowings in the %s files: %s)\n" % (n, k, AUDIT_REASONS[k]))
    counts = {}
    for k, _, _ in out:
        counts[k] = counts.get(k, 0) + 1
    print("abi64_ast: %d files, %d definitions, %d direct calls" % (len(files), len(defs), sum(1 for c in calls if c[0])))
    print("  64-bit hazards: %s" % (", ".join("%s %d" % (k, counts[k]) for k in HAZARDS if k in counts) or "none"))
    print("  wrong in 32-bit too: %s" % (", ".join("%s %d" % (k, counts[k]) for k in OLD if k in counts) or "none"))
    print("  port narrowings to audit: %d (audited whole: %s); files with parse errors: %d" % (
        counts.get("narrow", 0), ", ".join("%d %s" % (n, k) for k, n in sorted(audited.items())) or "none", len(failed)))
    return 1 if any(k in HAZARDS for k, _, _ in out) else 0


if __name__ == "__main__":
    sys.exit(main())
