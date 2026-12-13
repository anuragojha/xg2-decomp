"""abi64.py: calls that pass a 32-bit number where the called function takes an address (docs/PORT_64BIT.md).

The game code often declares the functions it calls loosely (`void func_8005AB80();`) or with `s32` where the
function's own definition has a pointer. On the N64 (and the 32-bit PC build) both are 4 bytes. In the 64-bit
build a pointer argument is 8 bytes and an `int` argument leaves the upper half of the register (or stack slot)
undefined: the called function then uses a wrong address. The same for return values: a caller that expects a
pointer from a function defined to return `s32`.

This reads every function definition (game C and the port's own func_XXXXXXXX), and for every call of one in the
game code, compares the declaration the caller sees with the definition:
  - argument i: the definition takes a pointer, the caller's declaration doesn't say so (no prototype, `()`,
    or a number type) -> wrap the argument in PC_ARGP() (include/common.h)
  - return: the definition returns a number, the caller's declaration a pointer -> listed
usage: py tools/abi64.py [--fix]
"""
import glob, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mark_p32 import mask  # noqa: E402
from mark_calls import match_back  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FN = r"func_[0-9A-Fa-f]{8}\w*"
NUM = r"(?:(?:unsigned|signed|const|volatile|register)\s+)*(?:s8|u8|s16|u16|s32|u32|int|short|char|long|unsigned|signed|size_t|OSPri|OSId|ALMicroTime)"


def split_args(s):
    out, depth, cur = [], 0, []
    start = 0
    for i, c in enumerate(s):
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "," and depth == 0:
            out.append((start, i))
            start = i + 1
    out.append((start, len(s)))
    return out


def kind(decl):
    """kind of a parameter / return declaration text: 'p' pointer, 'n' number, 'f' float, '?' other"""
    d = " ".join(decl.split())
    if not d or d == "void":
        return "v"
    if "*" in d or "[" in d:
        return "p"
    if re.search(r"\b(f32|f64|float|double)\b", d):
        return "f"
    if re.match(r"^%s\b" % NUM, d) or re.match(r"^(enum\s+)?\w+\s*\w*$", d) and re.search(r"\b(s8|u8|s16|u16|s32|u32|int|short|char|long|unsigned|signed)\b", d):
        return "n"
    return "?"


def sig_of(params_text):
    """list of parameter kinds, or None for `()` (no prototype)"""
    t = params_text.strip()
    if t == "":
        return None
    if t == "void":
        return []
    return [kind(params_text[a:b]) for a, b in split_args(params_text)]


def ret_kind(before):
    """kind of the return type in the text before a function name"""
    m = re.search(r"([\w\s\*]*?)\s*$", before)
    t = m.group(1) if m else ""
    t = re.sub(r"\b(extern|static|inline|__inline)\b", " ", t)
    return "p" if "*" in t else kind(t.strip().split("\n")[-1] if t.strip() else "int")


def definitions():
    """name -> (param kinds, return kind) from function definitions (game C files and port/src)"""
    defs = {}
    files = glob.glob(os.path.join(ROOT, "src", "*", "*.c")) + glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))
    drafts = {os.path.basename(f) for f in glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))}
    files = [f for f in files if not (os.sep + "src" + os.sep in f and os.path.basename(f) in drafts)]
    files += glob.glob(os.path.join(ROOT, "port", "src", "*.c")) + glob.glob(os.path.join(ROOT, "port", "src", "*.cpp"))
    for f in files:
        m = mask(open(f, encoding="utf-8", errors="replace").read())
        for d in re.finditer(r"(?:^|[;}\s])((?:[\w\*]+\s+|\*\s*)+?)\**\s*(%s)\s*\(([^()]*)\)\s*\{" % FN, m):
            name = d.group(2)
            ret = ret_kind(d.group(1) + ("*" if m[d.end(1):d.start(2)].count("*") else ""))
            defs[name.upper()] = (sig_of(d.group(3)), ret, os.path.relpath(f, ROOT))
    return defs


