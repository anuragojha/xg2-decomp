"""elseret.py FILE: `if (c) { A; return [X]; } B;` and `if (c) { A; return [X]; } else { B; }` are the same C but
can lay out differently (block order, which branch falls through). For each if-block (no else) whose last
statement is a return/break/continue/goto and which is followed by more statements in the same block, wraps
the rest of that block in `else { }`; for each `if {...jump;} else {...}` unwraps the else. Also tries the
same with the condition inverted and the arms swapped when the then-arm is a bare jump (`if (c) return;`).
Value-preserving. Best strict improvement on VT_TOOL (default tools/adiff.py), repeated until stuck."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmper%d.c" % os.getpid()
JUMP = re.compile(r"^\s*(return\b[^;]*|break|continue|goto \w+);\s*$")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def close(ls, i):
    d = 0
    for j in range(i, len(ls)):
        d += ls[j].count("{") - ls[j].count("}")
        if d == 0 and j > i:
            return j
    return None


def block_end(ls, i, ind):
    """index of the `}` that closes the block containing line i (statements at indent ind)."""
    d = 0
    for j in range(i, len(ls)):
        d += ls[j].count("{") - ls[j].count("}")
        if d < 0:
            return j
    return None


def has_label(lines):
    return any(re.match(r"^\s*\w+:\s*$", x) and not x.strip().startswith(("default", "case")) for x in lines)


def variants(ls):
    for i, x in enumerate(ls):
        m = re.match(r"^(\s*)if \((.*)\) \{\s*$", x)
        if not m:
            continue
        ind = m.group(1)
        e = close(ls, i)
        if e is None or ls[e] != ind + "}":
            if e is not None and ls[e] == ind + "} else {" and JUMP.match(ls[e - 1]):
                e2 = close(ls, e) if False else None
            # unwrap else: if {...jump;} else { B }
            if e is not None and ls[e] == ind + "} else {" and JUMP.match(ls[e - 1]):
                d, e2 = 1, None
                for j in range(e + 1, len(ls)):
                    d += ls[j].count("{") - ls[j].count("}")
                    if d == 0:
                        e2 = j
                        break
                if e2 is not None and ls[e2] == ind + "}":
                    body = [y[4:] if y.startswith(ind + "    ") else y for y in ls[e + 1:e2]]
                    if not has_label(body):
                        yield "unwrap@%d" % i, ls[:e] + [ind + "}"] + body + ls[e2 + 1:]
            continue
        if not JUMP.match(ls[e - 1]):
            continue
        be = block_end(ls, e + 1, ind)
        if be is None or be <= e + 1:
            continue
        rest = ls[e + 1:be]
        if not rest or has_label(rest) or any(r.strip().startswith(("case ", "default:")) for r in rest):
            continue
        if any(not r.startswith(ind) and r.strip() for r in rest):
            continue
        wrapped = ["    " + r if r.strip() else r for r in rest]
        yield "wrap@%d" % i, ls[:e] + [ind + "} else {"] + wrapped + [ind + "}"] + ls[be:]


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
