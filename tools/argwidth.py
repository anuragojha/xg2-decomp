"""argwidth.py: calls that pass or read a small number (1 or 2 bytes) in another width than the function has.

The game code often calls a function through a declaration of its own that doesn't match the function's
definition: `s32 func_800DD004(s32, s8, s32);` in one file, `s32 func_800DD004(s32 lo, s32 v, s32 hi)` where it
is defined. The N64's compiler (GCC 2.8.1) widens a small value on both sides of every call: the caller converts
an argument to the type its declaration has and widens it to the whole register, the function cuts a small
parameter to its own type again on entry, and the same for a result (the function widens what it returns, the
caller cuts it to the type it declared). So on the N64 a value is always "as the caller typed it, then as the
function typed it". The PC conventions each do half of that:
  - Windows: a 1- or 2-byte argument or result has only those bytes defined; the rest of the register is whatever
    was there. A function widens its own small parameters, and a caller a small result.
  - Linux (clang): the caller widens a small argument to 32 bits, and the function trusts that this was done to
    the function's own type; a caller widens a small result itself, and a function doesn't.
Kinds listed (exit 1), each a place a PC build plays differently from the N64 (and from the other build):
    arg-narrow  the call passes fewer bytes than the definition takes: on Windows the function reads leftovers
                (800DD9C4 passed an s8 to an s32: -1 read from the save became 255, then 3 after the range
                check; Linux and the N64 kept -1). Fixed by --fix: the PC builds declare the parameter as the
                definition has it and pass the caller's value converted as the N64 did
                (PC_DECL_AS / PC_NUM_AS, include/common.h); nothing changes on the N64
    ret-narrow  the call reads more bytes than the definition returns: leftovers on both systems. The PC
                builds' definition returns the wider type (80058940)
    arg-port    a function the port defines (port/src) with a small parameter, called with another width: the
                port's own code is built without the game C's plugin (below), so on Linux it would use the
                caller's number whole. Fixed in the port: take 32 bits, cut to the type inside
Not listed, because every build does what the N64 did:
    - a call passing 4 bytes (or another small type of the same size) to a game function with a small
      parameter: the function cuts its own parameter, on Windows by convention, on Linux because the compiler
      plugin (port/clang/xg2_ptr32.cpp, OwnWideningPass) stops it from trusting the caller
    - a call reading a small type where the definition returns a wider one: the caller cuts the result to its
      own type on both systems
usage: py tools/argwidth.py [--fix] [FILE ...]     writes port/build64/argwidth.txt; exit 1 if any are listed
"""
import glob, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import layout64 as L  # noqa: E402
import abi64_ast as A  # noqa: E402

# (file name, the listed line's text after "file:line: ") -> reason
REVIEWED = {
}

NAMES = {"s1": "s8", "u1": "u8", "s2": "s16", "u2": "u16", "i4": "32-bit"}
CTYPE = {"s1": "s8", "u1": "u8", "s2": "s16", "u2": "u16", "i4": "s32"}
BYTES = {"s1": 1, "u1": 1, "s2": 2, "u2": 2, "i4": 4}
PORT_SRC = os.path.join("port", "src") + os.sep


def width(t):
    """a number of 4 bytes or fewer: s1 u1 s2 u2 i4; None for anything else"""
    t = " ".join((t or "").split())
    if not t or A.kind(t) != "i4":
        return None
    t = " ".join(w for w in t.split() if w not in ("const", "volatile", "register"))
    if t == "signed char":
        return "s1"
    if t in ("char", "unsigned char", "_Bool", "bool"):  # (the game C is built with unsigned plain char)
        return "u1"
    if t in ("short", "short int", "signed short", "signed short int"):
        return "s2"
    if t in ("unsigned short", "unsigned short int"):
        return "u2"
    return "i4"


def spelled(node):
    t = node.get("type", {})
    return t.get("desugaredQualType") or t.get("qualType", "")


def offset(d):
    """a position in the file itself (where a macro is used, not where it is defined)"""
    d = d.get("expansionLoc", d) if isinstance(d, dict) else {}
    return d.get("offset"), d.get("tokLen", 0)


