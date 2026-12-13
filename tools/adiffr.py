"""adiffr.py FILE: like adiff.py but with every register name replaced by R, so it counts only
opcode/offset/shape differences. A draft at adiffr 0 but adiff > 0 is a pure register-allocation tie.
Use as VT_TOOL for tools that change allocation-relevant shape (roleswap.py)."""
import difflib, re, subprocess, sys
r = subprocess.run([sys.executable, 'tools/cc.py', sys.argv[1], '--diff'] + sys.argv[2:], capture_output=True, text=True)
if 'CC ERROR' in r.stdout or ' ERR ' in r.stdout or 'Traceback' in r.stderr or r.returncode not in (0, 1):
    print(r.stdout[-2000:])
    print('aligned diff count: 999999 (compile error)')
    sys.exit(2)
L, R = [], []
for ln in r.stdout.splitlines()[1:]:
    m = re.match(r'^[0-9A-F]{8} (.*?)\s{2,}[|<> ]?\s*(.*)$', ln)
    if not m:
        continue
    a, b = m.group(1).strip(), m.group(2).strip()
    def norm(s):
        s = re.sub(r'L_[0-9A-F]+', 'L', s)
        s = re.sub(r'^lui \$at, \S+$', 'lui $at, HI', s)
        s = re.sub(r', -?\d+\(\$at\)$', ', LO($at)', s)
        return re.sub(r'\$(?!at\b|zero\b|sp\b|ra\b)[a-z0-9]+', 'R', s)
    if a:
        L.append(norm(a))
    if b:
        R.append(norm(b))
sm = difflib.SequenceMatcher(None, L, R, autojunk=False)
n = 0
for op, i1, i2, j1, j2 in sm.get_opcodes():
    if op == 'equal':
        continue
    n += max(i2 - i1, j2 - j1)
    print(f'--- {op} target[{i1}:{i2}] mine[{j1}:{j2}]')
    for k in range(i1, i2):
        print('  T', L[k])
    for k in range(j1, j2):
        print('  M', R[k])
print('aligned diff count:', n)
