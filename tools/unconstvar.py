"""unconstvar.py FILE...: for each m2c/constvar-style local `kNN_NN` that only ever holds one constant
(`k = C;` assignments with the same C, no other writes), inline the literal and drop the variable; keep the
change if adiff improves, or if adiff ties and adiffr (structure) improves."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)

def score(path, tool, tag):
    env = dict(os.environ, CC_TAG="_uc%d_%d" % (os.getpid(), tag))
    r = subprocess.run([sys.executable, tool, path], capture_output=True, text=True, env=env)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9

def both(s, f):
    tmp = f[:-2] + "__tmpu%d.c" % os.getpid()
    open(tmp, "w", encoding="utf-8", newline="\n").write(s)
    r = (score(tmp, "tools/adiff.py", 1), score(tmp, "tools/adiffr.py", 2))
    os.remove(tmp)
    return r

for f in sys.argv[1:]:
    s = open(f, encoding="utf-8").read()
    base = both(s, f)
    cur, best = s, base
    for v in sorted(set(re.findall(r"\b(k\d+_\d+)\b", s))):
        rx = re.compile(r"(?<![.>\w])%s\b" % v)
        assigns = re.findall(r"(?<![.>\w])%s\s*=\s*(-?(?:0x[0-9A-Fa-f]+|\d+))\s*;" % v, cur)
        writes = re.findall(r"(?<![.>\w])%s\s*(?:[-+*/|&^]=|\+\+|--)|(?:\+\+|--)%s\b" % (v, v), cur)
        if not assigns or len(set(assigns)) != 1 or writes or re.search(r"for \([^;]*%s" % v, cur):
            continue
        c = assigns[0]
        t = re.sub(r"^[ \t]*%s\s*=\s*%s\s*;[ \t]*\n" % (v, re.escape(c)), "", cur, flags=re.M)
        t = re.sub(r"^([ \t]*)(?:s8|u8|s16|u16|s32|u32|int)\s+%s\s*;[ \t]*\n" % v, "", t, flags=re.M)
        t = rx.sub(c, t)
        r = both(t, f)
        print(f"{f}: inline {v}={c}: {best} -> {r}", flush=True)
        if r[0] < best[0] or (r[0] == best[0] and r[1] < best[1]):
            cur, best = t, r
    if cur != s:
        open(f, "w", encoding="utf-8", newline="\n").write(cur)
    print(f"{f}: {base} -> {best}")
