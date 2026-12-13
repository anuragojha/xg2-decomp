"""fmtlines.py FILE: split one-line (m2c-joined) C into one statement per line, indented by brace depth,
so the line-based search tools (permsearch, adjswap, insertsearch, storeorder) can work on it.
Only the function bodies are touched: lines starting a top-level declaration keep their text.
Splits after ';' and '{' and before '}' when not inside parentheses, strings or comments."""
import re, sys


def fmt(src):
    out, line, depth, par = [], "", 0, 0
    i, n = 0, len(src)
    instr = None
    while i < n:
        c = src[i]
        if instr:
            line += c
            if c == "\\":
                line += src[i + 1]; i += 2; continue
            if c == instr:
                instr = None
            i += 1; continue
        if src.startswith("/*", i):
            j = src.index("*/", i) + 2
            line += src[i:j]; i = j; continue
        if src.startswith("//", i) or (c == "#" and line.strip() == ""):
            j = src.find("\n", i)
            j = n if j < 0 else j
            if line.strip():
                out.append("    " * depth + line.strip())
            out.append(src[i:j]); line = ""; i = j + 1; continue
        if c in "\"'":
            instr = c; line += c; i += 1; continue
        if c == "\n":
            line += " "; i += 1; continue
        if c == "(":
            par += 1
        elif c == ")":
            par -= 1
        if par == 0 and c == "{":
            line += "{"
            out.append("    " * depth + line.strip()); line = ""; depth += 1; i += 1; continue
        if par == 0 and c == "}":
            if line.strip():
                out.append("    " * depth + line.strip())
            depth -= 1
            line = "}"
            # keep "} else", "} while (..);" on the same line
            k = i + 1
            while k < n and src[k] == " ":
                k += 1
            if src.startswith("else", k) or src.startswith("while", k):
                line += " "; i = k; continue
            if k < n and src[k] == ";":
                line += ";"; k += 1
            out.append("    " * depth + line.strip()); line = ""; i = k; continue
        if par == 0 and c == ";":
            line += ";"
            out.append("    " * depth + line.strip()); line = ""; i += 1; continue
        line += c
        i += 1
    if line.strip():
        out.append(line.strip())
    # merge a label ("name:") written alone back as its own line already; drop empty lines
    return "\n".join(x for x in out if x.strip()) + "\n"


if __name__ == "__main__":
    p = sys.argv[1]
    s = open(p, encoding="utf-8").read()
    open(p, "w", encoding="utf-8", newline="\n").write(fmt(s))
