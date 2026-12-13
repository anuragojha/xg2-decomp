"""sinkstmt.py FILE: 800A6F58 went 26 -> 17 when `if (c) s = A; else s = B; call(s);` became
`if (c) { s = A; call(s); } else { call(B); }`: the original duplicated the call into both arms and cross-jumping
then merged the common tail differently. For every plain if/else (no else-if) at some indent:
  - sink: the simple statement right after the closing `}` is moved to the end of both arms (only when neither
    arm ends in return/break/continue/goto); variants also substitute, in one arm, a variable that arm's last
    statement assigns (`v = E;`, E with no calls/++/--) into the sunk statement and drop that assignment, when v
    is not mentioned after the sunk statement;
  - hoist: when both arms end with the same simple statement, it moves after the if/else.
All value-preserving. Best strict improvement on VT_TOOL (default tools/adiff.py), repeated until stuck."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
tool = os.environ.get("VT_TOOL", "tools/adiff.py")
path = os.path.join(ROOT, f)
tmp = f[:-2] + "__tmpsk%d.c" % os.getpid()
KW = ("if", "else", "for", "while", "do", "switch", "case", "default", "return", "break", "continue", "goto", "}")


def score(ls):
    open(os.path.join(ROOT, tmp), "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    r = subprocess.run([sys.executable, tool, tmp], cwd=ROOT, capture_output=True, text=True)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 99999


def simple(x):
    t = x.strip()
    return t.endswith(";") and "{" not in t and "}" not in t and not re.match(r"^(%s)\b" % "|".join(KW[:-1]), t)


def close_of(ls, i):
    d = 0
    for j in range(i, len(ls)):
        d += ls[j].count("{") - ls[j].count("}")
        if d == 0 and j > i:
            return j
        if d == 0 and j == i and "{" in ls[i]:
            continue
    return None


def ifelses(ls):
    for i, x in enumerate(ls):
        m = re.match(r"^(\s*)if \(.*\) \{\s*$", x)
        if not m:
            continue
        ind = m.group(1)
        d, mid = 0, None
        for j in range(i, len(ls)):
            d += ls[j].count("{") - ls[j].count("}")
            if d == 1 and j > i and ls[j] == ind + "} else {":
                mid = j
                break
            if d <= 0 and j > i:
                break
        if mid is None:
            continue
        d, end = 0, None
        for j in range(mid, len(ls)):
            if j == mid:
                d = 1
                continue
            d += ls[j].count("{") - ls[j].count("}")
            if d == 0:
                end = j
                break
        if end is not None and ls[end] == ind + "}":
            yield i, mid, end, ind


def ends_jump(line):
    return re.match(r"^\s*(return|break|continue|goto)\b", line) is not None


def variants(ls):
    for i, mid, end, ind in ifelses(ls):
        a_last, b_last = ls[mid - 1], ls[end - 1]
        inner = ind + "    "
        # sink
        if end + 1 < len(ls) and ls[end + 1].startswith(ind) and not ls[end + 1][len(ind):len(ind) + 1].isspace() \
                and simple(ls[end + 1]) and not ends_jump(a_last) and not ends_jump(b_last):
            S = ls[end + 1].strip()
            base = ls[:mid] + [inner + S] + ls[mid:end] + [inner + S] + ls[end:end + 1] + ls[end + 2:]
            yield "sink@%d" % i, base
            later = "\n".join(ls[end + 2:])
            for arm, last_idx in (("a", mid - 1), ("b", end - 1)):
                m = re.match(r"^\s*([a-z_]\w*) = ([^;]+);\s*$", ls[last_idx])
                if not m:
                    continue
                v, e = m.groups()
                if re.search(r"\w\s*\(|\+\+|--", e) or re.search(r"(?<![.>\w])%s\b" % v, later) or not re.search(r"(?<![.>\w])%s\b" % v, S):
                    continue
                S2 = re.sub(r"(?<![.>\w])%s\b" % v, "(%s)" % e if re.search(r"[-+*/%<>&|^?]", e) else e, S)
                if arm == "a":
                    t = ls[:last_idx] + [inner + S2] + ls[mid:end] + [inner + S] + ls[end:end + 1] + ls[end + 2:]
                else:
                    t = ls[:mid] + [inner + S] + ls[mid:last_idx] + [inner + S2] + ls[end:end + 1] + ls[end + 2:]
                yield "sink%s@%d" % (arm, i), t
        # hoist
        if a_last.strip() == b_last.strip() and simple(a_last) and a_last.startswith(inner) and b_last.startswith(inner):
            t = ls[:mid - 1] + ls[mid:end - 1] + ls[end:end + 1] + [ind + a_last.strip()] + ls[end + 1:]
            yield "hoist@%d" % i, t
        cond = re.match(r"^\s*if \((.*)\) \{\s*$", ls[i]).group(1)
        cond_ids = set(re.findall(r"\b[A-Za-z_]\w*\b", cond))
        cond_pure = not re.search(r"\w\s*\(|\+\+|--|[^=!<>]=[^=]", cond)
        # head sink: the simple statement before the if goes to the start of both arms
        if i > 0 and ls[i - 1].startswith(ind) and not ls[i - 1][len(ind):len(ind) + 1].isspace() and simple(ls[i - 1]) and cond_pure:
            P = ls[i - 1].strip()
            lhs = re.match(r"^([^=]+?)\s*[-+*/|&^]?=(?!=)", P)
            writes = set(re.findall(r"\b[A-Za-z_]\w*\b", lhs.group(1))) if lhs else set()
            memw = lhs is not None and not re.match(r"^[A-Za-z_]\w*$", lhs.group(1).strip())
            memr = re.search(r"->|\[|\bD_[0-9A-F]{8}\b|\*", cond)
            if not (writes & cond_ids) and not (memw and memr) and not re.search(r"\w\s*\(", P):
                yield "headsink@%d" % i, ls[:i - 1] + [ls[i], inner + P] + ls[i + 1:mid + 1] + [inner + P] + ls[mid + 1:]
        # head hoist: identical first statements of both arms go before the if
        if ls[i + 1].strip() == ls[mid + 1].strip() and simple(ls[i + 1]) and ls[i + 1].startswith(inner) and cond_pure:
            P = ls[i + 1].strip()
            lhs = re.match(r"^([^=]+?)\s*[-+*/|&^]?=(?!=)", P)
            writes = set(re.findall(r"\b[A-Za-z_]\w*\b", lhs.group(1))) if lhs else set()
            memw = lhs is not None and not re.match(r"^[A-Za-z_]\w*$", lhs.group(1).strip())
            memr = re.search(r"->|\[|\bD_[0-9A-F]{8}\b|\*", cond)
            if not (writes & cond_ids) and not (memw and memr) and not re.search(r"\w\s*\(", P):
                yield "headhoist@%d" % i, ls[:i] + [ind + P, ls[i]] + ls[i + 2:mid + 1] + ls[mid + 2:]
    # if without else: `if (c) { A } S;` -> `if (c) { A S } else { S }`
    for i, x in enumerate(ls):
        m = re.match(r"^(\s*)if \(.*\) \{\s*$", x)
        if not m:
            continue
        ind = m.group(1)
        d, end = 0, None
        for j in range(i, len(ls)):
            d += ls[j].count("{") - ls[j].count("}")
            if d == 0 and j > i:
                end = j
                break
        if end is None or ls[end] != ind + "}" or end + 1 >= len(ls):
            continue
        S = ls[end + 1]
        if not (S.startswith(ind) and not S[len(ind):len(ind) + 1].isspace() and simple(S)) or ends_jump(ls[end - 1]):
            continue
        inner = ind + "    "
        yield "elsesink@%d" % i, ls[:end] + [inner + S.strip(), ind + "} else {", inner + S.strip(), ind + "}"] + ls[end + 2:]


L = open(path, encoding="utf-8").read().split("\n")
best = score(L)
print("base", best, flush=True)
seen = set()
while best > 0:
    cand = None
    for tag, t in variants(L):
        k = "\n".join(t)
        if k in seen:
            continue
        seen.add(k)
        s = score(t)
        if s < best and (cand is None or s < cand[0]):
            cand = (s, tag, t)
    if not cand:
        break
    best, L = cand[0], cand[2]
    open(path, "w", encoding="utf-8", newline="\n").write("\n".join(L))
    print(best, cand[1], flush=True)
try:
    os.remove(os.path.join(ROOT, tmp))
except OSError:
    pass
print("final", best)
