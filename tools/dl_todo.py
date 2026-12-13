"""dl_todo.py: skip_dl.txt functions (auto-skipped DL builders, listed before -fforce-addr was found)
that are still unmatched, with size in instructions. usage: dl_todo.py [maxsize]"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
done = set()
for f in glob.glob("src/**/*.c", recursive=True):
    s = open(f, encoding="utf-8", errors="ignore").read()
    done |= set(re.findall(r"\bfunc_([0-9A-F]{8})\s*\([^;{)]*\)\s*\{", s))
    b = os.path.basename(f)[:8]
    if re.fullmatch(r"[0-9A-F]{8}", b):
        done.add(b)
# sizes from asm function splits if available
sizes = {}
for f in glob.glob("asm/**/*.s", recursive=True):
    b = os.path.basename(f)
    m = re.match(r"(?:func_)?([0-9A-F]{8})\.s$", b)
    if m:
        n = sum(1 for l in open(f, encoding="utf-8", errors="ignore") if re.match(r"\s*/\*\s*[0-9A-F]+", l) or re.match(r"^\s+[a-z]", l))
        sizes[m.group(1)] = n
mx = int(sys.argv[1]) if len(sys.argv) > 1 else 10**9
out = []
for l in open("docs/skip_dl.txt", encoding="utf-8"):
    m = re.match(r"([0-9A-F]{8})\s+(\S+)", l)
    if not m:
        continue
    a, blk = m.groups()
    if a in done:
        continue
    out.append((sizes.get(a, -1), a, blk))
out.sort()
for n, a, blk in out:
    if n <= mx:
        print(n, a, blk)
print(len(out), "unmatched of skip_dl")
