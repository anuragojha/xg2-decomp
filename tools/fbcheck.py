"""fbcheck.py [--fix] [FILE...]: audit drafts for freshblock renames that may have changed the program. For every
block that declares 'T v_b;' (freshblock's fresh local for function-level v), check with freshblock's fixed,
conservative liveness rule that v's value at the end of that block is dead. A live one may mean the draft lost
a store the game needs (800CD200: 'ann = 6; rew = 8;' became dead 'ann_b/rew_b'; 801415E0, 800716E4 and
800B0B6C the same). --fix undoes each flagged rename (v_b -> v inside that block, declaration dropped), which is
always semantics-safe: if v really was dead nothing changes, if it was live the bug is gone.
Default files: every draft in drafts/ (fixes are written to the build/ original that drafts/ mirrors)."""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = sys.argv[1:]
fix = "--fix" in args
args = [a for a in args if a != "--fix"]
src = open(os.path.join(ROOT, "tools", "freshblock.py"), encoding="utf-8").read()
ns = {"__file__": os.path.join(ROOT, "tools", "freshblock.py")}
sys.argv, _argv = [sys.argv[0], "x.c"], sys.argv
exec(src.split("src = open(path")[0], ns)  # reuse blocks / dead_after / func_bounds
sys.argv = _argv


def flagged(L):
    out = []
    for (fa, fb) in ns["func_bounds"](L):
        for (s, e) in ns["blocks"](L, fa, fb):
            for k in range(s + 1, e):
                m = re.match(r"^\s+[\w ]+\s(\w+)_b;\s*$", L[k])
                if not m:
                    if L[k].strip() and not re.match(r"^\s+[\w ]+\s\w+;\s*$", L[k]):
                        break  # declarations only at the top of the block
                    continue
                v = m.group(1)
                mentions = [j for j in range(fa + 1, fb) if re.search(r"(?<![.>\w])%s\b" % re.escape(v), L[j])]
                if mentions and not ns["dead_after"](L, mentions, s, e, v):
                    out.append((s, e, k, v))
    return out


files = args or sorted(glob.glob(os.path.join(ROOT, "drafts", "**", "*.c"), recursive=True))
total = 0
for f in files:
    tgt = f
    rel = os.path.relpath(f, ROOT)
    if rel.startswith("drafts" + os.sep):
        tgt = os.path.join(ROOT, "build", rel[len("drafts") + 1:])
    L = open(tgt, encoding="utf-8").read().split("\n")
    hits = flagged(L)
    for (s, e, k, v) in hits:
        print("%s:%d: '%s' is live after the block that uses '%s_b'" % (os.path.relpath(tgt, ROOT), s + 1, v, v))
    total += len(hits)
    if fix and hits:
        # undo one rename at a time, bottom-up, re-deriving block bounds after each edit
        while True:
            h = flagged(L)
            if not h:
                break
            s, e, k, v = max(h, key=lambda x: x[2])
            for j in range(s + 1, e):
                L[j] = re.sub(r"\b%s_b\b" % re.escape(v), v, L[j])
            del L[k]
        open(tgt, "w", encoding="utf-8", newline="\n").write("\n".join(L))
print("%d possibly-live renames%s" % (total, " (undone)" if fix else ""))
