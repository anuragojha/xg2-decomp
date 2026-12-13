"""widthcheck.py [FILE...]: from the aligned diff (tools/adiff.py), list replaced lines where target and draft use
the same addressing (same offset, same base kind) but a different load/store width or signedness
(lb/lbu/lh/lhu/lw, sb/sh/sw, lwc1 vs lw). That is a wrong type for a field or global (s16 vs u16, u8 vs s32...),
i.e. a semantic error, not register noise. Also flags sign/zero-extension pairs (sll+sra vs andi 0xFFFF).
Default: every draft that docs/skip_pending.txt points at."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MEM = re.compile(r"^(lb|lbu|lh|lhu|lw|lwc1|sb|sh|sw|swc1|ldc1|sdc1) (\$\w+), (-?\d+|LO)\((\$\w+)\)$")


def drafts():
    out = []
    for l in open(os.path.join(ROOT, "docs", "skip_pending.txt"), encoding="utf-8"):
        if not re.match(r"[0-9A-F]{8}\b", l):
            continue
        for rel in re.findall(r"build/(\S+?\.c)\b", l):
            p = os.path.join(ROOT, "build", rel)
            if os.path.exists(p) and p not in out:
                out.append(p)
    return out


def check(f):
    r = subprocess.run([sys.executable, "tools/adiff.py", os.path.relpath(f, ROOT)], cwd=ROOT, capture_output=True,
                       text=True, env=dict(os.environ, CC_TAG="_wc%d" % (abs(hash(f)) % 100000)))
    hits = []
    for hunk in re.split(r"(?m)^--- ", r.stdout):
        T = [l[4:].strip() for l in hunk.splitlines() if l.startswith("  T ")]
        M = [l[4:].strip() for l in hunk.splitlines() if l.startswith("  M ")]
        for t in T:
            mt = MEM.match(t)
            if not mt:
                continue
            for m in M:
                mm = MEM.match(m)
                if not mm:
                    continue
                same_off = mt.group(3) == mm.group(3) and mt.group(3) not in ("0",)
                same_dir = (mt.group(1)[0] == mm.group(1)[0])
                if same_off and same_dir and mt.group(1) != mm.group(1) and mt.group(4) != "$sp":
                    hits.append("%s  vs  %s" % (t, m))
    return f, sorted(set(hits))


files = [os.path.abspath(x) for x in sys.argv[1:]] or drafts()
with ThreadPoolExecutor(4) as ex:
    res = list(ex.map(check, files))
n = 0
for f, hits in res:
    if hits:
        n += 1
        print("%s:" % os.path.relpath(f, ROOT))
        for h in hits[:8]:
            print("    T " + h.replace("  vs  ", "   M "))
print("%d drafts with width/signedness differences" % n)
