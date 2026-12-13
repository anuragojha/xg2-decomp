"""constcheck.py [FILE...]: compare the SET of immediate constants (addiu rX, $zero, K / slti / sltiu / andi / ori /
xori, and non-address lui upper halves), draft vs target. A constant only one side uses usually means a
wrong number, comparison or mask in the draft (a semantic error) - or a constant the compiler folded
differently, so review each hit. Stack/pointer arithmetic (addiu with a non-zero base) is ignored.
Default: every draft skip_pending points at; prints only drafts with differences."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIZE = {}
for seg in ("funcs", "overlay_0", "overlay_1", "overlay_2"):
    for l in open(os.path.join(ROOT, "asm", seg, "index.tsv")).readlines()[1:]:
        a, s = l.split()[:2]
        SIZE[a.upper()] = int(s) // 4
PAT = [
    (re.compile(r"^addiu \$\w+, \$zero, (-?\d+)$"), "li"),
    (re.compile(r"^(?:slti|sltiu) \$\w+, \$\w+, (-?\d+)$"), "cmp"),
    (re.compile(r"^(?:andi|ori|xori) \$\w+, \$\w+, (0x[0-9A-Fa-f]+|\d+)$"), "bit"),
    (re.compile(r"^lui \$\w+, (0x[0-9A-Fa-f]+)$"), "hi"),
]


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


def consts(f):
    a = os.path.basename(f)[:8].upper()
    r = subprocess.run([sys.executable, "tools/cc.py", os.path.relpath(f, ROOT), "--diff"], cwd=ROOT,
                       capture_output=True, text=True, env=dict(os.environ, CC_TAG="_ct%d" % (abs(hash(f)) % 100000)))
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

    def cs(L):
        s = set()
        for x in L:
            for p, k in PAT:
                mm = p.match(x)
                if mm:
                    v = int(mm.group(1), 0)
                    if k == "hi" and (0x8000 <= v <= 0x80FF or v == 0):
                        continue  # address upper halves (target resolved, draft reloc 0)
                    s.add((k, v))
        return s
    return f, cs(T), cs(M), bool(M)


files = [os.path.abspath(x) for x in sys.argv[1:]] or drafts()
with ThreadPoolExecutor(4) as ex:
    res = list(ex.map(consts, files))
rows = []
for f, t, m, ok in res:
    if ok and (t - m or m - t):
        rows.append((len(t ^ m), f, sorted(t - m), sorted(m - t)))
rows.sort(key=lambda r: -r[0])
fmt = lambda L: " ".join("%s:%s" % (k, hex(v) if k in ("bit", "hi") else v) for k, v in L[:10]) + (" ..." if len(L) > 10 else "")
for n, f, miss, extra in rows:
    print("%-28s target-only: %s | draft-only: %s" % (os.path.relpath(f, ROOT), fmt(miss), fmt(extra)))
print("%d of %d drafts differ" % (len(rows), len(res)))
