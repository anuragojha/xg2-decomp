"""unparam.py FILE [-j N] [--write]: try removing parameter-copy hacks.
Drafts collect `T y = y_A;` copies of a parameter (from the permuter or idiom.py's "param copy")
that may no longer pay off once other parts changed.  Each such copy is removed in turn (the
parameter takes the local's name again), the variant is scored with tools/adiff.py, and the best
one that beats the current score is kept; repeated until nothing improves.  Alias hacks
(`q = o;` where q is never written again and o not after it) are tried the same way.  With --write the
result replaces FILE and the original is kept as FILE.up_orig."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = sys.argv[1:]
path = os.path.abspath(args[0])
jobs = int(args[args.index("-j") + 1]) if "-j" in args else 8
addr = os.path.basename(path)[:8]


def score(text, tag):
    tmp = os.path.join(os.path.dirname(path), "%s_up%s.c" % (addr, tag))
    open(tmp, "w", encoding="utf-8", newline="\n").write(text)
    r = subprocess.run([sys.executable, "tools/adiff.py", tmp], cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, CC_TAG="_up%s" % tag))
    os.remove(tmp)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


def variants(src):
    sig = re.search(r"func_%s\(([^)]*)\)\s*\{" % addr, src)
    if not sig:
        return []
    out = []
    for p in sig.group(1).split(","):
        pm = re.match(r"\s*(.*?[\s*])(\w+)\s*$", p)
        if not pm:
            continue
        pname = pm.group(2)
        # `TYPE local = pname;` anywhere in the body, as its own declaration
        for m in re.finditer(r"([ \t]*)((?:unsigned |signed )?[A-Za-z_]\w*(?:\s*\*+)?)\s*(\w+) = %s;[ \t]*\n?" % pname,
                             src[sig.end():]):
            local = m.group(3)
            body = src[sig.end():]
            # the parameter must not be used anywhere else
            rest = body[:m.start()] + body[m.end():]
            if re.search(r"(?<![\w.>])%s\b" % pname, rest):
                continue
            newsig = sig.group(0)[:-1].rstrip()
            newsig = re.sub(r"\b%s\b(?=\s*[,)])" % pname, local, newsig) + " {"
            nb = body[:m.start()] + body[m.end():]
            out.append(("%s->%s" % (local, pname), src[:sig.start()] + newsig + nb))
    # alias hacks: `x = y;` with x written nowhere else and y never written afterwards, so x == y
    # wherever x is read: drop the statement and read y instead (800A6F58 `q = o;`)
    body0 = sig.end()
    for m in re.finditer(r"(?<=[;{}])(\s*)([A-Za-z_]\w*) = ([A-Za-z_]\w*);", src[body0:]):
        x, y = m.group(2), m.group(3)
        if x == y:
            continue
        st, en = body0 + m.start(), body0 + m.end()
        rest = src[body0:st] + src[en:]
        # a write of v, or &v itself (not &v->f / &v[i] / &v.f, which only read v)
        wr = lambda v, t: re.search(r"(?<![\w.>])%s\s*(=[^=]|[-+*/%%&|^]=|<<=|>>=|\+\+|--)|(\+\+|--|&)\s*%s\b(?!\s*(->|\.|\[))"
                                    % (v, v), t)
        if wr(x, rest) or wr(y, src[en:]):
            continue
        # inside a loop a write of y earlier in the body breaks x == y on the next pass
        if re.search(r"\b(for|while|do)\b", src[body0:st]) and wr(y, src[body0:st]):
            continue
        if not re.search(r"(?<![\w.>])%s\b" % x, src[en:]):
            continue
        tail = re.sub(r"(?<![\w.>])%s\b" % x, y, src[en:])
        out.append(("alias %s=%s" % (x, y), src[:st] + tail))
    # global-pointer hacks: `gp = &D_X;` with gp only ever read as `(*gp)` -> D_X (8014A97C gp36 21 -> 13)
    for m in re.finditer(r"(?<=[;{}])(\s*)([A-Za-z_]\w*) = &(D_[0-9A-Fa-f]{8});", src[body0:]):
        x, g = m.group(2), m.group(3)
        st, en = body0 + m.start(), body0 + m.end()
        decl = re.compile(r"\n[ \t]*[A-Za-z_]\w*[\s*]*\b%s;[ \t]*(?=\n)" % x)
        rest = decl.sub("", src[sig.start():st], count=1) + src[en:]
        uses = re.findall(r"(?<![\w.>])%s\b" % x, rest)
        if len(uses) != len(re.findall(r"\(\*%s\)" % x, rest)):
            continue
        new = src[:st] + re.sub(r"\(\*%s\)" % x, g, src[en:])
        # drop x's own declaration line (`T **x;`) once nothing else mentions x
        if len(re.findall(r"(?<![\w.>])%s\b" % x, new[sig.start():])) == 1:
            new = decl.sub("", new, count=1)
        out.append(("gptr %s=&%s" % (x, g), new))
    return out


src = open(path, encoding="utf-8").read()
best = score(src, "b")
print("base", best, flush=True)
orig = src
applied = []
while True:
    vs = variants(src)
    if not vs:
        break
    with ThreadPoolExecutor(jobs) as ex:
        sc = list(ex.map(lambda iv: score(iv[1][1], "v%d" % iv[0]), enumerate(vs)))
    s, i = min(zip(sc, range(len(vs))))
    print("  " + ", ".join("%d %s" % (a, v[0]) for a, v in zip(sc, vs)), flush=True)
    if s >= best:
        break
    best, src = s, vs[i][1]
    applied.append(vs[i][0])
if applied:
    print("best %d: removed %s" % (best, ", ".join(applied)))
    if "--write" in args:
        open(path + ".up_orig", "w", encoding="utf-8", newline="\n").write(orig)
        open(path, "w", encoding="utf-8", newline="\n").write(src)
        print("written")
else:
    print("no improvement (best %d)" % best)
