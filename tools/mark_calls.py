"""mark_calls.py: wrap every call through a function pointer in PC_FN() (docs/PORT_64BIT.md, include/common.h).

The 64-bit build's compilers load 8 bytes when calling straight through a 4-byte (P32) function pointer. A call
whose callee is not a plain function name goes through a pointer:
    o->fn(a)   s.fn(a)   tab[i](a)   (*o->fn)(a)   (*fp)(a)   D_80123456(a) (a pointer global)
and becomes  PC_FN(o->fn)(a)  ...  (*PC_FN(o->fn))(a). PC_FN of a normal pointer is the same pointer, so every
such call is wrapped. Nothing changes on the N64 (PC_FN(f) is (f)): tools/build.py checks.
Calls inside #define bodies are listed for a person.
usage: py tools/mark_calls.py [--dry] [--all] FILE ...
"""
import glob, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mark_p32 import mask  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ID = r"[A-Za-z_]\w*"
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "case", "do", "else", "goto", "defined"}


def match_back(m, j):
    """m[j] is ')' or ']': index of its opening bracket"""
    depth = 0
    while j >= 0:
        if m[j] in ")]":
            depth += 1
        elif m[j] in "([":
            depth -= 1
            if depth == 0:
                return j
        j -= 1
    return -1


def postfix_start(m, end):
    """start of the postfix expression ending just before m[end] (an id, ->id, .id, [..], (..) chain)"""
    i = end
    while True:
        k = i
        while k > 0 and m[k - 1] in " \t\n":
            k -= 1
        if k > 0 and m[k - 1] in ")]":
            o = match_back(m, k - 1)
            if m[k - 1] == ")":
                return o  # a parenthesised primary: the chain starts here
            i = o
            continue
        w = re.search(r"(%s)$" % ID, m[:k])
        if not w:
            return i
        i = w.start()
        k = i
        while k > 0 and m[k - 1] in " \t\n":
            k -= 1
        if m[k - 2:k] == "->":
            i = k - 2
        elif k > 0 and m[k - 1] == "." and not (k > 1 and m[k - 2].isdigit()):
            i = k - 1
        else:
            return i


AUDIO_FN_TYPES = ("ALVoiceHandler", "ALDMAproc", "ALDMANew", "ALCmdHandler", "ALSetParam", "ALSetFXParam",
                  "ALOscInit", "ALOscUpdate", "ALOscStop")  # port/src/audio_al.h


def fp_globals(m):
    """names declared as function pointers: `(*P32 name)(` / `(*name)(` at any level, arrays of them, and
    variables declared with a function-pointer typedef (`typedef s32 (*P32 DistFn)(..)`; DistFn f;)"""
    names = set(re.findall(r"\(\s*\*+\s*(?:P32\s*)?(%s)\s*(?:\[[^\]]*\]\s*)*\)\s*\(" % ID, m))
    types = set(re.findall(r"\btypedef\b[^;{}]*\(\s*\*+\s*(?:P32\s*)?(%s)\s*\)\s*\(" % ID, m)) | set(AUDIO_FN_TYPES)
    for t in types:
        for d in re.finditer(r"\b%s\b\s+([^;(){}]*);" % re.escape(t), m):
            names.update(re.findall(r"(?:^|,)\s*(%s)\s*(?:=[^,]*)?(?=,|$)" % ID, d.group(1)))
    return names - types


