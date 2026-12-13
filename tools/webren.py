"""webren.py FILE: rename variable live ranges ("webs") to other same-type locals.
A web of v starts at an unconditional `v = EXPR;` (EXPR without v) and runs until the next such
assignment at the same depth, or to the end of v's block when v is never mentioned afterwards.
Renaming it to w is tried when w does not occur in the web and w's value is dead across it.
Refuses functions with goto/labels and webs inside loops that also use v outside the web.
Greedy hill-climb on the metric (VT_TOOL, default adiff.py). Generalises loopren.py (80056424)."""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liveness  # shared conservative liveness (else/case/goto/loop aware)
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
L = open(path, encoding="utf-8").read().split("\n")
tmp = f[:-2] + "__tmpw%d.c" % os.getpid()
GOTO = re.compile(r"\bgoto\b|^\s*(?!default\b)[A-Za-z_]\w*:\s*$")
CASE = re.compile(r"^\s*(case\b.*|default\s*):")
DEF = re.compile(r"^(\s*)([a-z_]\w*) = (.+);\s*$")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    env = dict(os.environ, CC_TAG="_wr%d" % os.getpid())
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def locals_by_type(ls):
    out = {}
    start = next((k for k, x in enumerate(ls) if re.match(r"^\S.*\)\s*\{\s*$", x) and not x.startswith(("typedef", "struct"))), len(ls))
    for l in ls[start + 1:]:
        m = re.match(r"^    ((?:unsigned |signed )?(?:s8|u8|s16|u16|s32|u32|int|f32|f64|s64|u64))\s+([^;=()\[\]]+);\s*$", l)
        if m:
            for v in m.group(2).split(","):
                v = v.strip()
                if re.match(r"^[a-z_]\w*$", v):
                    out[v] = m.group(1)
    return out


def wre(v):
    # not a struct member (`.v` / `->v`): those must neither block a web nor be renamed
    return re.compile(r"(?<![.>\w])%s\b" % re.escape(v))


def web(ls, i, v):
    """(start, end) inclusive or None."""
    w = wre(v)
    m = DEF.match(ls[i])
    if not m or w.search(m.group(3)):
        return None
    depth = 0
    for k in range(i + 1, len(ls)):
        mm = DEF.match(ls[k])
        if depth == 0 and mm and mm.group(2) == v and not w.search(mm.group(3)):
            return (i, k - 1)
        depth += ls[k].count("{") - ls[k].count("}")
        if depth < 0:
            if not dead_across(ls, i, k, v):
                return None
            return (i, k - 1)
    return None


def dead_across(ls, a, b, v):
    """v not live into [a,b] from before and its value after b is never read."""
    w = wre(v)
    stack = [False]
    for k in range(b + 1, len(ls)):
        line = ls[k]
        mm = DEF.match(line)
        if mm and mm.group(2) == v and not w.search(mm.group(3)):
            stack[-1] = True
        elif w.search(line) and not any(stack):
            return False
        for ch in line:
            if ch == "{":
                stack.append(False)
            elif ch == "}":
                if len(stack) > 1:
                    stack.pop()
                else:
                    stack = [False]  # left v's outer block: earlier defs no longer cover
    return True



_dead_across_local = dead_across


def dead_across(ls, a, b, v):
    return _dead_across_local(ls, a, b, v) and liveness.dead_after_line(ls, b, v)

def enclosing_loop(ls, a, b):
    ind = len(ls[a]) - len(ls[a].lstrip())
    lo, hi = a, b
    for k in range(a - 1, -1, -1):
        mm = re.match(r"^(\s*)(for|while|do)\b", ls[k])
        if mm and len(mm.group(1)) < ind:
            depth, e = 0, None
            for j in range(k, len(ls)):
                depth += ls[j].count("{") - ls[j].count("}")
                if depth <= 0 and j > k:
                    e = j
                    break
            if e is not None and e >= b:
                lo, hi, ind = k, max(hi, e), len(mm.group(1))
    return lo, hi


def defined_first(ls, lo, hi, v):
    """In loop lo..hi, v is written unconditionally (body depth 0) before any read on every iteration,
    and is dead after the loop: no value flows around the back edge."""
    w = wre(v)
    if w.search(ls[lo]):
        return False
    stack = [False]  # stack[d]: v defined on every path so far within the block at depth d
    for k in range(lo + 1, hi + 1):
        line = ls[k]
        mm = DEF.match(line)
        if mm and mm.group(2) == v and not w.search(mm.group(3)):
            stack[-1] = True
        elif w.search(line):
            if not any(stack):
                return False
            if re.search(r"(?<![=!<>])\b%s\s*([-+*/|&^%%]|<<|>>)?=(?!=)|\b%s\s*(\+\+|--)|(\+\+|--)\s*%s\b" % ((re.escape(v),) * 3), line) and not any(stack):
                return False
        for ch in line:
            if ch == "{":
                stack.append(False)
            elif ch == "}" and len(stack) > 1:
                stack.pop()
    return dead_across(ls, lo, hi, v)


def variants(ls):
    if any(GOTO.search(x) for x in ls):
        return
    ty = locals_by_type(ls)
    # names used inside macro bodies are invisible to textual renaming: leave them alone
    macro_ids = set(re.findall(r"\b[a-z_]\w*\b", " ".join(x for x in ls if x.lstrip().startswith("#define"))))
    ty = {k: t for k, t in ty.items() if k not in macro_ids}
    for i, l in enumerate(ls):
        m = DEF.match(l)
        if not m or m.group(2) not in ty:
            continue
        v = m.group(2)
        wb = web(ls, i, v)
        if wb is None:
            continue
        a, b = wb
        lo, hi = enclosing_loop(ls, a, b)
        if lo != a and not defined_first(ls, lo, hi, v):
            continue
        region = ls[lo:hi + 1]
        # a case label inside the web is a second entry point: v's value may come from before it
        if any(CASE.match(x) for x in ls[a + 1:b + 1]) or any(CASE.match(x) for x in region[1:]):
            continue
        # a fresh local splits v's pseudo (gcc 2.8 never splits webs of one variable itself).
        # Only legal if v's value after the web is never read: 8010F9BC 'sh = 0x80' in one if-arm was renamed
        # to a fresh 'sh_129' although 'vb->s = sh' after the if/else reads it (the old code checked nothing).
        if not dead_across(ls, a, b, v):
            continue
        fresh = "%s_%d" % (v, i)
        decl = next(k for k, x in enumerate(ls) if re.match(r"^    %s\s" % re.escape(ty[v]), x) and wre(v).search(x))
        nl = ls[:decl + 1] + ["    %s %s;" % (ty[v], fresh)] + ls[decl + 1:]
        aa, bb = (a + 1, b + 1) if decl < a else (a, b)
        yield "%d:%s->new" % (i, v), nl[:aa] + [wre(v).sub(fresh, x) for x in nl[aa:bb + 1]] + nl[bb + 1:]
        for w in ty:
            if w == v or ty[w] != ty[v]:
                continue
            if any(wre(w).search(x) for x in region):
                continue
            if not dead_across(ls, a, b, w):
                continue
            new = [wre(v).sub(w, x) for x in ls[a:b + 1]]
            yield "%d:%s->%s" % (i, v, w), ls[:a] + new + ls[b + 1:]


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
