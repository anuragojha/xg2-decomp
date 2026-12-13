"""webcheck.py [--fix] [FILE...]: audit webren fresh-local renames ('v_N', N = source line webren split at). For
each declared 'T v_N;' whose base 'v' is also a local, the original v must be dead after the last mention of
v_N (otherwise later reads of v see a stale value: 8010F9BC 'sh_129 = 0x80'). --fix renames v_N back to v
(always semantics-safe: if v was dead nothing changes) and drops the declaration. Default: all drafts."""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import liveness  # noqa: E402

args = sys.argv[1:]
fix = "--fix" in args
args = [a for a in args if a != "--fix"]
files = args or sorted(glob.glob(os.path.join(ROOT, "drafts", "**", "*.c"), recursive=True))
total = 0
for f in files:
    tgt = f
    rel = os.path.relpath(f, ROOT)
    if rel.startswith("drafts" + os.sep):
        tgt = os.path.join(ROOT, "build", rel[len("drafts") + 1:])
    L = open(tgt, encoding="utf-8").read().split("\n")
    text = "\n".join(L)
    bad = []
    for m in re.finditer(r"(?m)^\s+([\w ]+?)\s+(\w+)_(\d+);\s*$", text):
        ty, base, fresh = m.group(1).strip(), m.group(2), "%s_%s" % (m.group(2), m.group(3))
        # webren declares 'T v_N;' with v's own type T; a same-named base of another type (blocklocal's q_N
        # next to a 'PR *q') is not a split
        if not re.search(r"(?m)^\s+%s\s+(?:[^;=()]*,\s*)?%s\s*[,;]" % (re.escape(ty), re.escape(base)), text):
            continue
        uses = [i for i, l in enumerate(L) if re.search(r"(?<![.>\w])%s\b" % re.escape(fresh), l) and not re.match(r"^\s+[\w ]+\b%s;\s*$" % re.escape(fresh), l)]
        if not uses:
            continue
        if not liveness.dead_after_line(L, uses[-1], base):
            bad.append((fresh, base, uses[-1] + 1))
    for fresh, base, ln in bad:
        print("%s:%d: '%s' renamed from '%s' but '%s' is live after it" % (os.path.relpath(tgt, ROOT), ln, fresh, base, base))
    total += len(bad)
    if fix and bad:
        for fresh, base, _ in bad:
            text = re.sub(r"(?m)^\s+[\w ]+\b%s;\s*\n" % re.escape(fresh), "", text)
            text = re.sub(r"(?<![.>\w])%s\b" % re.escape(fresh), base, text)
        open(tgt, "w", encoding="utf-8", newline="\n").write(text)
print("%d live webren splits%s" % (total, " (undone)" if fix else ""))