def visible(m, name, at):
    """the caller's last declaration (or definition) of name before position at: (params, ret) or None"""
    best = None
    for d in re.finditer(r"((?:[\w\*]+\s+|\*\s*)+?)\**\s*\b%s\s*\(([^()]*)\)\s*[;{,]" % re.escape(name), m[:at]):
        star = "*" if "*" in m[d.end(1):d.start(2)] else ""
        best = (sig_of(d.group(2)), ret_kind(d.group(1) + star))
    return best


def fix_defs(protos):
    """--fix-defs: the definition's pointer parameter becomes P32 (`T *P32 name`): the function then reads only the
    low 4 bytes of the argument and widens them with zero extension, whatever the caller's declaration said"""
    want = {}
    for p in set(protos):
        m = re.search(r": (func_\w+) arg (\d+) declared \w here, a pointer in (\S+?)(?: \(STACK\))?$", p)
        want.setdefault((m.group(3), m.group(1)), set()).add(int(m.group(2)) - 1)
    done = 0
    for (rel, name), idxs in sorted(want.items()):
        path = os.path.join(ROOT, rel)
        s = open(path, encoding="utf-8", newline="").read()
        m = mask(s)
        d = None
        for d in re.finditer(r"\b%s\s*\(([^()]*)\)\s*\{" % re.escape(name), m):
            break
        if not d:
            print("fix-defs: no definition found:", rel, name)
            continue
        base = d.start(1)
        parts = split_args(d.group(1))
        for i in sorted(idxs, reverse=True):
            a, b = parts[i]
            text = s[base + a:base + b]
            if "P32" in text:
                continue
            star = text.rfind("*")
            if star < 0 or "[" in text or "(" in text:
                print("fix-defs: by hand:", rel, name, "param", i + 1, text.strip())
                continue
            s = s[:base + a + star + 1] + " P32 " + s[base + a + star + 1:].lstrip(" ")
            done += 1
        open(path, "w", encoding="utf-8", newline="").write(s)
    print("fix-defs: %d parameters marked P32" % done)


def close_paren(m, o):
    """m[o] is '(': index of its ')'"""
    depth = 0
    for j in range(o, len(m)):
        if m[j] == "(":
            depth += 1
        elif m[j] == ")":
            depth -= 1
            if depth == 0:
                return j
    return -1


def param_pointer_at(text):
    """where a parameter's own (outermost) pointer level ends: just after its last '*' (`T **p` -> after the
    second), or for a function pointer `R (*name)(..)` after the '*' inside the first parentheses. None if the
    parameter is not a pointer (or an array, done by hand)"""
    fp = re.match(r"([^()]*\(\s*\*)", text)
    if fp and re.search(r"\)\s*\(", text):
        return fp.end()
    if "(" in text or "[" in text or "*" not in text:
        return None
    return text.rfind("*") + 1


def param_name(text):
    fp = re.search(r"\(\s*\*\s*(?:__uptr\s*)?(?:P32\s*)?(\w+)\s*\)", text)
    if fp:
        return fp.group(1)
    n = re.search(r"(\w+)\s*$", text)
    return n.group(1) if n else None


def mark_all_defs():
    """--all-defs: every pointer parameter of every func_XXXXXXXX definition (game C and the port's own) becomes
    P32. The game's declarations often don't match its definitions (no prototype, s32 for an address); a P32
    parameter reads only the low 4 bytes, so every caller is right whatever it declared. Costs at most a 32-bit
    register move. Function-pointer and array parameters are listed for a person."""
    files = glob.glob(os.path.join(ROOT, "src", "*", "*.c")) + glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))
    files += glob.glob(os.path.join(ROOT, "port", "src", "*.c")) + glob.glob(os.path.join(ROOT, "port", "src", "*.cpp"))
    done = 0
    for path in sorted(files):
        s = open(path, encoding="utf-8", newline="").read()
        m = mask(s)
        edits = []
        for d in re.finditer(r"\b%s\s*\(" % FN, m):
            o = d.end() - 1
            c = close_paren(m, o)
            if c < 0 or not re.match(r"\s*\{", m[c + 1:]):
                continue  # a call or a declaration, not a definition
            plist = m[o + 1:c]
            if not plist.strip() or plist.strip() == "void" or "..." in plist:
                continue  # (a variadic function's va_start needs its parameters where the caller put them)
            j, depth = c + 1 + m[c + 1:].index("{"), 0
            b0 = j
            while j < len(m):
                if m[j] == "{":
                    depth += 1
                elif m[j] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            body = m[b0:j]
            base = o + 1
            for a, b in split_args(plist):
                text = m[base + a:base + b]
                at = param_pointer_at(text)
                if at is None:
                    if "[" in text or re.search(r"\b(MtxF|Mtx)\b", text):
                        print("all-defs: by hand:", os.path.relpath(path, ROOT), " ".join(text.split()))
                    continue
                if re.match(r"\s*(__uptr\s*)?P32\b", text[at:]):
                    continue  # already 4 bytes
                pn = param_name(text)
                # its address is taken (&p is a T **; not `a && p`, not `a & p`): it stays a full pointer
                if pn and re.search(r"(?<![\w)\]&])&(?!&)\s*%s\b(?!\s*(->|\.|\[))" % pn, body):
                    continue
                edits.append(base + a + at)
        for e in sorted(edits, reverse=True):
            s = s[:e] + " P32 " + s[e:].lstrip(" ")
        if edits:
            open(path, "w", encoding="utf-8", newline="").write(s)
            done += len(edits)
    print("all-defs: %d parameters marked P32" % done)


