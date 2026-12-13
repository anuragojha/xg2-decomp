"""mark_p32.py: mark the pointers the game keeps in memory with P32 (docs/PORT_64BIT.md).

Adds P32 (include/common.h: nothing on the N64, a 4-byte pointer in the 64-bit PC build) to
  - pointer fields of struct/union bodies:          T *p;          -> T *P32 p;
                                                    T **pp;        -> T *P32 *P32 pp;
  - function-pointer fields:                        void (*f)(..); -> void (*P32 f)(..);
  - file-scope object declarations (globals, extern ones included, typedefs of pointer types), not prototypes.
Locals, parameters and casts are left alone: `T **` locals that walk stored pointers and `*(T **)` casts are
listed for a person to decide (a T ** can just as well point at a local).

The N64 build can't change (P32 is empty there); run tools/build.py after each batch anyway, and
tools/layout64.py to see what is still different in the 64-bit build.

usage: py tools/mark_p32.py [--dry] [--all] FILE ...
"""
import re, sys

ID = r"[A-Za-z_]\w*"


def mask(s):
    """s with comments, strings, char literals and preprocessor lines blanked (same length)"""
    out = list(s)
    i, n = 0, len(s)
    while i < n:
        if s.startswith("/*", i):
            j = s.find("*/", i + 2)
            j = n if j < 0 else j + 2
        elif s.startswith("//", i):
            j = s.find("\n", i)
            j = n if j < 0 else j
        elif s[i] in "\"'":
            q, j = s[i], i + 1
            while j < n and s[j] != q:
                j += 2 if s[j] == "\\" else 1
            j += 1
        elif s[i] == "#" and (i == 0 or s[s.rfind("\n", 0, i) + 1:i].strip() == ""):
            j = i
            while j < n:  # to the end of the line, following backslash continuations
                e = s.find("\n", j)
                if e < 0:
                    j = n
                    break
                if s[e - 1] == "\\":
                    j = e + 1
                    continue
                j = e
                break
        else:
            i += 1
            continue
        for k in range(i, min(j, n)):
            if out[k] != "\n":
                out[k] = " "
        i = j
    return "".join(out)


def statements(m):
    """(start, end, kind) of every declaration statement: kind 'field' inside struct/union bodies, 'top' at
    file scope. Function bodies are skipped."""
    out = []
    stack = []  # per open brace: 'agg' (struct/union/enum body), 'fn' (anything else: a function body ...)
    start = 0
    for i, ch in enumerate(m):
        if ch == "{":
            head = m[start:i]
            kind = "agg" if re.search(r"\b(struct|union|enum)\b[^;{}()]*$", head) else "fn"
            if not stack or stack[-1] == "agg":
                if kind == "agg":
                    stack.append("agg")
                    start = i + 1
                    continue
            stack.append(kind if not stack or stack[-1] == "agg" else "fn")
            start = i + 1
        elif ch == "}":
            top = stack.pop() if stack else None
            if top == "fn" and (not stack or stack[-1] == "agg"):
                start = i + 1  # after a function body (or an initialiser) a new statement begins
            elif top == "agg":
                start = i + 1
                # the declarators after an aggregate's closing brace belong to the enclosing statement
                out.append((i + 1, None, "after"))
        elif ch == ";":
            if all(k == "agg" for k in stack):
                out.append((start, i, "field" if stack else "top"))
            start = i + 1
    # resolve "after" markers: the text between a closing brace and the next ';' is the declarators of the
    # enclosing statement (typedef struct {...} NAME, *PNAME;)
    res = []
    for a, b, k in out:
        if k != "after":
            res.append((a, b, k))
    return res


