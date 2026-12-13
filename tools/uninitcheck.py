"""uninitcheck.py [FILE...]: flag draft locals whose first textual mention is a read (not 'v = ...', not '&v',
not an initialised declaration). A read of an uninitialised local is a classic permuter hack (8005D9BC,
8010ACFC were rejected for it) and makes a draft semantically meaningless. Textual first mention can be a
false positive in loops written bottom-up (goto), so review each hit. Default: drafts/."""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from liveness import kill_stmt

DECL = re.compile(r"(?m)^\s*(?:register\s+|const\s+|unsigned\s+|signed\s+|struct\s+)*([A-Za-z_]\w*)\s+"
                  r"((?:\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?\s*,\s*)*\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?)\s*;")
KW = {"return", "goto", "case", "else", "do", "break", "continue", "sizeof"}
files = sys.argv[1:] or sorted(glob.glob(os.path.join(ROOT, "drafts", "**", "*.c"), recursive=True))
n = 0
for f in files:
    s = open(f, encoding="utf-8", errors="replace").read()
    s = re.sub(r"/\*.*?\*/|//[^\n]*", "", s, flags=re.S)
    for fm in re.finditer(r"\n[A-Za-z_][\w \*]*\b(func_[0-9A-Fa-f]{8}\w*)\s*\([^)]*\)\s*\{", s):
        i = fm.end() - 1
        d, j = 0, i
        while j < len(s):
            d += {"{": 1, "}": -1}.get(s[j], 0)
            if d == 0:
                break
            j += 1
        body = s[i:j]
        names = {}
        for m in DECL.finditer(body):
            if m.group(1) in KW:
                continue
            for part in m.group(2).split(","):
                nm = re.match(r"\s*(\**)\s*([A-Za-z_]\w*)(\[)?", part)
                if nm and not nm.group(3):  # arrays are filled through stores; skip
                    names[nm.group(2)] = m.end()
        lines = body.split("\n")
        for v, decl_end in names.items():
            p = re.compile(r"(?<![.>\w])%s\b" % re.escape(v))
            off = 0
            for line in lines:
                start = off
                off += len(line) + 1
                if start < decl_end or not p.search(line):
                    continue
                if DECL.match(line) and p.search(line):
                    break  # shadowing declaration
                mm = p.search(line)
                pre, post = line[:mm.start()], line[mm.end():]
                # any write form counts: 'v = ...' (also chained / inside an expression / after a label),
                # a member store 'v.x = ...' / 'v.a[i] = ...', or taking the address
                if re.match(r"\s*=(?!=)", post) or re.match(r"(\s*(\.\w+|\[[^\]]*\]))+\s*=(?!=)", post) \
                        or re.search(r"&\s*$", pre):
                    break
                print("%s: %s: '%s' first used before set: %s" % (os.path.relpath(f, ROOT), fm.group(1), v, line.strip()[:90]))
                n += 1
                break
print("%d possibly-uninitialised locals" % n)
