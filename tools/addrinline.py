"""addrinline.py FILE: for each `v = &EXPR;` statement (EXPR without calls), try deleting it and writing
`&EXPR` in place of v's uses up to v's next assignment (or the end of the enclosing block). Keeps any
rewrite that lowers the metric (VT_TOOL, default adiff.py). Origin: 80140284 matched once m2c's
`pb = &old; pa = &o->pos;` temporaries were folded straight into the call arguments."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
L = open(path, encoding="utf-8").read().split("\n")
tmp = f[:-2] + "__tmpa%d.c" % os.getpid()
AS = re.compile(r"^(\s*)(?:(.*?;)\s*)?([a-z_]\w*) = (&[^;(){}]+);(.*)$")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


GOTO = re.compile(r"\bgoto\b|^\s*[A-Za-z_]\w*:\s*$")
DECL = re.compile(r"^\s+(?:const |volatile |unsigned |signed |struct \w+ )*[A-Za-z_]\w*[\s\*]+[\w\s\*,\[\]]*;\s*$")


def rewrite(ls, i, v, e):
    """None when unsafe: v must be dead once the substitution region ends (region = up to an
    unconditional same-depth reassignment of v, or the end of v's block with no later read)."""
    wv0 = re.compile(r"(?<![.>\w])%s\b" % re.escape(v))
    if any(wv0.search(x) and not DECL.match(x) for x in ls[:i] if not x.startswith(("typedef", "#", "extern"))):
        return None  # read earlier (possibly loop-carried): keep it
    out = list(ls)
    m = AS.match(out[i])
    rest = ((m.group(2) or "") + m.group(5)).strip()
    out[i] = (m.group(1) + rest) if rest else None
    depth = 0
    wv = re.compile(r"(?<![.>\w])%s\b" % re.escape(v))
    asg = re.compile(r"(?<![=!<>])\b%s\s*=(?!=)" % re.escape(v))
    for k in range(i + 1, len(out)):
        line = out[k]
        if GOTO.search(line):
            return None
        if asg.search(line):
            if depth == 0 and re.match(r"^\s*%s = " % re.escape(v), line) and not wv.search(line.split("=", 1)[1]) \
                    and not re.match(r"^\s*(for|while|do)\b", line.strip()):
                break
            return None  # conditional / compound reassignment: v may still be live afterwards
        out[k] = wv.sub(lambda _: "(" + e + ")", line)
        depth += line.count("{") - line.count("}")
        if depth < 0:
            if any(wv.search(x) for x in ls[k + 1:]):
                return None
            break
    return [x for x in out if x is not None]


best = score(L)
print("base", best, flush=True)
improved = True
while improved and best > 0:
    improved = False
    for i in range(len(L)):
        m = AS.match(L[i])
        if not m:
            continue
        v, e = m.group(3), m.group(4).strip()
        if v in set(re.findall(r"\b[a-z_]\w*\b", " ".join(x for x in L if x.lstrip().startswith("#define")))):
            continue
        t = rewrite(L, i, v, e)
        if t is None:
            continue
        s = score(t)
        if s < best:
            best, L, improved = s, t, True
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
            print(best, "inlined", v, flush=True)
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
