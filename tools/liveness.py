"""liveness.py: shared, conservative textual liveness for the rewrite tools.

dead_after_line(L, e, v): True when the value v holds after line e (0-based index into the file's lines) is
never read. Rewrites that rename or drop a store (freshblock, blocklocal, inplace, loopren, webren) must only
fire when this holds. History: freshblock's old rule ("the first later mention is a plain assignment") turned
live stores into dead ones whenever that first mention sat in a sibling else / later case, or after a goto
(800CD200 ann/rew, 801415E0 surface type, 800716E4 done, 800B0B6C i0/i1, 8014B768 w/r; see docs/NOTES.md).

Rules (textual, brace/indent based; anything unclear counts as a read):
- any later read reached before a dominating kill -> live (also reads in sibling branches / later cases)
- a kill dominates when it is at our nesting level and we have not crossed into a sibling else / case, or
  when it opens the rest of a nested block (cover), or when every branch of a complete if/else chain kills
- 'return' on our path -> dead; 'goto L' on our path -> continue at label L (backward goto -> live)
- leaving an enclosing loop body -> the value flows to the next iteration: the first mention of v from the
  loop header down to line e must be a kill (else live)
"""
import re


def _ind(line):
    return len(re.match(r"^(\s*)", line).group(1))


def _pat(v):
    return re.compile(r"(?<![.>\w])%s\b" % re.escape(v))


def kill_stmt(line, v):
    """the first statement on the line that mentions v is a plain 'v = expr;' not reading v
    (also inside a one-line block: '{ V3 *q = &o->vel; v = q->x * 2; }')."""
    p = _pat(v)
    for st in re.split(r"[;{}]", line):
        if p.search(st):
            m = re.match(r"^\s*%s\s*=(?!=)(.*)$" % re.escape(v), st)
            return bool(m) and not p.search(m.group(1))
    return False


def chain_kills(L, k, v):
    """L[k] opens 'if (...) {'. If the if / else if / else chain is complete (ends in a plain else) and in every
    branch the first top-level mention of v is a plain kill, return the chain's last line index, else None."""
    p = _pat(v)
    if not re.match(r"^\s*if\s*\(.*\{\s*$", L[k]) or p.search(L[k]):
        return None
    ind = _ind(L[k])
    j, complete = k, False
    while True:
        killed, d = False, 0
        for j2 in range(j + 1, len(L)):
            line = L[j2]
            if d == 0 and re.match(r"^\s*\}", line) and _ind(line) == ind:
                break
            if not killed and p.search(line):
                if d != 0 or not kill_stmt(line, v):
                    return None
                killed = True
            d += line.count("{") - line.count("}")
        else:
            return None
        if not killed:
            return None
        j = j2
        m = re.match(r"^\s*\}\s*else\s*(if\s*\((.*)\))?\s*\{\s*$", L[j])
        if not m:
            return j if complete else None
        if m.group(1) and p.search(m.group(1)):
            return None
        complete = not m.group(1)


def dead_after(L, mentions, s, e, v):
    """v's value at the end of line e (a block's closing line, or any statement line) is never read
    (forward scan only; see dead_after_line for the loop back-edge check)."""
    p = _pat(v)
    crossed = bool(re.match(r"^\s*\}\s*else\b", L[e]))
    depth = 0
    after = set(k for k in mentions if k >= e)
    if e in after and re.match(r"^\s*\}", L[e]) and p.search(L[e].split("}", 1)[-1]):
        return False  # '} while (v ...)' etc. reads it
    stack = []
    cover = None  # depth of a later kill whose block we are still inside: reads there see that kill, not us
    k = e
    while k + 1 < len(L):
        k += 1
        line = L[k]
        if depth == 0 and not crossed and cover is None and k not in after:
            if re.match(r"^\s*return\b", line):
                return True
            g = re.match(r"^\s*goto\s+(\w+)\s*;", line)
            if g:
                lab = [j for j in range(k + 1, len(L)) if re.match(r"^\s*%s\s*:" % re.escape(g.group(1)), L[j])]
                if not lab:
                    return False  # backward goto: give up (conservative)
                k = lab[0] - 1
                depth, stack, cover = 0, [], None
                continue
        if cover is None and chain_kills(L, k, v) is not None:
            if depth == 0 and not crossed:
                return True
            cover = depth
        if depth == 0 and re.match(r"^\s*(\}\s*else\b|case\b|default\s*:)", line):
            crossed = True
            if cover == 0:
                cover = None
        if k in after and cover is None:
            if not kill_stmt(line, v):
                return False
            if not crossed and depth == 0:
                return True
            cover = depth
        lo = depth
        for ch in line:
            if ch == "{":
                bare = line.strip() == "{"  # a bare '{' line is a plain scope that always runs
                stack.append(bare)
                depth += 0 if bare else 1
            elif ch == "}":
                bare = stack.pop() if stack else False
                depth -= 0 if bare else 1
                lo = min(lo, depth)
        if cover is not None and lo < cover:
            cover = None
        if depth < 0:
            depth, crossed, cover = 0, False, None  # branches join here
    return True


def enclosing_loops(L, e):
    """header line indexes of the for/while/do loops whose body contains line e."""
    out, bal = [], 0
    for k in range(e - 1, -1, -1):
        line = L[k]
        bal += line.count("}") - line.count("{")
        if bal < 0:  # this line opened a block that is still open at e
            if re.match(r"^[A-Za-z_].*\)\s*\{\s*$", line):  # function header
                break
            if re.search(r"^\s*(\}\s*)?(for|while|do)\b", line):
                out.append(k)
            bal = 0
    return out


def dead_after_line(L, e, v):
    p = _pat(v)
    mentions = [k for k in range(len(L)) if p.search(L[k])]
    if not dead_after(L, mentions, None, e, v):
        return False
    for h in enclosing_loops(L, e):
        first = [k for k in mentions if h <= k <= e]
        if first and not (first[0] > h and kill_stmt(L[first[0]], v)):
            return False
    return True
