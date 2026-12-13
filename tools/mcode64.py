"""mcode64.py: the machine-code check of the 64-bit build (docs/PORT_64BIT.md, verification step 4).

The game keeps its function pointers as 4 bytes (P32). A call through one must read 4 bytes (mov eXX,dword ptr,
which zero-extends); MSVC and clang, calling straight through a __ptr32 function pointer, read 8 (rule 4: PC_FN),
taking the next field as the upper half of the address. This disassembles the 64-bit build's game code
(xg2game.lib: all of it, whatever a function is named) and lists every indirect call or jump whose target was
read from memory as 8 bytes, other than from the stack (a local) or the import table:
  BAD     an 8-byte read through a register (a struct field, an array element) or a direct call through memory
  GLOBAL  an 8-byte read of a named global (the game's are 4 bytes: none expected)
  UNSEEN  the target register's last write is not in the 40 instructions before (listed in the file only:
          800CB234's three calls through its local `fn`, set from function addresses before its switch)
The port's own code isn't scanned here: its C++ makes full-size virtual calls everywhere. tools/abi64_ast.py
("fnp32") checks the port's C and the game's func_ code from the source instead.
usage: py tools/mcode64.py        writes port/build64/mcode64.txt; exit 1 if anything is BAD
"""
import glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VS = r"C:\Program Files\Microsoft Visual Studio\18\Community"
B64 = os.path.join(ROOT, "port", "build64")
REG64 = ["rax", "rbx", "rcx", "rdx", "rsi", "rdi", "rbp", "rsp"] + ["r%d" % i for i in range(8, 16)]
ALIASES = {}
for r in REG64:
    if r.startswith("r") and r[1:].isdigit():
        ALIASES[r] = {r, r + "d", r + "w", r + "b"}
    else:
        ALIASES[r] = {r, "e" + r[1:], r[1:], r[1] + "l"}
INSN = re.compile(r"^\s+[0-9A-F]{8,16}:\s+(\w+)\s*(.*)$")
FUNC = re.compile(r"^([^$\s]\S*):$")  # ($LN12: is a label inside a function)
SAFE_MEM = re.compile(r"\[(rsp|rbp)\b|\[__imp_|__guard_")


def dumpbin():
    exe = sorted(glob.glob(os.path.join(VS, "VC", "Tools", "MSVC", "*", "bin", "Hostx64", "x64", "dumpbin.exe")))[-1]
    # the objects, not xg2game.lib: dumpbin names the functions only there
    objs = sorted(glob.glob(os.path.join(B64, "xg2game.dir", "Release", "*.obj")))
    out = []
    for i in range(0, len(objs), 150):
        r = subprocess.run([exe, "/NOLOGO", "/DISASM:NOBYTES"] + objs[i:i + 150], capture_output=True, text=True,
                           errors="replace")
        out.append(r.stdout)
    return objs, "\n".join(out)


def writer(insns, i, reg):
    """the instruction before i that last wrote reg (or a part of it), if close enough"""
    names = ALIASES[reg]
    for k in range(i - 1, max(-1, i - 41), -1):
        op, args = insns[k]
        if op in ("call",):
            return None  # rax and the argument registers don't survive a call: the trail ends unseen
        dst = args.split(",")[0].strip()
        if dst in names and op not in ("cmp", "test", "push"):
            return insns[k]
    return None


def main():
    bad, glob_, unseen, total = [], [], [], 0
    objs, text = dumpbin()
    name, func, insns, files = "?", "?", [], 0
    for line in text.splitlines():
        if line.startswith("Dump of file "):
            # (dumpbin labels no function at offset 0: there it is the object's own, func_ADDR)
            name = os.path.basename(line[13:].strip())
            func, insns, files = "func_" + os.path.splitext(name)[0], [], files + 1
            continue
        m = FUNC.match(line)
        if m:
            func, insns = m.group(1), []
            continue
        m = INSN.match(line)
        if not m:
            continue
        op, args = m.group(1), m.group(2).strip()
        insns.append((op, args))
        if op not in ("call", "jmp"):
            continue
        where = func
        if args.startswith("qword ptr ["):  # straight through memory
            total += 1
            if not SAFE_MEM.search(args):
                (glob_ if re.match(r"qword ptr \[[A-Za-z_]\w*\]$", args) else bad).append((where, "%s %s" % (op, args)))
            continue
        if args not in REG64:
            continue
        total += 1
        w = writer(insns, len(insns) - 1, args)
        if w is None:
            unseen.append((where, "%s %s" % (op, args)))
            continue
        wop, wargs = w
        src = wargs.split(",", 1)[1].strip() if "," in wargs else ""
        if wop == "mov" and src.startswith("qword ptr [") and not SAFE_MEM.search(src):
            rec = (where, "%s %s  <-  %s %s" % (op, args, wop, wargs))
            (glob_ if re.match(r"qword ptr \[[A-Za-z_]\w*\]$", src) else bad).append(rec)
    lines = ["BAD     %s: %s" % r for r in bad] + ["GLOBAL  %s: %s" % r for r in glob_]
    with open(os.path.join(B64, "mcode64.txt"), "w") as f:
        f.write("\n".join(lines + ["UNSEEN  %s: %s" % r for r in unseen]) + "\n")
    print("mcode64: %d objects of %d; %d indirect calls/jumps; BAD %d, GLOBAL %d, UNSEEN %d (port/build64/mcode64.txt)"
          % (files, len(objs), total, len(bad), len(glob_), len(unseen)))
    for l in lines[:20]:
        print("  " + l)
    return 1 if bad or glob_ else 0


if __name__ == "__main__":
    sys.exit(main())
