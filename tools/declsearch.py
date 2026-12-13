"""declsearch.py FILE 'prefix' : greedy adjacent-swap search on a declaration line
line must start with prefix (e.g. '    f32 spd,') and be '<indent><type> a, b, c;'"""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f, prefix = sys.argv[1], sys.argv[2]
tool = os.environ.get("VT_TOOL", "tools/adiffn.py")
path = os.path.join(ROOT, f)
src = open(path, encoding="utf-8").read()
lines = src.split("\n")
idx = [i for i, l in enumerate(lines) if l.startswith(prefix)][0]
m = re.match(r"(\s*\w+ )(.*);$", lines[idx])
head, names = m.group(1), [x.strip() for x in m.group(2).split(",")]
base, ext = os.path.splitext(f)
tmp = base + "__tmpd%d" % os.getpid() + ext


def score(ns):
    ls = list(lines)
    ls[idx] = head + ", ".join(ns) + ";"
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    mm = re.findall(r"aligned diff count: (\d+)", r.stdout + r.stderr)
    return int(mm[-1]) if mm else 99999


best = score(names)
print("base", best, flush=True)
improved = True
while improved:
    improved = False
    for i in range(len(names) - 1):
        ns = list(names)
        ns[i], ns[i + 1] = ns[i + 1], ns[i]
        s = score(ns)
        if s < best:
            best, names, improved = s, ns, True
            print(best, ", ".join(names), flush=True)
ls = list(lines)
ls[idx] = head + ", ".join(names) + ";"
open(path, "w", encoding="utf-8", newline="\n").write("\n".join(ls))
os.remove(os.path.join(ROOT, tmp))
print("final", best, ", ".join(names))