def process(path, dry):
    s = open(path, encoding="utf-8", newline="").read()
    m = mask(s)
    fps = fp_globals(m)
    edits, notes = [], []
    for c in re.finditer(r"\(", m):
        p = c.start()
        k = p
        while k > 0 and m[k - 1] in " \t\n":
            k -= 1
        if k == 0:
            continue
        prev = m[k - 1]
        if prev == ")":  # (*x)(...) or (cast)(...) or f(a)(b)
            o = match_back(m, k - 1)
            if re.search(r"\b(if|while|for|switch)\s*$", m[:o]):
                continue  # `if (cond) (...)`: the group is a condition, not a callee
            inner = m[o + 1:k - 1]
            st = re.match(r"\s*\*\s*", inner)
            if not st:
                # (o->fn)(args), (tab[i])(args): a parenthesised member / element (not a cast: those hold a type)
                pf = re.fullmatch(r"\s*(%s(?:\s*(?:->|\.)\s*%s|\s*\[[^\]]*\])+)\s*" % (ID, ID), inner)
                if pf and not re.search(r"\w$", s[:o]):  # (not PC_FN(...) itself, nor any f(...)(...))
                    edits.append((o + 1 + pf.start(1), o + 1 + pf.end(1)))
                continue
            a = o + 1 + st.end()
            b = k - 1
            while m[b - 1] in " \t\n":
                b -= 1
            if s[a:b].startswith("PC_FN(") or re.match(r"\*", s[a:b]):
                continue
            # the declarator of a function pointer looks the same: skip declarations
            before = m[:o].rstrip()
            if re.search(r"(\b(void|s8|u8|s16|u16|s32|u32|f32|f64|int|char|short|long|float|double|unsigned|signed|"
                         r"const|static|extern|typedef)|\b[A-Z]\w*|\*)$", before) and not before.endswith(("return", "=")):
                if not re.search(r"[=(,;{}]\s*$", before) or re.search(r"\b(void|s32|u32|int)\s*$", before):
                    continue
            edits.append((a, b))
        elif prev == "]" or (re.match(r"\w", prev) and re.search(r"(->|\.)\s*%s$" % ID, m[:k])):
            a = postfix_start(m, k)
            if a < 0 or s[a:k].startswith("PC_FN("):
                continue
            if prev == "]":  # an array declarator `T (*tab[4])(..)` or `name[3](`: skip declarations
                head = m[max(0, a - 40):a]
                if re.search(r"\(\s*\*+\s*(P32\s*)?$", head):
                    continue
            edits.append((a, k))
        elif re.match(r"\w", prev):
            w = re.search(r"(%s)$" % ID, m[:k])
            if w and w.group(1) in fps and w.group(1) not in KEYWORDS:
                before = m[:w.start()].rstrip()
                if before.endswith(("->", ".")) or re.search(r"\(\s*\*+\s*(P32\s*)?$", before):
                    continue
                edits.append((w.start(), k))
    # calls inside macro bodies (masked away): list them
    for d in re.finditer(r"(?m)^[ \t]*#[ \t]*define[^\n]*(?:\\\n[^\n]*)*", s):
        body = d.group(0)
        if re.search(r"(->\s*%s|\])\s*\(|\(\s*\*[^()]*\)\s*\(" % ID, body):
            notes.append("macro with a call through a pointer, line %d: %s" % (s.count("\n", 0, d.start()) + 1, " ".join(body.split())[:120]))
    edits = sorted(set(edits))
    edits = [e for e in edits if not any(f != e and f[0] <= e[0] and e[1] <= f[1] and (f[0], f[1]) != e for f in edits)] if False else edits
    out = s
    for a, b in sorted(edits, reverse=True):
        out = out[:a] + "PC_FN(" + out[a:b] + ")" + out[b:]
    if edits and not dry:
        open(path, "w", encoding="utf-8", newline="").write(out)
    return edits, notes, s


def main():
    dry = "--dry" in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith("--")]
    if "--all" in sys.argv:
        for pat in ("src/**/*.c", "src/**/*.h", "port/drafts/*.c", "include/**/*.h"):
            files += sorted(glob.glob(os.path.join(ROOT, pat), recursive=True))
    total = 0
    for f in files:
        edits, notes, s = process(f, dry)
        total += len(edits)
        if edits or notes:
            print("%s: %d calls" % (os.path.relpath(f, ROOT), len(edits)))
            if dry:
                for a, b in edits:
                    print("    %d: %s" % (s.count("\n", 0, a) + 1, " ".join(s[a:b + 30].split())[:90]))
            for n in notes:
                print("    " + n)
    print("mark_calls: %d calls wrapped in %d files%s" % (total, len(files), " (dry run)" if dry else ""))


if __name__ == "__main__":
    main()