def strip_argp():
    """--strip-argp: remove the call-site PC_ARGP() wraps (replaced by P32 parameters)"""
    files = glob.glob(os.path.join(ROOT, "src", "*", "*.c")) + glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))
    n = 0
    for path in files:
        s = open(path, encoding="utf-8", newline="").read()
        if "PC_ARGP(" not in s:
            continue
        while True:
            i = s.find("PC_ARGP(")
            if i < 0:
                break
            j, depth = i + 7, 0
            while True:
                if s[j] == "(":
                    depth += 1
                elif s[j] == ")":
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            s = s[:i] + s[i + 8:j] + s[j + 1:]
            n += 1
        open(path, "w", encoding="utf-8", newline="").write(s)
    print("strip-argp: %d wraps removed" % n)


DECL_WORDS = r"(?:extern\s*\"[^\"]*\"\s*)?(?:[A-Za-z_]\w*[\s\*]*)+"
NOT_TYPES = {"return", "case", "else", "goto", "do", "sizeof", "if", "while", "for", "switch"}


def mark_returns(dry):
    """--ret: every declaration and definition of a func_XXXXXXXX that returns a pointer says `T *P32 func_..(`.
    A caller then reads only the low 4 bytes of the return value (widened with zero extension), so a function
    that returns an address as an s32 (upper half undefined, sign-extended for the game's 0x8/0x9 addresses) is
    read right. Expressions that look alike (`x = *func_(..)`, `a * func_(..)`) are left alone."""
    files = glob.glob(os.path.join(ROOT, "src", "*", "*.c")) + glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))
    files += glob.glob(os.path.join(ROOT, "include", "*.h"))
    for ext in ("c", "cpp", "h"):
        files += glob.glob(os.path.join(ROOT, "port", "src", "*." + ext))
    total = 0
    for path in sorted(files):
        s = open(path, encoding="utf-8", newline="").read()
        m = mask(s)
        edits = []
        for c in re.finditer(r"\*(\s*)(%s)\s*\(" % FN, m):
            st = max(m.rfind(ch, 0, c.start()) for ch in ";{}") + 1
            pre = m[st:c.start()]
            if "#" in pre:
                pre = pre[pre.rfind("\n") + 1:]
            words = set(re.findall(r"[A-Za-z_]\w*", pre))
            if words & NOT_TYPES or "=" in pre or not pre.strip():
                continue
            head = pre
            if "," in pre:  # a declarator list: `T f(..), *func_(`; the commas at depth 0 split it
                depth, cut = 0, None
                for i, ch in enumerate(pre):
                    if ch == "(":
                        depth += 1
                    elif ch == ")":
                        depth -= 1
                    elif ch == "," and depth == 0 and cut is None:
                        cut = i
                if depth != 0 or cut is None:
                    continue
                head = pre[:cut]
                head = re.sub(r"[\s\*]*[A-Za-z_]\w*\s*\([^()]*\)\s*$", "", head)  # drop the first declarator
            if not re.fullmatch(r"\s*%s\s*" % DECL_WORDS, head.replace("(", " (") if "," in pre else head):
                continue
            edits.append((c.start(), c.end(1)))
        if edits:
            for a, b in sorted(edits, reverse=True):
                s = s[:a] + "*P32 " + s[b:]
            if not dry:
                open(path, "w", encoding="utf-8", newline="").write(s)
            total += len(edits)
            print("%s: %d" % (os.path.relpath(path, ROOT), len(edits)))
    print("ret: %d pointer return types marked P32%s" % (total, " (dry run)" if dry else ""))


