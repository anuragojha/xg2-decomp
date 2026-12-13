"""loopren.py FILE: rename loop counters per loop. For every `for (v = ...` statement, the loop's
web is the for-statement itself (header to matching close brace). If v is not read after the loop
before being assigned again, rename v inside the web to another local of the same declared type that
does not occur inside the web and is not live across it (next occurrence after the web, if any, is
a plain `w = ` / `for (w = ` assignment). Greedy hill-climb on the metric (VT_TOOL, default adiff.py).
Origin: 80056424 (53 -> 22 aligned) once the sort loops used j/k and the final loop j: which locals
share a pseudo decides GCC's register numbering."""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liveness  # shared conservative liveness (else/case/goto/loop aware)
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
L = open(path, encoding="utf-8").read().split("\n")
tmp = f[:-2] + "__tmpl2%d.c" % os.getpid()
FOR = re.compile(r"^(\s*)for \(([a-z_]\w*) = ")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def locals_by_type(ls):
    """map var -> type string for simple scalar locals declared at function-body level."""
    out = {}
    for l in ls:
        m = re.match(r"^    ((?:unsigned |signed )?(?:s8|u8|s16|u16|s32|u32|int|f32|s64|u64))\s+([^;=()\[\]]+);\s*$", l)
        if m:
            for v in m.group(2).split(","):
                v = v.strip()
                if re.match(r"^[a-z_]\w*$", v):
                    out[v] = m.group(1)
    return out


def web_end(ls, i):
    depth, k = 0, i
    while k < len(ls):
        depth += ls[k].count("{") - ls[k].count("}")
        if depth <= 0 and (k > i or ls[k].rstrip().endswith(";")):
            return k
        k += 1
    return None


def dead_after(ls, e, v, ind=None):
    """v's value after line e is never read: its next occurrence is an unconditional plain
    assignment (same or shallower nesting than the loop) or there is none."""
    w = re.compile(r"(?<![.>\w])%s\b" % re.escape(v))
    if ind is None:
        ind = len(ls[e]) - len(ls[e].lstrip())
    depth = 0
    for k in range(e + 1, len(ls)):
        if GOTO.search(ls[k]):
            return False
        if w.search(ls[k]):
            m = re.match(r"^(\s*)(for \()?%s = " % re.escape(v), ls[k])
            return bool(m) and depth <= 0 and not w.search(ls[k].split("=", 1)[1].split(";")[0])
        depth += ls[k].count("{") - ls[k].count("}")
        if ls[k].count("{") and depth > 0 and re.match(r"^\s*(if|else|switch|case|default)\b|^\s*\} else", ls[k]):
            pass
    return True



_dead_after_local = dead_after


def dead_after(ls, i, v, *a, **kw):
    return _dead_after_local(ls, i, v, *a, **kw) and liveness.dead_after_line(ls, i, v)

GOTO = re.compile(r"\bgoto\b|^\s*[A-Za-z_]\w*:\s*$")


def variants(ls):
    ty = locals_by_type(ls)
    macro_ids = set(re.findall(r"\b[a-z_]\w*\b", " ".join(x for x in ls if x.lstrip().startswith("#define"))))
    ty = {k: t for k, t in ty.items() if k not in macro_ids}
    if any(GOTO.search(x) for x in ls):
        return  # control flow by goto: textual liveness is not trustworthy
    for i, l in enumerate(ls):
        m = FOR.match(l)
        if not m or m.group(2) not in ty:
            continue
        v = m.group(2)
        e = web_end(ls, i)
        if e is None or not dead_after(ls, e, v):
            continue
        web = ls[i:e + 1]
        # outermost enclosing loop (for/while/do) around this one: candidates must not occur in it
        lo, hi = i, e
        ind = len(m.group(1))
        for k in range(i - 1, -1, -1):
            mm = re.match(r"^(\s*)(for|while|do)\b", ls[k])
            if mm and len(mm.group(1)) < ind:
                ee = web_end(ls, k)
                if ee is not None and ee >= e:
                    lo, hi, ind = k, max(hi, ee), len(mm.group(1))
                    if ls[hi].strip().startswith("} while"):
                        pass
        region = ls[lo:hi + 1]
        if lo != i and any(re.search(r"(?<![.>\w])%s\b" % re.escape(v), x) for x in ls[lo:i] + ls[e + 1:hi + 1]):
            continue  # v also used elsewhere in the enclosing loop: its value may flow around
        for w in ty:
            if w == v or ty[w] != ty[v]:
                continue
            if any(re.search(r"(?<![.>\w])%s\b" % w, x) for x in region):
                continue
            if not dead_after(ls, e, w):
                continue
            # w must not be live into the web from before (it is not used inside, so fine)
            new = [re.sub(r"(?<![.>\w])%s\b" % re.escape(v), w, x) for x in web]
            yield "%d:%s->%s" % (i, v, w), ls[:i] + new + ls[e + 1:]


best = score(L)
print("base", best, flush=True)
improved = True
while improved and best > 0:
    improved = False
    cand = None
    for tag, t in variants(L):
        s = score(t)
        if s < best and (cand is None or s < cand[0]):
            cand = (s, tag, t)
    if cand:
        best, L, improved = cand[0], cand[2], True
        open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
        print(best, cand[1], flush=True)
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
