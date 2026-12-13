"""callcheck.py [FILE...]: compare the multiset of called functions (jal targets) in each draft's compiled code
with the target function. A missing or extra call is a structural / semantic difference that no register or
scheduling fix can explain (wrong draft, dropped branch, merged duplicate call). Default: every draft that
docs/skip_pending.txt points at. Uses tools/cc.py --diff (two-column listing: target | mine)."""
import collections, glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def drafts():
    out = []
    for l in open(os.path.join(ROOT, "docs", "skip_pending.txt"), encoding="utf-8"):
        m = re.match(r"([0-9A-F]{8})\b", l)
        if not m:
            continue
        for rel in re.findall(r"build/(\S+?\.c)\b", l):
            p = os.path.join(ROOT, "build", rel)
            if os.path.exists(p) and p not in out:
                out.append(p)
    return out


def calls(f):
    r = subprocess.run([sys.executable, "tools/cc.py", os.path.relpath(f, ROOT), "--diff"], cwd=ROOT,
                       capture_output=True, text=True, env=dict(os.environ, CC_TAG="_cc%d" % (abs(hash(f)) % 100000)))
    t, m = collections.Counter(), collections.Counter()
    for line in r.stdout.splitlines():
        if "|" in line:
            a, b = line.split("|", 1)
            for side, cnt in ((a, t), (b, m)):
                j = re.search(r"\bjal\s+(\w+)", side)
                if j:
                    cnt[j.group(1)] += 1
            continue
        js = list(re.finditer(r"\bjal\s+(\w+)", line))
        if len(js) == 2:  # identical line: target and mine side by side
            t[js[0].group(1)] += 1
            m[js[1].group(1)] += 1
        elif len(js) == 1:  # one-sided line ('<' / '>' or a column left blank)
            (t if js[0].start() < 50 else m)[js[0].group(1)] += 1
    return f, t, m, r.returncode


files = [os.path.abspath(x) for x in sys.argv[1:]] or drafts()
with ThreadPoolExecutor(4) as ex:
    res = list(ex.map(calls, files))
bad = 0
for f, t, m, rc in res:
    if not t and not m:
        continue
    miss = t - m
    extra = m - t
    if miss or extra:
        bad += 1
        print("%s: missing %s extra %s" % (os.path.relpath(f, ROOT), dict(miss), dict(extra)))
print("%d drafts with a different call set" % bad)