def main():
    if "--ret" in sys.argv:
        return mark_returns("--dry" in sys.argv)
    if "--all-defs" in sys.argv:
        return mark_all_defs()
    if "--strip-argp" in sys.argv:
        return strip_argp()
    fix = "--fix" in sys.argv
    defs = definitions()
    flagged = 0
    rets, protos = [], []
    files = glob.glob(os.path.join(ROOT, "src", "*", "*.c")) + glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))
    for f in sorted(files):
        s = open(f, encoding="utf-8", newline="").read()
        m = mask(s)
        edits = []
        for c in re.finditer(r"\b(%s)\s*\(" % FN, m):
            name = c.group(1)
            if name.upper() not in defs:
                continue
            # a declaration or definition, not a call: preceded by a type
            before = m[max(0, c.start() - 40):c.start()]
            if re.search(r"(\b(void|s8|u8|s16|u16|s32|u32|f32|f64|int|char|short|long|unsigned|signed|extern|static)|[A-Z]\w*|\*)\s*$", before) \
                    and not re.search(r"\b(return|else|case)\s*$", before):
                continue
            dp, dr, df = defs[name.upper()]
            vis = visible(m, name, c.start())
            vp, vr = vis if vis else (None, "n")
            open_ = c.end() - 1
            close = match_back(m[::-1], 0)  # placeholder (unused)
            depth, j = 0, open_
            while j < len(m):
                if m[j] == "(":
                    depth += 1
                elif m[j] == ")":
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            args = m[open_ + 1:j]
            if dp:
                parts = split_args(args) if args.strip() else []
                for i, (a, b) in enumerate(parts):
                    if i >= len(dp) or dp[i] != "p":
                        continue
                    if vp is not None and i < len(vp) and vp[i] == "p":
                        continue
                    text = s[open_ + 1 + a:open_ + 1 + b]
                    if vp is not None and i < len(vp) and vp[i] != "?":
                        # a prototype that says number: PC_ARGP would be converted back; the declaration is wrong
                        protos.append("%s:%d: %s arg %d declared %s here, a pointer in %s%s"
                                      % (os.path.relpath(f, ROOT), s.count("\n", 0, c.start()) + 1, name, i + 1,
                                         vp[i], df, " (STACK)" if i >= 4 else ""))
                        continue
                    if "PC_ARGP(" in text or text.strip() in ("0", "NULL"):
                        continue
                    lead = len(text) - len(text.lstrip())
                    trail = len(text.rstrip())
                    edits.append((open_ + 1 + a + lead, open_ + 1 + a + trail))
                    flagged += 1
                    if not fix:
                        print("%s:%d: %s arg %d (%s) is a pointer in %s" % (os.path.relpath(f, ROOT), s.count("\n", 0, c.start()) + 1,
                                                                        name, i + 1, " ".join(text.split())[:50], df))
            if dr in ("n", "?") and vr == "p":
                rets.append("%s:%d: %s returns a number (%s) but is declared returning a pointer here"
                            % (os.path.relpath(f, ROOT), s.count("\n", 0, c.start()) + 1, name, df))
        if fix and edits:
            for a, b in sorted(set(edits), reverse=True):
                s = s[:a] + "PC_ARGP(" + s[a:b] + ")" + s[b:]
            open(f, "w", encoding="utf-8", newline="").write(s)
    for r in sorted(set(rets)) + sorted(set(protos)):
        print(r)
    if "--fix-defs" in sys.argv:
        fix_defs(protos)
    print("abi64: %d arguments whose prototype says number where the function takes a pointer" % len(set(protos)))
    print("abi64: %d pointer arguments passed through a declaration that doesn't say pointer%s; %d return mismatches"
          % (flagged, " (wrapped)" if fix else "", len(set(rets))))


if __name__ == "__main__":
    main()
