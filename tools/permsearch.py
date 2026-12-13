"""permsearch.py FILE [maxgroups]
Find runs of consecutive simple statements (same indent, `LHS op= RHS;`), split into groups
(x/y/z triplets with a common LHS prefix, else single statements), and when the groups are
textually independent (no group's LHS appears in another group), try every permutation of the
groups. Greedy: keep the best per run. Writes FILE back (FILE.ps_orig keeps the original)."""
import itertools, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
maxg = int(sys.argv[2]) if len(sys.argv) > 2 else 5
tool = os.environ.get("VT_TOOL", "tools/adiffn.py")
path = os.path.join(ROOT, f)
shutil.copy(path, path + ".ps_orig")
lines = open(path, encoding="utf-8").read().split("\n")
base, ext = os.path.splitext(f)
tmp = base + "__tmpp%d" % os.getpid() + ext
ST = re.compile(r"^(\s+)([A-Za-z_][\w\[\]\.\->]*?)\s*([-+*/]?=)\s*(.+);\s*$")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    mm = re.findall(r"aligned diff count: (\d+)", r.stdout + r.stderr)
    return int(mm[-1]) if mm else 99999


def runs(ls):
    out, i = [], 0
    while i < len(ls):
        m = ST.match(ls[i])
        if not m or "(" in m.group(2) or m.group(2) in ("return",):
            i += 1
            continue
        ind = m.group(1)
        j = i
        while j < len(ls):
            mm = ST.match(ls[j])
            if not mm or mm.group(1) != ind:
                break
            j += 1
        if j - i >= 2:
            out.append((i, j))
        i = j
    return out


def groups(ls, i, j):
    gs = []
    k = i
    while k < j:
        m = ST.match(ls[k])
        lhs = m.group(2)
        if lhs.endswith(".x") and k + 2 < j:
            m2, m3 = ST.match(ls[k + 1]), ST.match(ls[k + 2])
            if m2.group(2) == lhs[:-1] + "y" and m3.group(2) == lhs[:-1] + "z":
                gs.append(list(range(k, k + 3)))
                k += 3
                continue
        gs.append([k])
        k += 1
    return gs


def independent(ls, gs):
    lh = [[ST.match(ls[x]).group(2) for x in g] for g in gs]
    for a, g in enumerate(gs):
        txt = " ".join(ls[x] for x in g)
        for b in range(len(gs)):
            if a == b:
                continue
            for l in lh[b]:
                if re.search(r"(?<![\w.>])%s(?![\w\[])" % re.escape(l), txt):
                    return False
                # base variable written by a whole-variable assignment
    return True


best = score(lines)
print("base", best, flush=True)
for (i, j) in runs(lines):
    gs = groups(lines, i, j)
    if not (2 <= len(gs) <= maxg) or not independent(lines, gs):
        continue
    cur = best
    choice = None
    for perm in itertools.permutations(range(len(gs))):
        if list(perm) == list(range(len(gs))):
            continue
        ls = lines[:i] + [lines[x] for p in perm for x in gs[p]] + lines[j:]
        sc = score(ls)
        if sc < cur:
            cur, choice = sc, ls
    if choice is not None:
        best, lines = cur, choice
        open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
        print(best, "run@%d-%d" % (i + 1, j), flush=True)
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
