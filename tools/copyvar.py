"""copyvar.py FILE: the target often holds one value in two registers (an extra `addu x, y, $zero`).
For each unconditional `v = EXPR;` of a scalar local, try a fresh `w` (same type) set by `w = v;` at
some later line p of v's web, with v's reads from p to the end of the web replaced by w. Purely
value-preserving. Greedy on the metric (VT_TOOL, default adiff.py). Uses webren.py's web logic."""
import os, re, subprocess, sys
SP = os.path.dirname(os.path.abspath(__file__))
ns = {"__file__": os.path.join(SP, "webren.py"), "__name__": "webren_lib"}
src = open(os.path.join(SP, "webren.py"), encoding="utf-8").read().split("best = score(L)")[0]
src = src.replace('tmp = f[:-2] + "__tmpw%d.c" % os.getpid()', 'tmp = f[:-2] + "__tmpc%d.c" % os.getpid()')
exec(src, ns)
L, score, web, wre, locals_by_type, GOTO, DEF = (ns[k] for k in ("L", "score", "web", "wre", "locals_by_type", "GOTO", "DEF"))
path, tmp, ROOT = ns["path"], ns["tmp"], ns["ROOT"]


def variants(ls):
    if any(GOTO.search(x) for x in ls):
        return
    ty = locals_by_type(ls)
    macro_ids = set(re.findall(r"\b[a-z_]\w*\b", " ".join(x for x in ls if x.lstrip().startswith("#define"))))
    for i, l in enumerate(ls):
        m = DEF.match(l)
        if not m or m.group(2) not in ty or m.group(2) in macro_ids:
            continue
        v = m.group(2)
        wb = web(ls, i, v)
        if wb is None:
            continue
        a, b = wb
        ind = m.group(1)
        w = "%s_c%d" % (v, i)
        decl = next(k for k, x in enumerate(ls) if re.match(r"^    %s\s" % re.escape(ty[v]), x) and wre(v).search(x))
        for p in range(a + 1, b + 1):
            if not ls[p].startswith(ind) or ls[p][len(ind):len(ind) + 1].isspace():
                continue  # only split at statements of the def's own block level
            if not wre(v).search(" ".join(ls[p:b + 1])):
                break
            if re.match(r"^\s*(\}|else|case|default)", ls[p]):
                continue
            body = ls[:p] + [ind + "%s = %s;" % (w, v)] + [wre(v).sub(w, x) for x in ls[p:b + 1]] + ls[b + 1:]
            body = body[:decl + 1] + ["    %s %s;" % (ty[v], w)] + body[decl + 1:]
            yield "%d:%s@%d" % (i, v, p), body


if os.environ.get("CV_LIST"):
    print([t for t, _ in variants(L)])
    sys.exit(0)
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
