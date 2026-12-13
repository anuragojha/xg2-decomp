"""Greedy adjacent-line swap search (statements and declarations).
usage: swapsearch.py FILE.c [rounds]
Splits one-line drafts into one statement per line first, then swaps each pair of
adjacent simple lines (same indent, both end in ';', no braces) and keeps any swap that
lowers tools/adiff.py's aligned diff count. Declaration swaps change pseudo order (spill
slots, register ties). Writes the result back only on improvement (original kept as
FILE.c.orig)."""
import os, re, subprocess, sys, shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable
f = sys.argv[1]
rounds = int(sys.argv[2]) if len(sys.argv) > 2 else 2


def score(text):
    tmp = f[:-2] + "_ss.c"
    open(tmp, "w", newline="\n").write(text)
    r = subprocess.run([PY, os.path.join(ROOT, "tools", "adiff.py"), tmp], cwd=ROOT,
                       capture_output=True, text=True)
    out = r.stdout + r.stderr
    os.remove(tmp)
    if "MATCH" in out:
        return 0
    m = re.search(r"aligned diff count: (\d+)", out)
    if not m:
        return 10**9
    return int(m.group(1))


def split_stmts(text):
    """Put each statement / brace on its own line (only used for dense drafts)."""
    out, depth, par, i, line = [], 0, 0, 0, ""
    in_str = None
    while i < len(text):
        c = text[i]
        if in_str:
            line += c
            if c == "\\":
                line += text[i + 1]
                i += 1
            elif c == in_str:
                in_str = None
        elif c in "\"'":
            in_str = c
            line += c
        elif c == "(":
            par += 1
            line += c
        elif c == ")":
            par -= 1
            line += c
        elif c == ";" and par == 0:
            out.append("    " * depth + (line + ";").strip())
            line = ""
        elif c == "{" and par == 0:
            out.append("    " * depth + (line + "{").strip())
            line = ""
            depth += 1
        elif c == "}" and par == 0:
            if line.strip():
                out.append("    " * depth + line.strip())
            line = ""
            depth -= 1
            out.append("    " * depth + "}")
        elif c == "\n":
            if line.strip().startswith("#"):
                out.append(line.strip())
                line = ""
            else:
                line += " "
        else:
            line += c
        i += 1
    if line.strip():
        out.append(line.strip())
    return "\n".join(out) + "\n"


def simple(line):
    s = line.strip()
    return (s.endswith(";") and "{" not in s and "}" not in s and s.count(";") == 1
            and not s.startswith(("return", "break", "continue", "goto", "case", "default", "for", "typedef", "extern", "#")))


ASSIGN = re.compile(r"^\s*(.+?)\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)")
WORD = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


def lhs(line):
    """Written lvalue text of an assignment line, '' for a declaration without init,
    None for anything else (treated as a barrier)."""
    s = line.strip()
    m = ASSIGN.match(s)
    if not m or re.search(r"[<>!]$", m.group(1)):
        if "=" not in s and "(" not in s and "++" not in s and "--" not in s:
            return ""  # plain declaration
        return None
    t = m.group(1)
    t = re.sub(r"^(?:(?:s8|u8|s16|u16|s32|u32|f32|f64|Gfx|Vtx|[A-Z]\w*)\s*\**\s*)", "", t)
    return t.replace(" ", "")


def dependent(a, b):
    """True if swapping a and b could change data flow (one writes what the other
    reads or writes). Calls are barriers. A matching result is checked by bytes anyway,
    but a non-matching draft must stay semantically right."""
    call = re.compile(r"\b(?!if\b|while\b|sizeof\b)[A-Za-z_]\w*\s*\(")
    if call.search(a) or call.search(b):
        return True
    for x, y in ((a, b), (b, a)):
        w = lhs(x)
        if w is None:
            return True
        if w == "":
            continue
        ys = y.replace(" ", "")
        if WORD.fullmatch(w):
            if w in WORD.findall(y):
                return True
        elif w in ys or w.split("->")[0].split(".")[0].split("[")[0] + "=" in ys:
            return True
    return False


src = open(f).read()
work = src
if max(len(l) for l in src.split("\n")) > 400:
    work = split_stmts(src)
lines = work.split("\n")
base = score(src)
best = score(work)
print("start", base, "split", best, flush=True)
for rnd in range(rounds):
    improved = False
    for i in range(len(lines) - 1):
        a, b = lines[i], lines[i + 1]
        if not (simple(a) and simple(b)):
            continue
        if len(a) - len(a.lstrip()) != len(b) - len(b.lstrip()):
            continue
        if dependent(a, b):
            continue
        cand = lines[:i] + [b, a] + lines[i + 2:]
        s = score("\n".join(cand))
        if s < best:
            best = s
            lines = cand
            improved = True
            print(f"round {rnd} line {i + 1}: {best}", flush=True)
            if best == 0:
                break
    if not improved or best == 0:
        break
if best < base:
    shutil.copy(f, f + ".orig")
    open(f, "w", newline="\n").write("\n".join(lines))
    print("improved", base, "->", best)
else:
    print("no improvement", base)
