"""globvar.py FILE: the target keeps some global's address in a register across a loop (lui/addiu hoisted
into an s-register) where our compile rematerialises it. For each loop and each global used in its body,
try a pointer local set just before the loop: arrays `T *g = NAME;` (NAME -> g), scalars/structs
`T *g = &NAME;` (NAME -> (*g)). Value-preserving. Greedy on VT_TOOL (default adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
L = open(path, encoding="utf-8").read().split("\n")
tmp = f[:-2] + "__tmpg%d.c" % os.getpid()
LOOP = re.compile(r"^(\s*)(for|while|do)\b")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def globals_(ls):
    g = {}
    for x in ls:
        # (the old lazy `[\w ]+?` type capture read `extern f32 D_x;` as type "f", so every variant was a
        # compile error and globvar never improved anything)
        m = re.match(r"^extern\s+(?:volatile\s+)?(.*?)\s*(\**)\s*(D_[0-9A-F]{8}.*);\s*$", x)
        if not m or "(" in x:
            continue
        base = m.group(1).strip()
        for i, part in enumerate(m.group(3).split(",")):
            pm = re.match(r"^(\**)\s*(D_[0-9A-F]{8})(\[\w*\])?$", part.strip())
            if pm:
                stars = (m.group(2) if i == 0 else "") + pm.group(1)
                g[pm.group(2)] = (base + (" " + stars if stars else ""), bool(pm.group(3)))
    return g


def loop_end(ls, h):
    depth = 0
    for j in range(h, len(ls)):
        depth += ls[j].count("{") - ls[j].count("}")
        if depth <= 0 and j > h:
            return j
    return None


def variants(ls):
    start = next((k for k, x in enumerate(ls) if re.match(r"^\S.*\)\s*\{\s*$", x) and not x.startswith(("typedef", "struct"))), None)
    if start is None:
        return
    G = globals_(ls)
    n = 0
    for h in range(start + 1, len(ls)):
        m = LOOP.match(ls[h])
        if not m:
            continue
        e = loop_end(ls, h)
        if e is None:
            continue
        body = ls[h:e + 1]
        used = set(re.findall(r"\bD_[0-9A-F]{8}\b", " ".join(body)))
        for name in sorted(used):
            if name not in G:
                continue
            t, arr = G[name]
            n += 1
            v = "g%d_%d" % (h, n)
            rx = re.compile(r"\b%s\b" % name)
            if arr:
                decl, init, rep = "    %s *%s;" % (t, v), "%s = %s;" % (v, name), v
            else:
                decl, init, rep = "    %s *%s;" % (t, v), "%s = &%s;" % (v, name), "(*%s)" % v
            nb = [rx.sub(rep, x) for x in body]
            yield "%s@%d" % (name, h), ls[:start + 1] + [decl] + ls[start + 1:h] + [m.group(1) + init] + nb + ls[e + 1:]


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
