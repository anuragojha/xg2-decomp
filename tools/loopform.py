"""loopform.py FILE: GCC 2.8 lays out `for`, `while` and `if (c) do {} while (c)` loops differently (where the exit
test goes, whether jump.c duplicates it), so the written form of a loop is visible in the binary. For each
`for (init; cond; step) {` loop whose body has no `continue` (it would skip the step in the rewritten forms) and
whose cond has no side effects, tries:
  - while:  init; while (cond) { body step; }
  - dowhile: init; if (cond) { do { body step; } while (cond); }
  - dowhile0: init; do { body step; } while (cond);   (only when init/cond make the first test provably true:
              `i = K; i < N` with literals K < N)
Keeps the best strict improvement on VT_TOOL (default tools/adiff.py), repeating until stuck."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmplf%d.c" % os.getpid()


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def split3(h):
    d, parts, cur = 0, [], ""
    for ch in h:
        if ch == "(":
            d += 1
        elif ch == ")":
            d -= 1
        if ch == ";" and d == 0:
            parts.append(cur)
            cur = ""
            continue
        cur += ch
    parts.append(cur)
    return [p.strip() for p in parts] if len(parts) == 3 else None


def while_variants(ls):
    """`while (c) {B}` -> `if (c) { do {B} while (c); }`, optionally pulling the simple statement right before
    the loop inside the guard (800974CC: `fw = p->fwd;` then landed after the entry test, where the target
    has it). `continue` keeps its meaning (it jumps to the test in both forms)."""
    for i, x in enumerate(ls):
        m = re.match(r"^(\s*)while \((.*)\) \{\s*$", x)
        if not m:
            continue
        ind, cond = m.groups()
        if re.search(r"\w\s*\(|\+\+|--|[^=!<>]=[^=]", cond):
            continue
        d, e = 0, None
        for j in range(i, len(ls)):
            d += ls[j].count("{") - ls[j].count("}")
            if d == 0 and j > i:
                e = j
                break
        if e is None or ls[e].strip() != "}":
            continue
        body = ["    " + b if b.strip() else b for b in ls[i + 1:e]]
        core = [ind + "    do {"] + body + [ind + "    } while (%s);" % cond, ind + "}"]
        yield "wguard@%d" % i, ls[:i] + [ind + "if (%s) {" % cond] + core + ls[e + 1:]
        prev = ls[i - 1] if i > 0 else ""
        pm = re.match(r"^%s([a-z_]\w*) = ([^;]+);\s*$" % re.escape(ind), prev)
        if pm and not re.search(r"\w\s*\(", pm.group(2)) and not re.search(r"(?<![.>\w])%s\b" % pm.group(1), cond) \
                and not any(re.search(r"(?<![.>\w])%s\b" % pm.group(1), y) for y in ls[e + 1:]):
            yield "wguardpull@%d" % i, ls[:i - 1] + [ind + "if (%s) {" % cond, ind + "    " + prev.strip()] + core + ls[e + 1:]


def variants(ls):
    yield from while_variants(ls)
    for i, x in enumerate(ls):
        m = re.match(r"^(\s*)for \((.*)\) \{\s*$", x)
        if not m:
            continue
        ind, h = m.groups()
        p = split3(h)
        if not p:
            continue
        init, cond, step = p
        if not cond or re.search(r"\w\s*\(|\+\+|--|[^=!<>]=[^=]", cond):
            continue
        d, e = 0, None
        for j in range(i, len(ls)):
            d += ls[j].count("{") - ls[j].count("}")
            if d == 0 and j > i:
                e = j
                break
        if e is None or ls[e].strip() != "}":
            continue
        body = ls[i + 1:e]
        if any(re.search(r"\bcontinue\b", b) for b in body):
            continue
        pre = [ind + s.strip() + ";" for s in init.split(",") if s.strip()] if init else []
        steps = [ind + "    " + s.strip() + ";" for s in step.split(",") if s.strip()] if step else []
        yield "while@%d" % i, ls[:i] + pre + [ind + "while (%s) {" % cond] + body + steps + [ind + "}"] + ls[e + 1:]
        deeper = ["    " + b if b.strip() else b for b in body]
        yield "dowhile@%d" % i, ls[:i] + pre + [ind + "if (%s) {" % cond, ind + "    do {"] + deeper + ["    " + s for s in steps] + [ind + "    } while (%s);" % cond, ind + "}"] + ls[e + 1:]
        mi = re.match(r"^(\w+) = (-?\d+)$", init or "")
        mc = re.match(r"^(\w+) (<|<=|!=) (-?\d+)$", cond)
        if mi and mc and mi.group(1) == mc.group(1):
            k, n = int(mi.group(2)), int(mc.group(3))
            if (mc.group(2) == "<" and k < n) or (mc.group(2) == "<=" and k <= n) or (mc.group(2) == "!=" and k != n):
                yield "dowhile0@%d" % i, ls[:i] + pre + [ind + "do {"] + body + steps + [ind + "} while (%s);" % cond] + ls[e + 1:]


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
