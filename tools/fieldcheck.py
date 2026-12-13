"""fieldcheck.py [FILE...]: compare the SET of (load/store opcode, offset) pairs used off non-stack base registers,
draft vs target. An offset the target accesses that the draft never does (or the reverse) usually means a wrong
struct member / field width / array stride - a semantic error that register work can't fix. Global symbol
accesses (%lo offsets after a lui) are included, so a wrong global shows up too. Stack ($sp) slots are
ignored. Default: every draft skip_pending points at; prints only drafts with differences."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIZE = {}
for seg in ("funcs", "overlay_0", "overlay_1", "overlay_2"):
    for l in open(os.path.join(ROOT, "asm", seg, "index.tsv")).readlines()[1:]:
        a, s = l.split()[:2]
        SIZE[a.upper()] = int(s) // 4
MEM = re.compile(r"^(lb|lbu|lh|lhu|lw|lwl|lwr|sb|sh|sw|swl|swr|lwc1|swc1|ldc1|sdc1) \$\w+, (-?\d+)\((\$\w+)\)$")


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


def fields(f):
    a = os.path.basename(f)[:8].upper()
    r = subprocess.run([sys.executable, "tools/cc.py", os.path.relpath(f, ROOT), "--diff"], cwd=ROOT,
                       capture_output=True, text=True, env=dict(os.environ, CC_TAG="_fd%d" % (abs(hash(f)) % 100000)))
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

    def acc(L):
        s = set()
        for x in L:
            mm = MEM.match(x)
            # $sp = stack slots; $at = rodata float constants (target resolved, draft shows the reloc offset)
            if mm and mm.group(3) not in ("$sp", "$at"):
                op = mm.group(1)
                kind = ("L" if op[0] == "l" else "S") + {"b": "8", "h": "16", "w": "32", "c": "F", "d": "D"}.get(op[1] if op[1] != "w" or len(op) == 2 else "w", "32")
                if op in ("lwc1", "swc1"):
                    kind = kind[0] + "F"
                if op in ("ldc1", "sdc1"):
                    kind = kind[0] + "D"
                s.add((kind, int(mm.group(2))))
        return s
    return f, acc(T), acc(M), bool(M)


files = [os.path.abspath(x) for x in sys.argv[1:]] or drafts()
with ThreadPoolExecutor(4) as ex:
    res = list(ex.map(fields, files))
rows = []
for f, t, m, ok in res:
    if not ok:
        continue
    miss, extra = sorted(t - m), sorted(m - t)
    if miss or extra:
        rows.append((len(miss) + len(extra), f, miss, extra))
rows.sort(key=lambda r: -r[0])
for n, f, miss, extra in rows:
    fmt = lambda L: " ".join("%s@%d" % x for x in L[:12]) + (" ..." if len(L) > 12 else "")
    print("%-28s target-only: %s | draft-only: %s" % (os.path.relpath(f, ROOT), fmt(miss), fmt(extra)))
print("%d of %d drafts differ" % (len(rows), len(res)))
