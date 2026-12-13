"""gotoloop.py FILE LINE_PREFIX: turn the first `for (i = A; cond; i++) {` matching prefix into a goto loop."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f, pref = sys.argv[1], sys.argv[2]
mode = sys.argv[3] if len(sys.argv) > 3 else "bottom"
L = open(ROOT + "\\" + f.replace("/", "\\"), encoding="utf-8").read().split("\n")
h = next(k for k, l in enumerate(L) if l.strip().startswith(pref))
m = re.match(r"^(\s*)for \(([^;]*);\s*([^;]*);\s*([^)]*)\)\s*\{\s*$", L[h])
ind, init, cond, step = m.groups()
depth, e = 0, None
for j in range(h, len(L)):
    depth += L[j].count("{") - L[j].count("}")
    if depth <= 0 and j > h:
        e = j
        break
body = L[h + 1:e]
lab = "loop_%d" % h
if mode == "bottom":   # do-while shape with a guard
    new = [ind + init + ";", ind + "if (%s) {" % cond, lab + ":"] + body + [ind + "    " + step + ";", ind + "    if (%s) goto %s;" % (cond, lab), ind + "}"]
else:                   # top test
    new = [ind + init + ";", lab + ":", ind + "if (%s) {" % cond] + body + [ind + "    " + step + ";", ind + "    goto %s;" % lab, ind + "}"]
out = L[:h] + new + L[e + 1:]
o = ROOT + "\\" + f.replace("/", "\\")[:-2] + "__gl.c"
open(o, "w", encoding="utf-8", newline="\n").write("\n".join(out))
r = subprocess.run([sys.executable, "tools/adiff.py", f[:-2] + "__gl.c"], cwd=ROOT, capture_output=True, text=True)
print(mode, re.search(r"aligned diff count: (\d+)", r.stdout).group(0) if "aligned" in r.stdout else r.stdout[-300:])
