"""argscan.py [FILE ...]: find calls whose ARGUMENT COUNT is probably wrong in a draft.
80146A4C's handlers really took a second argument (`func_80147E9C(r, v - 2)`); the tell was the target
setting $a1 just before the jal while ours didn't. For every jal in target and draft (matched in order, by
callee), list the argument registers ($a0-$a3, plus 16..28($sp) stores) written since the previous call/branch
target, and report callees where the target writes a register the draft never does (or vice versa).
Read-only. With no args, scans all drafts in perm/SCORES.txt."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ARG = re.compile(r"^\S+ (\w+(?:\.\w+)?) \$(a[0-3]|f1[24])\b")
SPA = re.compile(r"^\S+ s[wh]c?1? \$\w+, (1[6-9]|2[0-9]|3[0-9])\(\$sp\)")


def sides(f):
    r = subprocess.run([sys.executable, "tools/cc.py", f, "--diff"], cwd=ROOT, capture_output=True, text=True)
    T, M = [], []
    for ln in r.stdout.splitlines()[1:]:
        m = re.match(r"^([0-9A-F]{8}) (.*?)\s{2,}[|<> ]?\s*(.*)$", ln)
        if not m:
            continue
        a, b = m.group(2).strip(), m.group(3).strip()
        if a:
            T.append(a)
        if b:
            M.append(b)
    return T, M


def calls(lines):
    out, regs = [], set()
    pending = None
    for x in lines:
        if pending is not None:          # delay slot of the jal belongs to that call
            m = ARG.match("X " + x)
            if m and not x.startswith(("sw", "sh", "sb", "swc1", "beq", "bne")):
                pending[1].add(m.group(2))
            if SPA.match("X " + x):
                pending[1].add("sp")
            out.append(pending)
            pending, regs = None, set()
            continue
        if x.startswith(("jal ", "jalr ")):
            pending = (x.split()[1] if x.startswith("jal ") else "jalr", set(regs))
            continue
        if x.startswith(("j ", "jr ", "b", "L_")) or x.endswith(":"):
            regs = set()
        m = ARG.match("X " + x)
        if m and not x.startswith(("sw ", "sh ", "sb ", "swc1 ", "beq", "bne")):
            regs.add(m.group(2))
        if SPA.match("X " + x):
            regs.add("sp")
    return out


def scan(f):
    T, M = sides(f)
    ct, cm = calls(T), calls(M)
    rep = {}
    for (fa, ra), (fb, rb) in zip(ct, cm):
        if fa != fb:
            continue
        extra = ra - rb
        miss = rb - ra
        if extra or miss:
            rep.setdefault(fa, [set(), set()])
            rep[fa][0] |= extra
            rep[fa][1] |= miss
    return rep


files = sys.argv[1:]
if not files:
    files = [l.split()[1] for l in open(os.path.join(ROOT, "perm", "SCORES.txt")) if l.strip()]
for f in files:
    if not os.path.exists(os.path.join(ROOT, f)):
        continue
    rep = scan(f)
    hits = ["%s target+%s ours+%s" % (k, ",".join(sorted(v[0])) or "-", ",".join(sorted(v[1])) or "-")
            for k, v in rep.items() if any(r.startswith("a") or r == "sp" for r in v[0] | v[1])]
    if hits:
        print(f, "|", "; ".join(hits[:4]), flush=True)
