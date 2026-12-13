"""constvar.py FILE: the target sometimes keeps a loop constant in a register (`addiu t1, $zero, 1`
before the loop) where our compile rematerialises it inside the loop (8005CE68: a goto into the loop
body blocks loop.c's invariant motion). For each loop and each integer/float literal compared or
used in its body, try `T cN = LIT;` placed just before the loop (or first in a for-init) and the
literal replaced by cN inside that loop. Value-preserving. Greedy on VT_TOOL (default adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
L = open(path, encoding="utf-8").read().split("\n")
tmp = f[:-2] + "__tmpk%d.c" % os.getpid()
LOOP = re.compile(r"^(\s*)(for|while|do)\b")
INT = re.compile(r"(?<![\w.])(-?\d+)(?![\w.])")
FLT = re.compile(r"(?<![\w.])(-?\d+\.\d*(?:e-?\d+)?f)(?![\w])")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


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
    n = 0
    for h in range(start + 1, len(ls)):
        m = LOOP.match(ls[h])
        if not m:
            continue
        e = loop_end(ls, h)
        if e is None:
            continue
        body = ls[h + 1:e + 1]
        lits = {}
        for x in body:
            if x.strip().startswith(("case ", "#")):
                continue
            for mm in re.finditer(r"(==|!=|<=|>=|<|>|[-+*&|^]|=)\s*(-?\d+\.\d*(?:e-?\d+)?f|-?\d+)\b", x):
                v = mm.group(2)
                if v in ("0", "0.0f", "-0.0f"):
                    continue
                lits[v] = "f32" if v.endswith("f") else "s32"
        for v, t in lits.items():
            n += 1
            name = "k%d_%d" % (h, n)
            rx = re.compile(r"(?<![\w.])%s(?![\w.])" % re.escape(v))
            nb = [rx.sub(name, x) if not x.strip().startswith(("case ", "#")) else x for x in body]
            if nb == body:
                continue
            decl = ["    %s %s;" % (t, name)]
            ind = m.group(1)
            pre = ls[start + 1:h]
            # before the loop
            v1 = ls[:start + 1] + decl + pre + [ind + "%s = %s;" % (name, v)] + [ls[h]] + nb + ls[e + 1:]
            yield "%s@%d" % (v, h), v1
            fm = re.match(r"^(\s*for \()([^;]*)(;.*)$", ls[h])
            if fm and fm.group(2).strip():
                hl = "%s%s, %s = %s%s" % (fm.group(1), fm.group(2), name, v, fm.group(3))
                yield "%s@%d:init" % (v, h), ls[:start + 1] + decl + pre + [hl] + nb + ls[e + 1:]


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
