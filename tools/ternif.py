"""ternif.py FILE: `v = c ? a : b;` and `if (c) { v = a; } else { v = b; }` expand to different RTL (the ternary
goes through a temporary and its own jump structure), which shows up as branch shape / register differences.
Converts each site one way or the other (also the one-line `if (c) v = a; else v = b;` form) and keeps the best
strict improvement, repeating until stuck. Only top-level `?:` with balanced parentheses is touched; the lvalue
is evaluated once either way only when it has no side effects (no calls / ++ / --). Value-preserving.
Metric VT_TOOL (default tools/adiff.py)."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpte%d.c" % os.getpid()


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def split_tern(e):
    """top-level c ? a : b -> (c, a, b) or None."""
    d, q = 0, None
    for i, ch in enumerate(e):
        if ch in "([":
            d += 1
        elif ch in ")]":
            d -= 1
        elif ch == "?" and d == 0 and q is None:
            q = i
        elif ch == ":" and d == 0 and q is not None:
            # make sure no nested ?: between q and here at depth 0
            if e[q + 1:i].count("?") == 0:
                return e[:q].strip(), e[q + 1:i].strip(), e[i + 1:].strip()
    return None


def strip_paren(c):
    c = c.strip()
    if c.startswith("(") and c.endswith(")"):
        d = 0
        for i, ch in enumerate(c):
            d += ch == "("
            d -= ch == ")"
            if d == 0 and i < len(c) - 1:
                return c
        return c[1:-1].strip()
    return c


def pure(x):
    return not re.search(r"\w\s*\(|\+\+|--", x)


def variants(ls):
    for i, x in enumerate(ls):
        m = re.match(r"^(\s*)([^=;]+?) = (.+);\s*$", x)
        if m and "?" in m.group(3) and not x.strip().startswith(("for", "if", "return")):
            ind, lv, rhs = m.groups()
            t = split_tern(rhs)
            if t and pure(lv):
                c, a, b = t
                new = [ind + "if (%s) {" % strip_paren(c), ind + "    %s = %s;" % (lv, a), ind + "} else {", ind + "    %s = %s;" % (lv, b), ind + "}"]
                yield "t2if@%d" % i, ls[:i] + new + ls[i + 1:]
        m = re.match(r"^(\s*)if \((.+)\) \{\s*$", x)
        if m and i + 4 < len(ls):
            ind, c = m.groups()
            a = re.match(r"^%s    ([^=;]+?) = ([^;]+);\s*$" % re.escape(ind), ls[i + 1])
            b = re.match(r"^%s    ([^=;]+?) = ([^;]+);\s*$" % re.escape(ind), ls[i + 3])
            if a and b and ls[i + 2] == ind + "} else {" and ls[i + 4] == ind + "}" and a.group(1) == b.group(1) and pure(a.group(1)):
                yield "if2t@%d" % i, ls[:i] + [ind + "%s = (%s) ? %s : %s;" % (a.group(1), c, a.group(2), b.group(2))] + ls[i + 5:]
        m = re.match(r"^(\s*)if \((.+)\) ([^=;{}]+?) = ([^;{}]+); else \3 = ([^;{}]+);\s*$", x)
        if m and pure(m.group(3)):
            ind, c, lv, a, b = m.groups()
            yield "if2t1@%d" % i, ls[:i] + [ind + "%s = (%s) ? %s : %s;" % (lv, c, a, b)] + ls[i + 1:]


L = open(path, encoding="utf-8").read().split("\n")
best = score(L)
print("base", best, flush=True)
seen = set()
while best > 0:
    cand = None
    for tag, t in variants(L):
        k = "\n".join(t)
        if k in seen:
            continue
        seen.add(k)
        s = score(t)
        if s < best and (cand is None or s < cand[0]):
            cand = (s, tag, t)
    if not cand:
        break
    best, L = cand[0], cand[2]
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
    print(best, cand[1], flush=True)
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
