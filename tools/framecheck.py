"""framecheck.py [FILE...]: per draft, compare instruction count and stack frame (first 'addiu $sp, $sp, -N', and
how many callee-saved registers are stored) with the target. A frame / saved-register difference means a
missing or extra local living across a call (or a stack array / struct of different size); a length
difference is structural. Sorted by |length delta|. Default: every draft skip_pending points at."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIZE = {}
for seg in ("funcs", "overlay_0", "overlay_1", "overlay_2"):
    for l in open(os.path.join(ROOT, "asm", seg, "index.tsv")).readlines()[1:]:
        a, s = l.split()[:2]
        SIZE[a.upper()] = int(s) // 4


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


def shape(f):
    a = os.path.basename(f)[:8].upper()
    r = subprocess.run([sys.executable, "tools/cc.py", os.path.relpath(f, ROOT), "--diff"], cwd=ROOT,
                       capture_output=True, text=True, env=dict(os.environ, CC_TAG="_fc%d" % (abs(hash(f)) % 100000)))
    T, M = [], []
    for ln in r.stdout.splitlines()[1:]:
        m = re.match(r"^[0-9A-F]{8} (.*?)\s{2,}[|<> ]?\s*(.*)$", ln)
        if not m:
            continue
        if m.group(1).strip():
            T.append(m.group(1).strip())
        if m.group(2).strip():
            M.append(m.group(2).strip())
    T = T[:SIZE.get(a, len(T))]

    def frame(L):
        fr = next((int(x.group(1)) for x in (re.match(r"addiu \$sp, \$sp, -(\d+)$", s) for s in L[:4]) if x), 0)
        saved = sorted(set(re.findall(r"^sw (\$s\d|\$fp|\$ra), \d+\(\$sp\)$", "\n".join(L[:30]), re.M)))
        fsaved = len(re.findall(r"^sdc1 \$f\d+, \d+\(\$sp\)$", "\n".join(L[:40]), re.M))
        return fr, saved, fsaved
    return f, len(T), len(M), frame(T), frame(M)


files = [os.path.abspath(x) for x in sys.argv[1:]] or drafts()
with ThreadPoolExecutor(4) as ex:
    res = list(ex.map(shape, files))
res.sort(key=lambda x: -abs(x[2] - x[1]))
for f, nt, nm, ft, fm in res:
    flag = []
    if nt != nm:
        flag.append("len %+d" % (nm - nt))
    if ft[0] != fm[0]:
        flag.append("frame %d vs %d" % (fm[0], ft[0]))
    if ft[1] != fm[1]:
        flag.append("saved mine-target %s / target-mine %s" % (sorted(set(fm[1]) - set(ft[1])), sorted(set(ft[1]) - set(fm[1]))))
    if ft[2] != fm[2]:
        flag.append("fp-saved %d vs %d" % (fm[2], ft[2]))
    if flag:
        print("%-28s %s" % (os.path.relpath(f, ROOT), "; ".join(flag)))
print("%d drafts checked" % len(res))
