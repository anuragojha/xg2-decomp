"""undowhile.py FILE [--write]: the inverse of dowhile.py. Tries removing each 'do { ... } while (0);' wrapper
(keeping its body), one at a time and all at once, and reports the aligned score of each. Many wrappers in the
drafts are permuter leftovers that only nudged one spot; removing them can fix pointer CSE elsewhere
(800AD77C 36 -> 3: three Gfx stores inside two wrappers split the D_80173CC0 base). Greedy with --write: applies
the best improving removal, rescans, writes FILE back. Metric VT_TOOL (default tools/adiff.py)."""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
write = "--write" in sys.argv
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = os.path.join(os.path.dirname(f), "__tmpudw%d" % os.getpid(), os.path.basename(f))


def sc(s):
    os.makedirs(os.path.join(ROOT, os.path.dirname(tmp)), exist_ok=True)
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, CC_TAG="_udw%d" % os.getpid()))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


def wrappers(s):
    """(start, end, body) for every do { ... } while (0); in s."""
    out = []
    for m in re.finditer(r"\bdo\s*\{", s):
        depth, i = 1, m.end()
        while i < len(s) and depth:
            if s[i] == "{":
                depth += 1
            elif s[i] == "}":
                depth -= 1
            i += 1
        if depth:
            continue
        t = re.match(r"\s*while\s*\(\s*0\s*\)\s*;", s[i:])
        if not t:
            continue
        out.append((m.start(), i + t.end(), s[m.end():i - 1]))
    return out


def remove(s, w):
    a, b, body = w
    return s[:a] + body.strip("\n") .rstrip() + s[b:]


src = open(path, encoding="utf-8").read()
best = sc(src)
print("base", best)
while True:
    ws = wrappers(src)
    if not ws:
        break
    results = []
    for k, w in enumerate(ws):
        v = remove(src, w)
        results.append((sc(v), k, v))
        print("  remove #%d (line %d): %d" % (k, src[:w[0]].count("\n") + 1, results[-1][0]))
    allv = src
    for w in reversed(ws):
        allv = remove(allv, w)
    print("  remove all: %d" % sc(allv))
    results.sort(key=lambda r: r[0])
    if not write or results[0][0] >= best:
        break
    best, src = results[0][0], results[0][2]
    open(path, "w", encoding="utf-8", newline="\n").write(src)
    print("applied -> %d" % best)
try:
    os.remove(os.path.join(ROOT, tmp))
    os.rmdir(os.path.join(ROOT, os.path.dirname(tmp)))
except OSError:
    pass
print("best", best)
