"""tempinline.py FILE: for each `v = EXPR;` statement (EXPR without calls/++/--/assignments), try
deleting it and substituting `(EXPR)` at v's reads. Default: exactly one read. TI_MULTI=1: two or
more reads and EXPR touches no memory (plain locals/literals only). Keeps a rewrite only if the
metric (VT_TOOL, default adiff.py) drops.

Safety (semantics must be preserved; a wrong rewrite can still lower the score):
  - v is not read anywhere before the statement (no loop-carried value);
  - the region after it ends at an unconditional, same-depth `v = ...;` (a `v = f(v)` RHS is part of
    the region) or at the end of v's block, after which v must never appear again;
  - a conditional/compound reassignment, a goto/label, or a loop header mentioning v rejects;
  - EXPR's operands are not written before the last substituted read, and if EXPR reads memory
    no call or memory store happens in between.
Origin: 800DF880 (u64 temp) / 80056424 (repeated quotient) / 800AD138 (call arg) improvements."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
MULTI = bool(os.environ.get("TI_MULTI"))
path = os.path.join(ROOT, f)
L = open(path, encoding="utf-8").read().split("\n")
tmp = f[:-2] + "__tmpt%d.c" % os.getpid()
AS = re.compile(r"^(\s*)([a-z_]\w*) = ([^;{}]+);\s*$")
ID = re.compile(r"\b[A-Za-z_]\w*\b")
GOTO = re.compile(r"\bgoto\b|^\s*[A-Za-z_]\w*:\s*$")
DECL = re.compile(r"^\s+(?:const |volatile |unsigned |signed |struct \w+ )*[A-Za-z_]\w*[\s\*]+[\w\s\*,\[\]]*;\s*$")
MEMW = re.compile(r"(->|\]|\*\s*\w+|\.\w+)\s*([-+*/|&^%]|<<|>>)?=(?!=)|\+\+|--")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def writes(line, v):
    return re.search(r"(?<![=!<>])\b%s\s*([-+*/|&^%%]|<<|>>)?=(?!=)" % re.escape(v), line) or \
        re.search(r"(\+\+|--)\s*%s\b|\b%s\s*(\+\+|--)" % (re.escape(v), re.escape(v)), line) or \
        re.search(r"&\s*%s\b" % re.escape(v), line)


def candidate(ls, i):
    m = AS.match(ls[i])
    if not m:
        return None
    ind, v, e = m.groups()
    e = e.strip()
    if v in MACRO_IDS:
        return None
    if re.search(r"\w\s*\(|\+\+|--|(?<![=!<>])=(?!=)|\?", e):
        return None
    if v in ID.findall(e):
        return None
    ids = set(x for x in ID.findall(e) if not re.match(r"^\d", x))
    # anything that is not a local/param (globals, macros) is memory a call may change
    mem = bool(re.search(r"->|\[|\.(?!\d)|\*", e)) or any(x not in LOCALS for x in ids)
    if MULTI and mem:
        return None
    wv = re.compile(r"(?<![.>\w])%s\b" % re.escape(v))
    body0 = next((k for k in range(i, -1, -1) if re.match(r"^\S.*\)\s*\{\s*$", ls[k])), 0)
    if any(wv.search(x) and not DECL.match(x) for x in ls[body0 + 1:i]):
        return None
    out = list(ls)
    depth, uses, last = 0, 0, None
    end_ok = False
    for k in range(i + 1, len(ls)):
        line = ls[k]
        st = line.strip()
        if GOTO.search(line):
            return None
        rm = re.match(r"^(\s*%s = )(.*)$" % re.escape(v), line)
        if rm:
            if depth != 0:
                return None  # conditional reassignment
            n = len(wv.findall(rm.group(2)))
            if n:
                out[k] = rm.group(1) + wv.sub(lambda _: "(" + e + ")", rm.group(2))
                uses += n
                last = k
            end_ok = True
            break
        if wv.search(line):
            if re.match(r"^(for|while|do|\} while)\b", st) or writes(line, v):
                return None
            uses += len(wv.findall(line))
            out[k] = wv.sub(lambda _: "(" + e + ")", line)
            last = k
        depth += line.count("{") - line.count("}")
        if depth < 0:
            if any(wv.search(x) for x in ls[k + 1:]):
                return None
            end_ok = True
            break
    if not end_ok or last is None:
        return None
    if (uses != 1) if not MULTI else (uses < 2):
        return None
    # operands unchanged up to the last read (the last read's own line may write them after reading)
    for k in range(i + 1, last):
        for x in ids:
            if writes(ls[k], x):
                return None
        if mem and (re.search(r"\w\s*\(", ls[k]) or MEMW.search(ls[k])):
            return None
    del out[i]
    return out


def find_locals(ls):
    out = set()
    for k, x in enumerate(ls):
        if re.match(r"^\S.*\)\s*\{\s*$", x) and not x.startswith(("typedef", "struct", "#")):
            sig = x[x.index("(") + 1:x.rindex(")")]
            out |= set(re.findall(r"(\w+)\s*(?:,|$)", sig))
            for y in ls[k + 1:]:
                if DECL.match(y):
                    out |= set(re.findall(r"\b([a-z_]\w*)\b\s*(?=[,;\[])", y.split(";")[0] + ";"))
    return out


LOCALS = find_locals(L)
MACRO_IDS = set(re.findall(r"\b[a-z_]\w*\b", " ".join(x for x in L if x.lstrip().startswith("#define"))))
best = score(L)
print("base", best, flush=True)
improved = True
tried = set()
while improved and best > 0:
    improved = False
    for i in range(len(L)):
        if L[i] in tried:
            continue
        t = candidate(L, i)
        if t is None:
            continue
        s = score(t)
        if s < best:
            print(best, "->", s, "inlined", L[i].strip(), flush=True)
            best, L, improved = s, t, True
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
            break
        tried.add(L[i])
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
