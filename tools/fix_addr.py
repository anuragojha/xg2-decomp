"""fix_addr.py: wrap the 32-bit signed numbers the game turns into addresses in PC_ADDR() (docs/PORT_64BIT.md).

Reads port/build64/warn64.txt (tools/warn64.py): C4312 (a cast from int/s32 to a pointer) and C4047 (an
int/s32 assigned or passed where a pointer goes). PC_ADDR (include/common.h) is nothing on the N64 (only
parentheses, so the ROM can't change: tools/build.py checks) and (u32) on PC, so the 64-bit build widens with
zero extension. What it can't parse is listed for a person.
usage: py tools/fix_addr.py [--dry]
"""
import os, re, sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ID = r"[A-Za-z_]\w*"


def skip_group(s, i):
    """s[i] is '(' or '[': index after the matching close"""
    depth = 0
    while i < len(s):
        if s[i] in "([":
            depth += 1
        elif s[i] in ")]":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    return -1


def unary_end(s, i):
    """end of the unary expression starting at s[i] (casts, prefix operators, a primary, postfix operators)"""
    while s[i] in " \t":
        i += 1
    if s[i] in "*&-~!+":
        return unary_end(s, i + 1)
    if s[i] == "(":
        j = skip_group(s, i)
        inner = s[i + 1:j - 1]
        if re.fullmatch(r"\s*(const\s+|volatile\s+|unsigned\s+|signed\s+|struct\s+|union\s+)*%s[\s*]*(P32[\s*]*)*" % ID, inner) \
                and not re.fullmatch(r"\s*%s\s*" % ID, inner):
            return unary_end(s, j)  # a cast: its operand follows
        i = j
    else:
        m = re.match(r"%s|0[xX][0-9A-Fa-f]+[uUlL]*|\d+[uUlL]*" % ID, s[i:])
        if not m:
            return -1
        i += m.end()
    while True:  # postfix operators
        k = i
        while k < len(s) and s[k] in " \t":
            k += 1
        if k < len(s) and s[k] in "([":
            i = skip_group(s, k)
        elif s.startswith("->", k) or (k < len(s) and s[k] == "." and not s[k + 1:k + 2].isdigit()):
            m = re.match(r"(->|\.)\s*%s" % ID, s[k:])
            i = k + m.end()
        else:
            return i


def expr_end(s, i):
    """end of an assignment's right side / a function argument: up to ',' ';' or ')' at depth 0"""
    depth = 0
    while i < len(s):
        c = s[i]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            if depth == 0:
                return i
            depth -= 1
        elif c in ",;" and depth == 0:
            return i
        i += 1
    return -1


def main():
    dry = "--dry" in sys.argv
    todo = defaultdict(list)
    manual = []
    for l in open(os.path.join(ROOT, "port", "build64", "warn64.txt")):
        m = re.match(r"(.*?)\((\d+),(\d+)\): warning (C4312|C4047): '([^']*)'", l)
        if m:
            todo[os.path.join(ROOT, m.group(1))].append((int(m.group(2)), int(m.group(3)), m.group(4), m.group(5), l.strip()))
    for path, items in sorted(todo.items()):
        s = open(path, encoding="utf-8", newline="").read()
        offs = [0]
        for x in s.split("\n"):
            offs.append(offs[-1] + len(x) + 1)
        spans = []
        for line, col, code, what, text in items:
            p = offs[line - 1] + col - 1
            a = b = -1
            if code == "C4312" and s[p] == "(":
                j = skip_group(s, p)
                a = j
                while s[a] in " \t":
                    a += 1
                b = unary_end(s, a)
            elif code == "C4047" and what in ("=", "initializing", "return"):
                a = p
                if what == "initializing" and s[a] != "=":  # the column may be the declarator's name
                    e = re.match(r"[^=;,]*=(?!=)", s[a:])
                    a += e.end() - 1 if e else 0
                if s[a] == "=":
                    a += 1
                elif s.startswith("return", a):
                    a += 6
                while s[a] in " \t":
                    a += 1
                b = expr_end(s, a)
            elif code == "C4047" and what == "function":
                # MSVC's column can point inside the argument (at '->'): back up to its start
                a, depth = p, 0
                while a > 0:
                    c = s[a - 1]
                    if c in ")]":
                        depth += 1
                    elif c in "([":
                        if depth == 0:
                            break
                        depth -= 1
                    elif c == "," and depth == 0:
                        break
                    a -= 1
                while s[a] in " \t":
                    a += 1
                b = expr_end(s, a)
            if a < 0 or b < 0 or b <= a or s[a:b].lstrip().startswith("PC_ADDR(") or "\n" in s[a:b] and b - a > 400:
                manual.append(text)
                continue
            while s[b - 1] in " \t\n":
                b -= 1
            spans.append((a, b))
        # nested spans (a cast inside a cast): only the innermost this pass; run warn64 + fix_addr again
        spans = sorted(set(spans))
        spans = [x for x in spans if not any(y != x and x[0] <= y[0] and y[1] <= x[1] for y in spans)]
        for a, b in sorted(spans, reverse=True):
            s = s[:a] + "PC_ADDR(" + s[a:b] + ")" + s[b:]
        print("%s: %d wrapped" % (os.path.relpath(path, ROOT), len(set(spans))))
        if not dry:
            open(path, "w", encoding="utf-8", newline="").write(s)
    for x in manual:
        print("manual: " + x)


if __name__ == "__main__":
    main()