class Walk(A.Walker):
    def __init__(self, path):
        super().__init__(path)
        self.wdefs, self.wcalls, self.protos = {}, [], {}

    def main_file(self):
        return os.path.normcase(os.path.abspath(self.file)) == os.path.normcase(self.path)

    def visit(self, n, parent=None):
        if not isinstance(n, dict):
            return
        self.loc(n.get("loc"))
        r = n.get("range")
        if isinstance(r, dict):
            self.loc(r.get("begin"))
        here = self.where()
        k = n.get("kind")
        if k == "FunctionDecl" and A.FN.match(n.get("name", "")):
            inner = n.get("inner", [])
            parms = [c for c in inner if c.get("kind") == "ParmVarDecl"]
            if any(c.get("kind") == "CompoundStmt" for c in inner):
                self.wdefs[n["name"].upper()] = ([width(spelled(c)) for c in parms], width(spelled(n).split("(")[0]), here)
            elif self.main_file():
                self.protos.setdefault(n["name"], []).append(
                    [offset(c.get("range", {}).get("begin", {})) for c in parms])
        elif k == "CallExpr" and n.get("inner"):
            name = A.direct_callee(n["inner"][0])
            if name and A.FN.match(name):
                used = parent not in ("CompoundStmt", "LabelStmt", "CaseStmt", "DefaultStmt", "ToVoid")
                at = offset(r.get("begin", {}))[0] if isinstance(r, dict) and self.main_file() else None
                self.wcalls.append((name, [width(spelled(a)) for a in n["inner"][1:]],
                                    width(spelled(n)) if used else None, here, self.path, at))
        super().visit(n, parent)


def parse(path, cpp=False):
    port = os.path.join(L.ROOT, "port", "src") in path
    args = [A.CLANG] + (A.cpp_args() if cpp else A.port_c_args() if port else A.C_ARGS) + [path]
    r = subprocess.run(args, capture_output=True, text=True, encoding="utf-8", errors="replace")
    w = Walk(os.path.abspath(path))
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
    return w


def call_args(text, at, name):
    """(start, end) of each argument of the call whose name starts at `at`, or None"""
    if at is None or text[at:at + len(name)] != name.encode():
        return None
    i = at + len(name)
    while i < len(text) and text[i:i + 1].isspace():
        i += 1
    if text[i:i + 1] != b"(":
        return None
    depth, start, out, quote = 0, i + 1, [], None
    while i < len(text):
        c = text[i:i + 1]
        if quote:
            if c == b"\\":
                i += 1
            elif c == quote:
                quote = None
        elif c in (b'"', b"'"):
            quote = c
        elif c in b"([{":
            depth += 1
        elif c in b")]}":
            depth -= 1
            if depth == 0:
                out.append((start, i))
                return out
        elif c == b"," and depth == 1:
            out.append((start, i))
            start = i + 1
        i += 1
    return None


def fix(path, todo, protos):
    """todo: [(call offset, callee, argument index, the caller's type, the definition's)]. Returns what it couldn't do"""
    text = open(path, "rb").read()
    ins, failed, declared = [], [], set()
    for at, name, i, a, p in todo:
        spans = call_args(text, at, name)
        decls = protos.get(name, [])
        if not spans or i >= len(spans) or not decls or any(i >= len(d) or d[i][0] is None for d in decls):
            failed.append("%s: %s arg %d (by hand: the call or its declaration isn't plain text in this file)"
                          % (os.path.relpath(path, L.ROOT), name, i + 1))
            continue
        ok = True
        for d in decls:
            o, n = d[i]
            tok = text[o:o + n].decode("ascii", "replace")
            if tok != CTYPE[a]:
                if (name, i) not in declared:
                    failed.append("%s: %s arg %d (by hand: declared as '%s')" % (os.path.relpath(path, L.ROOT), name, i + 1, tok))
                ok = False
        if not ok:
            continue
        if (name, i) not in declared:
            declared.add((name, i))
            for d in decls:
                o, n = d[i]
                ins += [(o, 1, b"PC_DECL_AS("), (o + n, 0, (", %s)" % CTYPE[p]).encode())]
        s, e = spans[i]
        while text[s:s + 1].isspace():
            s += 1
        while e > s and text[e - 1:e].isspace():
            e -= 1
        ins += [(s, 1, ("PC_NUM_AS(%s, " % CTYPE[a]).encode()), (e, 0, b")")]
    # from the end backwards; at one position a closing piece goes before an opening one
    for o, _, piece in sorted(set(ins), key=lambda x: (x[0], x[1]), reverse=True):
        text = text[:o] + piece + text[o:]
    if ins:
        open(path, "wb").write(text)
    return failed


