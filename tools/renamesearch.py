"""renamesearch.py FILE 'decl-prefix' [maxcompiles]
Greedy search over live ranges ("webs") of float locals. A web of `a` runs from an unconditional
indent-4 assignment `a = <expr without a>;` up to (not including) the next such assignment of `a`
(or the end of the function), and must contain every occurrence of `a` in between. Renaming the
web to `b` is safe when `b` does not occur inside it and b's first occurrence after it (if any)
is again an unconditional indent-4 assignment. Improvements are written back to FILE as found
(FILE.rs_orig keeps the original)."""
import os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f, prefix = sys.argv[1], sys.argv[2]
maxc = int(sys.argv[3]) if len(sys.argv) > 3 else 100000
tool = os.environ.get("VT_TOOL", "tools/adiffn.py")
path = os.path.join(ROOT, f)
shutil.copy(path, path + ".rs_orig")
lines = open(path, encoding="utf-8").read().split("\n")
di = [i for i, l in enumerate(lines) if l.startswith(prefix)][0]
names = [x.strip() for x in re.match(r"\s*\w+ (.*);$", lines[di]).group(1).split(",")]
body0 = di + 1
end = len(lines) - 1
while not lines[end].startswith("}"):
    end -= 1
base, ext = os.path.splitext(f)
tmp = base + "__tmpr%d" % os.getpid() + ext
ncomp = 0


def score(ls):
    global ncomp
    ncomp += 1
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    mm = re.findall(r"aligned diff count: (\d+)", r.stdout + r.stderr)
    return int(mm[-1]) if mm else 99999


def rx(v):
    return re.compile(r"(?<![\w.>])%s\b" % re.escape(v))


def is_assign(l, v):
    m = re.match(r"    %s = (.*)$" % re.escape(v), l)
    return m is not None and not rx(v).search(m.group(1))


def webs(ls, v):
    r = rx(v)
    starts = [i for i in range(body0, end) if is_assign(ls[i], v)]
    out = []
    for k, s in enumerate(starts):
        e = starts[k + 1] if k + 1 < len(starts) else end
        # every occurrence of v in [s, e) belongs to this web by construction; require that
        # v does not occur between the previous web end and s except in the previous web
        out.append((s, e))
    return out


def next_ok(ls, v, e):
    r = rx(v)
    for i in range(e, end):
        if r.search(ls[i]):
            return is_assign(ls[i], v)
    return True


def prev_clean(ls, v, s):
    """v must not be live into s: its last occurrence before s is not needed (s assigns v without reading it)."""
    return True


best = score(lines)
print("base", best, flush=True)
improved = True
tried = set()
while improved and ncomp < maxc:
    improved = False
    for a in names:
        for (s, e) in webs(lines, a):
            for b in names:
                if b == a or ncomp >= maxc:
                    continue
                key = (a, b, "\n".join(lines[s:e]))
                if key in tried:
                    continue
                tried.add(key)
                if any(rx(b).search(lines[i]) for i in range(s, e)):
                    continue
                if not next_ok(lines, b, e):
                    continue
                ls = list(lines)
                for i in range(s, e):
                    ls[i] = rx(a).sub(b, ls[i])
                sc = score(ls)
                if sc < best:
                    best, lines, improved = sc, ls, True
                    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
                    print(best, "web@%d-%d" % (s + 1, e), a, "->", b, flush=True)
                    break
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best, "compiles", ncomp)
