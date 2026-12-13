#!/usr/bin/env python3
"""Port functions from src/matched_funcs.c into self-contained src/funcs/<ADDR>.c files.
For each function: pull in the latest typedef/extern/prototype statements that it (transitively) uses,
auto-add `extern s32 X;` for undeclared identifiers, then verify with tools/cc.py.
Writes only verified matches; prints the rest."""
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(__file__))
import cc

SRC = "src/matched_funcs.c"
text = open(SRC).read()
text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
text = re.sub(r"//[^\n]*", "", text)

# split into top-level statements
items = []
depth = 0; cur = ""
for ch in text:
    cur += ch
    if ch == "{": depth += 1
    elif ch == "}":
        depth -= 1
        if depth == 0:
            # function body ends (or struct body: those end with ';' later)
            if re.match(r"\s*(typedef|struct|union|enum)\b", cur):
                continue
            items.append(cur.strip()); cur = ""
    elif ch == ";" and depth == 0:
        items.append(cur.strip()); cur = ""

ID = re.compile(r"[A-Za-z_]\w*")


def declared_names(stmt):
    s = stmt
    if s.startswith("typedef"):
        m = re.search(r"(\w+)\s*(\[[^\]]*\])?\s*;$", s)
        return {m.group(1)} if m else set()
    # extern / prototype: names followed by , ; ( [ at depth 0 of the declarator list
    s2 = re.sub(r"\{.*\}", "", s, flags=re.S)
    s2 = re.sub(r"\([^()]*\)", "()", s2)
    s2 = re.sub(r"\([^()]*\)", "()", s2)
    names = set(re.findall(r"(\w+)\s*(?:\(\)|\[[^\]]*\])*\s*[,;=]", s2))
    return {n for n in names if n not in ("void", "s32", "u32", "f32")}


TR = "typedef struct { s32 a; s16 b; s16 pad; f32 c; s32 d; u8 e; u8 g; u8 pad2[2]; } R;"
TAB = "typedef struct { s32 a; s32 b; s32 c; s32 d; } TAB16;"
OVR = {
    "D_80163720": ["extern s32 D_80163720[];"],
    "D_801823D0": ["typedef struct { s32 a; s32 b; } H8;", "extern H8 *D_801823D0;"],
    "D_80090D00": ["extern u8 *D_80090D00;"],
    "D_8004B7B0": ["typedef struct { s32 a; s32 b; s32 c; s32 d; } E16;", "extern E16 D_8004B7B0[];", "s32 *func_8004D7A0();"],
    "D_80180B38": [TR, "extern R D_80180B38[];"],
    "D_801887D0": ["typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C; u8 pad[0x31C - 0x20]; s32 v[4]; } GG;", "extern GG D_801887D0;"],
    "D_80092D38": [TAB, "extern TAB16 *D_80092D38;"],
    "D_8004B8B0": ["extern E16 D_8004B8B0[];", "s32 *func_8004D7A0();"],
}
BASIC = set(re.findall(r"(\w+)\s*;", open("include/common.h").read()))
funcs = []
decls = []
for idx, it in enumerate(items):
    m = re.match(r"[\w\s\*]*?\b(func_([0-9A-F]{8}))\s*\([^;{]*\)\s*\{", it, re.S)
    if m:
        funcs.append((idx, m.group(2), it))
    else:
        nm = declared_names(it)
        if nm & BASIC:
            continue
        decls.append((idx, it, nm))

os.makedirs("build/port", exist_ok=True)
ok = []; bad = []
only = set(sys.argv[1:])
for idx, addr, body in funcs:
    if only and addr not in only:
        continue
    if os.path.exists(f"src/funcs/{addr}.c"):
        continue
    prev = [d for d in decls if d[0] < idx]
    need = set(ID.findall(body))
    chosen = []; have = set()
    changed = True
    while changed:
        changed = False
        for d in reversed(prev):
            if d in chosen: continue
            names = d[2]
            if names & need and not (names & have):
                chosen.append(d); have |= names
                need |= set(ID.findall(d[1])); changed = True
    chosen.sort()
    extra = []
    for attempt in range(4):
        src = "\n".join([x[1] for x in chosen] + extra + [body]) + "\n"
        path = f"build/port/{addr}.c"
        open(path, "w").write(src)
        r = subprocess.run([sys.executable, "tools/cc.py", path], capture_output=True, text=True)
        out = r.stdout.strip()
        und = re.findall(r"`(\w+)' undeclared", out)
        if und:
            for u in sorted(set(und)):
                for line in OVR.get(u, [f"extern s32 {u};"]):
                    if line not in extra:
                        extra.append(line)
            continue
        break
    def score(o):
        m2 = re.search(r"(\d+) insn differ", o)
        return 0 if o.endswith("MATCH") else (int(m2.group(1)) if m2 else 9999)
    if not out.endswith("MATCH"):
        # try turning auto `extern s32 X;` into arrays, one by one, keeping improvements
        best = score(out)
        for k, line in enumerate(list(extra)):
            mm = re.fullmatch(r"extern s32 (\w+);", line)
            if not mm or best == 0:
                continue
            trial = extra[:k] + [f"extern u8 {mm.group(1)}[];"] + extra[k + 1:]
            src2 = "\n".join([x[1] for x in chosen] + trial + [body]) + "\n"
            open(path, "w").write(src2)
            r = subprocess.run([sys.executable, "tools/cc.py", path], capture_output=True, text=True)
            o2 = r.stdout.strip()
            if score(o2) < best:
                best = score(o2); extra = trial; out = o2; src = src2
        open(path, "w").write(src)
    if out.endswith("MATCH"):
        open(f"src/funcs/{addr}.c", "w").write(src); ok.append(addr)
    else:
        bad.append((addr, out.splitlines()[0][:200] if out else "?"))
print("ported", len(ok))
for a, o in bad:
    print("FAIL", a, o)