def reviewed(line):
    f, _, rest = line.partition(": ")
    return REVIEWED.get((os.path.basename(f.split(":")[0]), rest))


def main():
    if not os.path.exists(A.CLANG):
        print("argwidth: needs clang (Visual Studio Installer: C++ Clang Compiler for Windows)")
        return 2
    argv = [a for a in sys.argv[1:] if a != "--fix"]
    files = [os.path.abspath(f) for f in argv] or L.game_files()
    port_c = sorted(glob.glob(os.path.join(L.ROOT, "port", "src", "*.c")))
    port_cpp = sorted(glob.glob(os.path.join(L.ROOT, "port", "src", "*.cpp")))
    # definitions come from everywhere (the port defines some func_ itself); calls from the game C
    jobs = [(f, False) for f in L.game_files() + port_c] + [(f, True) for f in port_cpp]
    defs, calls, protos = {}, [], {}
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        for (f, cpp), w in zip(jobs, ex.map(lambda j: parse(*j), jobs)):
            defs.update(w.wdefs)
            if not cpp and f not in port_c and os.path.abspath(f) in files:
                calls += w.wcalls
                protos[os.path.abspath(f)] = w.protos
    found, todo, own, cut = set(), {}, 0, 0
    for name, args, ret, here, path, at in calls:
        d = defs.get(name.upper())
        if not d:
            continue
        params, dret, dhere = d
        in_port = dhere.startswith(PORT_SRC)
        for i, a in enumerate(args[:len(params)]):
            p = params[i]
            if not a or not p or a == p:
                continue
            what = "%s arg %d: passes %s, takes %s (%s)" % (name, i + 1, NAMES[a], NAMES[p], dhere)
            if BYTES[a] < BYTES[p]:
                found.add("%s: arg-narrow: %s" % (here, what))
                todo.setdefault(path, []).append((at, name, i, a, p))
            elif in_port:
                found.add("%s: arg-port: %s" % (here, what))
            else:
                own += 1
        if ret and dret and ret != dret:
            what = "%s: reads %s, returns %s (%s)" % (name, NAMES[ret], NAMES[dret], dhere)
            if BYTES[dret] < BYTES[ret]:
                found.add("%s: ret-narrow: %s" % (here, what))
            else:
                cut += 1
    if "--fix" in sys.argv[1:]:
        failed = []
        for path, items in sorted(todo.items()):
            failed += fix(path, sorted(set(items), key=lambda x: (x[0] or 0, x[2])), protos.get(path, {}))
        print("\n".join(failed))
        print("argwidth: %d files changed, %d places left for a person; run again to list what remains"
              % (len(todo), len(failed)))
        return 1 if failed else 0
    found = sorted(found)
    new = [x for x in found if reviewed(x) is None]
    checked = ["%s [checked: %s]" % (x, reviewed(x)) for x in found if reviewed(x) is not None]
    os.makedirs(os.path.join(L.ROOT, "port", "build64"), exist_ok=True)
    out = os.path.join(L.ROOT, "port", "build64", "argwidth.txt")
    with open(out, "w") as o:
        o.write("\n".join(new + checked) + "\n")
        o.write("(not listed: %d calls whose function cuts its own small parameter; %d results the caller cuts "
                "to its own type)\n" % (own, cut))
    print("\n".join(new))
    print("argwidth: %d files, %d places, %d checked by hand (%s)" % (len(files), len(new), len(checked),
                                                                     os.path.relpath(out, L.ROOT)))
    return 1 if new else 0


if __name__ == "__main__":
    sys.exit(main())
