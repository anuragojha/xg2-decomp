"""forpull.py FILE: for every 'for (INIT; ...' preceded by plain assignment statements 'v = expr;' (same indent, up to
3 lines back), try moving one or two of them INTO the for-init list, at every position. GCC expands the for-init
after the code before it, so this moves where a constant / invariant gets loaded relative to the loop set-up.
8014548C matched when 'm = 99999.0f;' moved into 'for (j = 0, e = self->tr, m = 99999.0f, pv = &p->p0; ...)'.
Semantics: the moved assignments run in the same order relative to each other and before the loop test, so the
program is unchanged as long as the init items they jump over don't read what they write (checked textually).
Greedy, writes FILE back on improvement. Metric VT_TOOL (default tools/adiff.py)."""
import itertools, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpfp%d.c" % os.getpid()


def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, CC_TAG="_fp%d" % os.getpid()))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


def split_init(init):
    out, d, cur = [], 0, ""
    for ch in init:
        if ch in "([{":
            d += 1
        elif ch in ")]}":
            d -= 1
        if ch == "," and d == 0:
            out.append(cur.strip()); cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


ASSIGN = re.compile(r"^(\s*)([A-Za-z_]\w*)\s*=(?!=)\s*([^;]*);\s*$")


def variants(L):
    for k, line in enumerate(L):
        m = re.match(r"^(\s*)for \(([^;]*);(.*)$", line)
        if not m:
            continue
        ind, init, rest = m.group(1), split_init(m.group(2)), m.group(3)
        pulls = []
        for b in range(1, 4):
            if k - b < 0:
                break
            a = ASSIGN.match(L[k - b])
            if not a or a.group(1) != ind:
                break
            pulls.insert(0, (k - b, a.group(2), "%s = %s" % (a.group(2), a.group(3).strip())))
        for n in (1, 2):
            if len(pulls) < n:
                continue
            take = pulls[-n:]
            names = {v for _, v, _ in take}
            exprs = [e for _, _, e in take]
            for pos in range(len(init) + 1):
                jumped = init[:pos]
                # moved items must not be read/written by the init items they now come after
                if any(re.search(r"\b%s\b" % re.escape(v), j) for v in names for j in jumped):
                    continue
                new_init = init[:pos] + exprs + init[pos:]
                nl = list(L)
                nl[k] = "%sfor (%s;%s" % (ind, ", ".join(new_init), rest)
                for idx, _, _ in sorted(take, reverse=True):
                    del nl[idx]
                yield "line %d: pull %s at %d" % (k + 1, "+".join(names), pos), nl


L = open(path, encoding="utf-8").read().split("\n")
base = sc("\n".join(L))
best = base
improved = True
while improved:
    improved = False
    for tag, nl in variants(L):
        v = sc("\n".join(nl))
        if v < best:
            print("  %s: %d -> %d" % (tag, best, v), flush=True)
            best, L, improved = v, nl, True
            break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("%s: %d -> %d" % (f, base, best))
if best < base:
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