def mark_statement(m, a, b, kind, edits, notes):
    st = m[a:b]
    if not st.strip() or "P32" in st:
        return
    head = st.lstrip()
    # array sizes may hold parenthesised arithmetic: blank them (same length) so '(' means a declarator
    st = re.sub(r"\[[^\]]*\]", lambda x: "[" + " " * (len(x.group(0)) - 2) + "]", st)
    # function pointers and pointers to arrays: (*name) / (*name[N]) followed by an argument list or [N]
    fp = list(re.finditer(r"\(\s*(\*+)\s*(%s)\s*(\[[^\]]*\]\s*)*\)\s*[\(\[]" % ID, st))
    if fp:
        for f in fp:
            edits.append((a + f.start(1), a + f.end(1), "".join("*P32 " for _ in f.group(1)).rstrip()))
        return
    if "(" in st:
        if kind == "top":
            return  # a prototype (or something else that is not an object)
        notes.append("unhandled field: " + " ".join(st.split())[:100])
        return
    if kind == "top" and not re.search(r"\b(extern|static|typedef)\b", head) and not re.match(
            r"\s*(const\s+|volatile\s+)*(struct\s+|union\s+)?%s\b" % ID, st):
        return
    for d in re.finditer(r"(\*+)(\s*)(?:const\s+|volatile\s+)*(%s)\s*(?=[\[,=;]|$)" % ID, st):
        if d.group(3) in ("P32",):
            continue
        edits.append((a + d.start(1), a + d.end(1), "".join("*P32 " for _ in d.group(1)).rstrip()))


def process(path, dry):
    s = open(path, encoding="utf-8", newline="").read()
    m = mask(s)
    # a statement ends at ';': the masked text has no comments or strings, so this is safe
    edits, notes = [], []
    for a, b, kind in statements(m):
        mark_statement(m, a, b, kind, edits, notes)
    # block-scope extern declarations (inside function bodies) name globals too
    starts = {a for a, _, _ in edits}
    for x in re.finditer(r"\bextern\b[^;(){}]*;", m):
        sub = []
        mark_statement(m, x.start(), x.end() - 1, "top", sub, notes)
        edits += [e for e in sub if e[0] not in starts]
    # T ** everywhere else (locals, parameters, casts, sizeof): in game code these point at stored pointers
    # (struct fields, global tables), so the inner level is P32: T *P32 *. Where one points at a local
    # pointer instead (&local), the 64-bit build's warnings show the mismatch and that local becomes P32 too.
    done = set()
    for a, b, _ in edits:
        done.update(range(a, b))
    for c in re.finditer(r"(?<![\w*])((?:struct\s+|union\s+)?%s)(\s*)(\*)(\s*)(\*)(?!\s*P32)" % ID, m):
        if c.group(1) in ("return", "sizeof", "else", "case", "goto") or c.start(3) in done or c.start(5) in done:
            continue
        # a multiplication (a * *p) looks the same: only after a type-like context
        before = m[max(0, c.start() - 2):c.start()].rstrip()
        after = m[c.end():c.end() + 40]
        if not (re.match(r"\s*(%s\s*[;,=)\[]|[),])" % ID, after) and (before.endswith(("(", ",", ";", "{", "}")) or before == "" or re.search(r"(^|[\s;{}(,])(const|static|extern|register|volatile)\s*$", m[max(0, c.start() - 12):c.start()]))):
            continue
        edits.append((c.start(3), c.end(3), "*P32"))
        notes.append("T ** -> T *P32 *: line %d: %s" % (s.count("\n", 0, c.start()) + 1, " ".join(s[c.start():c.end() + 12].split())))
    if not edits:
        return 0, notes
    out, last = [], 0
    for a, b, t in sorted(edits):
        out.append(s[last:a])
        # keep a space between the marked stars and the name
        out.append(t + ("" if s[b:b + 1].isspace() else " "))
        last = b
        while last < len(s) and s[last] == " " and out[-1].endswith(" "):
            last += 1
    out.append(s[last:])
    if not dry:
        open(path, "w", encoding="utf-8", newline="").write("".join(out))
    return len(edits), notes


def main():
    dry = "--dry" in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith("--")]
    if "--all" in sys.argv:  # every game C file and header (matched code, drafts, include/)
        import glob, os
        root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
        for pat in ("src/**/*.c", "src/**/*.h", "port/drafts/*.c", "include/**/*.h"):
            files += sorted(glob.glob(os.path.join(root, pat), recursive=True))
    total = 0
    for f in files:
        n, notes = process(f, dry)
        total += n
        if n or notes:
            print("%s: %d marked" % (f, n))
            for x in notes:
                print("    " + x)
    print("mark_p32: %d pointers marked in %d files%s" % (total, len(files), " (dry run)" if dry else ""))


if __name__ == "__main__":
    main()
