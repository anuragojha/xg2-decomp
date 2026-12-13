"""paramcopy.py FILE: try every subset of the function's parameters being copied into same-named locals at the top
('void f(u32 dev, u8 *dst_A, s32 len) { u8 *dst = dst_A; ...'). A parameter copy gives the value its own pseudo,
which changes how GCC saves/assigns the incoming $a registers. Existing 'T v = v_A;' copies are recognised and can
be dropped. Behaviour is identical in every variant. 8004D1C8 matched with only dst copied (4 -> 0).
Writes FILE back on improvement. Metric VT_TOOL (default tools/adiff.py). Only the first function in FILE."""
import itertools, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmppc%d.c" % os.getpid()


def sc(s):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write(s)
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True,
                       env=dict(os.environ, CC_TAG="_pc%d" % os.getpid()))
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


s = open(path, encoding="utf-8").read()
addr = os.path.basename(f)[:8].upper()
m = re.search(r"\b(func_%s)\s*\(([^)]*)\)\s*\{" % addr, s)
if not m or m.group(2).strip() in ("", "void"):
    print("%s: no params" % f)
    sys.exit(0)
params = []
for p in m.group(2).split(","):
    pm = re.match(r"\s*(.*?)(\w+)\s*$", p)
    if not pm or "(" in p or "[" in p:
        print("%s: unsupported param list" % f); sys.exit(0)
    params.append((pm.group(1).strip(), pm.group(2)))
body_start = m.end()
# existing copies 'T v = v_A;' right at the top of the body
body = s[body_start:]
existing = {}
for ty, nm in params:
    if nm.endswith("_A"):
        base = nm[:-2]
        cm = re.match(r"(\s*(?:[^;{}]*?;\s*)*?)\s*%s\s*\**\s*%s\s*=\s*%s\s*;" % (re.escape(ty.rstrip("* ").strip()) if ty else r"\w+", re.escape(base), re.escape(nm)), body)
        cm2 = re.search(r"[^;{}]*\b%s\s*=\s*%s\s*;" % (re.escape(base), re.escape(nm)), body)
        if cm2:
            existing[nm] = (base, cm2.group(0))
names = [(ty, existing[nm][0] if nm in existing else nm) for ty, nm in params]
clean_body = body
for nm, (base, text) in existing.items():
    clean_body = clean_body.replace(text, "", 1)


def build(subset):
    sig = []
    copies = []
    for i, (ty, nm) in enumerate(names):
        if i in subset:
            sig.append("%s%s_A" % (ty + (" " if ty and not ty.endswith("*") else ""), nm))
            copies.append(" %s%s = %s_A;" % (ty + (" " if ty and not ty.endswith("*") else ""), nm, nm))
        else:
            sig.append("%s%s" % (ty + (" " if ty and not ty.endswith("*") else ""), nm))
    return s[:m.start()] + "%s(%s) {" % (m.group(1), ", ".join(sig)) + "".join(copies) + clean_body


base_score = sc(s)
best, best_s, best_sub = base_score, s, None
maxk = len(names) if len(names) <= 6 else int(os.environ.get("PC_MAXK", "2"))
for k in range(maxk + 1):
    for sub in itertools.combinations(range(len(names)), k):
        v = sc(build(set(sub)))
        if v < best:
            best, best_s, best_sub = v, build(set(sub)), sub
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("%s: %d -> %d%s" % (f, base_score, best, " (copy %s)" % [names[i][1] for i in best_sub] if best_sub is not None else ""))
if best < base_score:
    open(path, "w", encoding="utf-8", newline="\n").write(best_s)
