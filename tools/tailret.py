"""tailret.py [FILE ...]: 800A1030 matched only with a `return 5;` after a switch whose `case 1:` also returns 5
(the fall-off path became a real block, which changes reorg's delay-slot filling and jump targets).
For each non-void draft whose function body can fall off its end (last statement isn't a return), try
appending `return LIT;` for every literal returned elsewhere in it (plus 0 and 1), and `return VAR;` for every
plain identifier returned elsewhere. Keeps the best strict improvement. Defined behaviour either way: the
fall-off path returned garbage before. With no args, runs over docs/skip_pending.txt drafts."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
tool = os.environ.get("VT_TOOL", "tools/adiff.py")


def score(f):
    r = subprocess.run([sys.executable, tool, f], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def drafts():
    out = []
    for l in open(os.path.join(ROOT, "docs", "skip_pending.txt"), encoding="utf-8"):
        m = re.match(r"([0-9A-F]{8})\s+(build/\S+\.c)", l)
        if m and os.path.exists(os.path.join(ROOT, m.group(2))) and m.group(2) not in out:
            if not any(os.path.exists(os.path.join(ROOT, "src", b, m.group(1) + ".c")) for b in ("funcs", "overlay_0", "overlay_1", "overlay_2")):
                out.append(m.group(2))
    return out


def run(f):
    p = os.path.join(ROOT, f)
    s = open(p, encoding="utf-8").read()
    L = s.rstrip("\n").split("\n")
    st = [k for k, l in enumerate(L) if re.match(r"^(?!typedef|struct|extern|static\s+\w+\s*\()[A-Za-z_][\w\s\*]*\b(func_[0-9A-F]{8})\s*\(.*\)\s*\{\s*$", l)]
    if not st or L[-1] != "}":
        return None
    hdr = L[st[-1]]
    if hdr.startswith("void ") or re.match(r"^static\s+void\s", hdr):
        return None
    last = next((l for l in reversed(L[:-1]) if l.strip()), "")
    if re.match(r"^\s{4}return\b", last):
        return None
    body = "\n".join(L[st[-1]:])
    vals = []
    for m in re.finditer(r"\breturn\s+([^;]+);", body):
        v = m.group(1).strip()
        if re.match(r"^\(?-?(0x[0-9A-Fa-f]+|\d+)\)?$", v) or re.match(r"^[A-Za-z_]\w*$", v):
            if v not in vals:
                vals.append(v)
    for v in ("0", "1"):
        if v not in vals:
            vals.append(v)
    base = score(f)
    tmp = f[:-2] + "__tmpr%d.c" % os.getpid()
    best = None
    for v in vals:
        t = "\n".join(L[:-1] + ["    return %s;" % v, "}"]) + "\n"
        open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(t)
        sc = score(tmp)
        if sc < base and (best is None or sc < best[0]):
            best = (sc, v, t)
    try:
        os.remove(os.path.join(ROOT, tmp))
    except OSError:
        pass
    if best:
        open(p, "w", encoding="utf-8", newline="\n").write(best[2])
        print("%s %d -> %d (return %s)" % (f, base, best[0], best[1]), flush=True)
    return best


for f in (sys.argv[1:] or drafts()):
    run(f)
print("done")
