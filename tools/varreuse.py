"""varreuse.py FILE [-j N] [--write]: store a local's whole live range in another local that is dead there.
80132C60 and 8010E9EC matched this way: the original reused an existing variable (`cs`, `k`, `f`) for a
value the draft kept in its own variable, so GCC numbered the pseudos (and so picked the registers)
differently. For every pair (d, v) of plain scalar locals of the same declared type, d is renamed to v
when that keeps the meaning:
  - d's mentions (outside its declaration) span lines a..b and v is not mentioned in a..b,
  - after b, v is either never mentioned or first mentioned by a plain `v = ...;` that doesn't read v,
  - in every loop around a..b, any mention of v in the loop body outside a..b means v's first mention in
    the body must be such a plain write, and d's first mention (line a) must be a plain write of d
    (nothing carried round the back edge),
  - neither is address-taken (&d, &v) nor used in a #define, and v's declaration precedes a and is not
    in a block that closes before b.
Singles are scored, then pairs where the second rename only becomes legal after the first (80132C60
needed f -> k before s -> f), plus pairs of the best singles. Metric: tools/adiff.py.
Line-based and conservative: review the winning diff before keeping it.
--split instead tries `d = A; d = f(d);` -> `v = A; d = f(v);` for a dead local v (80134C30).
--fresh instead moves each later live range of a local to a new variable of its own."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = sys.argv[1:]
f = args[0]
jobs = int(args[args.index("-j") + 1]) if "-j" in args else 8
write = "--write" in args
path = f if os.path.isabs(f) else os.path.join(ROOT, f)
TYPES = r"(?:unsigned\s+|signed\s+)?(?:f32|f64|s32|u32|s16|u16|s8|u8|int|float|short|char|long)"
DECL = re.compile(r"^(\s+)(%s)\s+([^=;(]*);\s*$" % TYPES)


def mentions(line, v):
    return re.search(r"(?<![\w.>])%s\b" % re.escape(v), line) is not None


def plain_write(line, v):
    m = re.match(r"^\s*%s = (.+);\s*$" % re.escape(v), line)
    return m is not None and not mentions(m.group(1), v)


def func_start(ls):
    return next((k for k, x in enumerate(ls) if re.match(r"^\S.*\)\s*\{\s*$", x)
                 and not x.startswith(("typedef", "struct"))), None)


def block_end(ls, k):
    """line index where the block containing line k closes (by brace depth)."""
    d = 0
    for j in range(k, len(ls)):
        d += ls[j].count("{") - ls[j].count("}")
        if d < 0:
            return j
    return len(ls) - 1


def loops_around(ls, a, b, start):
    out = []
    for h in range(start + 1, a + 1):
        if re.match(r"^\s*(for|while|do)\b", ls[h]) and ls[h].rstrip().endswith("{"):
            d = 0
            for j in range(h, len(ls)):
                d += ls[j].count("{") - ls[j].count("}")
                if d <= 0 and j > h:
                    break
            if h <= a and b <= j:
                out.append((h, j))
    return out


def locals_of(ls, start):
    out = {}
    # scalar parameters can hold a later value once their own is dead (decl line = the function line)
    sig = re.search(r"\((.*)\)\s*\{\s*$", ls[start])
    if sig:
        for part in sig.group(1).split(","):
            pm = re.match(r"^\s*(%s)\s+([A-Za-z_]\w*)\s*$" % TYPES, part)
            if pm:
                out[pm.group(2)] = (re.sub(r"\s+", " ", pm.group(1)), start)
    for k in range(start + 1, len(ls)):
        m = DECL.match(ls[k])
        if not m:
            continue
        for part in m.group(3).split(","):
            n = part.strip()
            if re.fullmatch(r"[A-Za-z_]\w*", n):
                out[n] = (re.sub(r"\s+", " ", m.group(2)), k)
    return out


def webs(ls, md, d, start):
    """split d's mention lines into live ranges at unconditional plain writes."""
    out = []
    for k in md:
        if out and plain_write(ls[k], d):
            prev = [x for w in out for x in w]
            if not any(h < k < e and any(h < p < e for p in prev) for h, e in loops_around(ls, k, k, start)):
                out.append([k])
                continue
        if out:
            out[-1].append(k)
        else:
            out.append([k])
    # a web must stay inside the block of its first write, else the write may be conditional
    merged = [out[0]]
    for w in out[1:]:
        if cond_block_end(ls, w[0]) >= w[-1]:
            merged.append(w)
        else:
            merged[-1] += w
    return merged


def opener(ls, k):
    """line index of the `{` that opens the block containing line k."""
    d = 0
    for j in range(k - 1, -1, -1):
        d += ls[j].count("}") - ls[j].count("{")
        if d < 0:
            return j
    return 0


def cond_block_end(ls, k):
    """end of the innermost enclosing block that is not a bare `{ ... }` (bare blocks run unconditionally)."""
    o = opener(ls, k)
    while ls[o].strip() == "{" and o > 0:
        o = opener(ls, o)
    return block_end(ls, o + 1)


def candidates(ls):
    start = func_start(ls)
    if start is None:
        return []
    macros = " ".join(x for x in ls if x.startswith("#define"))
    loc = locals_of(ls, start)
    body = range(start + 1, len(ls))
    ment = {n: [k for k in body if mentions(ls[k], n) and k != loc[n][1]] for n in loc}
    out = []
    for d, (td, dk) in loc.items():
        if dk == start:
            continue                    # parameters are only targets, never renamed away
        if not ment[d] or re.search(r"\b%s\b" % d, macros) or any("&" + d in ls[k].replace(" ", "") for k in ment[d]):
            continue
        for md in webs(ls, ment[d], d, start):
            out += cands_web(ls, start, loc, ment, macros, d, td, md)
    return out


def cands_web(ls, start, loc, ment, macros, d, td, md):
    out = []
    if True:
        a, b = md[0], md[-1]
        for v, (tv, vk) in loc.items():
            if v == d or tv != td or vk > a or block_end(ls, vk) < b:
                continue
            if re.search(r"\b%s\b" % v, macros):
                continue
            mv = ment[v]
            if any("&" + v in ls[k].replace(" ", "") for k in mv):
                continue
            # v may still be read on line a itself when that line is `d = expr(v);`: its value dies
            # there (8009C424: `v = row[x] + pt->h - d;` became `d = row[x] + pt->h - d;`)
            if any(a < k <= b for k in mv) or (a in mv and not plain_write(ls[a], d)):
                continue
            after = [k for k in mv if k > b]
            if after and not plain_write(ls[after[0]], v):
                continue
            ok = True
            for h, e in loops_around(ls, a, b, start):
                inloop = [k for k in mv if h < k < e]
                if not inloop:
                    continue
                if not plain_write(ls[inloop[0]], v) or not plain_write(ls[a], d):
                    ok = False
                    break
            if ok:
                out.append((d, v, tuple(md)))
    return out


def apply(ls, d, v, md):
    t = list(ls)
    for k in md:
        t[k] = re.sub(r"(?<![\w.>])%s\b" % re.escape(d), v, t[k])
    start = func_start(t)
    loc = locals_of(t, start)
    dk = loc[d][1]
    if not any(mentions(x, d) for i, x in enumerate(t) if i > start and i != dk):
        m = DECL.match(t[dk])
        names = [q.strip() for q in m.group(3).split(",") if q.strip() != d]
        t[dk] = "%s%s %s;" % (m.group(1), m.group(2), ", ".join(names)) if names else ""
    return t


def score(ls, tag):
    tmp = os.path.join(os.path.dirname(path), "%s_vr%s.c" % (os.path.basename(path)[:8], tag))
    open(tmp, "w", encoding="utf-8", newline="\n").write("\n".join(ls))
    env = dict(os.environ, CC_TAG="_vr%s" % tag)
    r = subprocess.run([sys.executable, "tools/adiff.py", tmp], cwd=ROOT, capture_output=True, text=True, env=env)
    os.remove(tmp)
    m = re.search(r"aligned diff count: (\d+)", r.stdout)
    return int(m.group(1)) if m else 10**9


def splits(ls):
    """--split: `d = A; ... d = f(d);` where the original kept A in another (dead) local v and wrote
    `d = f(v)` (80134C30: k = FMIN(..); k_161 = k * (..)).  The part of d's web before such a
    read-modify-write line r (plus the reads of d on r's right-hand side) moves to a fresh local
    SPLITV, and only renames of SPLITV that remove it completely are kept."""
    start = func_start(ls)
    if start is None:
        return []
    macros = " ".join(x for x in ls if x.startswith("#define"))
    loc = locals_of(ls, start)
    out = []
    for d, (td, dk) in loc.items():
        if dk == start or re.search(r"\b%s\b" % d, macros):
            continue
        md = [k for k in range(start + 1, len(ls)) if mentions(ls[k], d) and k != dk]
        if not md or any("&" + d in ls[k].replace(" ", "") for k in md):
            continue
        for w in webs(ls, md, d, start):
            for r in w[1:]:
                m = re.match(r"^(\s*)%s = (.+);\s*$" % re.escape(d), ls[r])
                if not m or not mentions(m.group(2), d):
                    continue
                seg = [k for k in w if k < r]
                # the split part must not be carried round a loop that r is not in
                if loops_around(ls, seg[0], r, start) != loops_around(ls, r, r, start):
                    continue
                t = list(ls)
                for k in seg:
                    t[k] = re.sub(r"(?<![\w.>])%s\b" % re.escape(d), "SPLITV", t[k])
                t[r] = "%s%s = %s;" % (m.group(1), d, re.sub(r"(?<![\w.>])%s\b" % re.escape(d), "SPLITV", m.group(2)))
                # declare SPLITV on the function's first local line (locals_of reads one decl per line,
                # so it goes on its own line: join it to the function header line's next line)
                first = min(k for n, (tt, k) in loc.items() if k != start)
                t[first] = "%s%s SPLITV;\n%s" % (DECL.match(ls[first]).group(1), td, ls[first])
                t = "\n".join(t).split("\n")
                for c in candidates(t):
                    if c[0] == "SPLITV":
                        u = apply(t, *c)
                        if not any("SPLITV" in x for x in u):
                            out.append(("%s@%d->%s" % (d, r + 1, c[1]), u))
    return out


def freshes(ls):
    """--fresh: GCC 2.8 gives a variable one pseudo however many unrelated values it holds, so a
    draft that reuses d for two values where the original had two variables allocates differently.
    Each later web of d (and each split as in --split) moves to a new local of d's type."""
    start = func_start(ls)
    if start is None:
        return []
    macros = " ".join(x for x in ls if x.startswith("#define"))
    loc = locals_of(ls, start)
    first = min((k for n, (tt, k) in loc.items() if k != start), default=None)
    if first is None:
        return []
    out = []
    for d, (td, dk) in loc.items():
        if dk == start or re.search(r"\b%s\b" % d, macros):
            continue
        md = [k for k in range(start + 1, len(ls)) if mentions(ls[k], d) and k != dk]
        if not md or any("&" + d in ls[k].replace(" ", "") for k in md):
            continue
        ws = webs(ls, md, d, start)
        for w in ws[1:]:
            if loops_around(ls, w[0], w[-1], start) and not plain_write(ls[w[0]], d):
                continue
            t = list(ls)
            for k in w:
                t[k] = re.sub(r"(?<![\w.>])%s\b" % re.escape(d), d + "_nw", t[k])
            t[first] = "%s%s %s_nw;\n%s" % (DECL.match(ls[first]).group(1), td, d, ls[first])
            out.append(("%s@%d->new" % (d, w[0] + 1), "\n".join(t).split("\n")))
    return out


def split_inits(ls):
    """`TYPE d = expr;` -> `TYPE d;` + `d = expr;` (same code in GCC 2.8), so initialised and block-scope
    locals take part too (8009C424: the heat value reused the block-local `s32 d = pt->x - x;`)."""
    start = func_start(ls)
    if start is None:
        return ls
    # C89: the assignments wait until the block's run of declarations ends
    anydecl = re.compile(r"^\s+(?!return\b|goto\b|else\b|case\b)(?:unsigned |signed |struct )?[A-Za-z_]\w*[\s*]+"
                         r"[A-Za-z_]\w*\s*(\[[^\]]*\])?\s*(=[^;]*)?;\s*$")
    body = ls[start + 1:]
    out, pend = ls[:start + 1], []
    for i, x in enumerate(body):
        if pend and not anydecl.match(x):
            out += pend
            pend = []
        m = re.match(r"^(\s+)(%s)\s+([A-Za-z_]\w*) = ([^{};]+);\s*$" % TYPES, x)
        if m:
            run = []
            for y in body[i + 1:]:
                if not anydecl.match(y):
                    break
                run.append(y)
            if not any(mentions(y.split("=", 1)[1], m.group(3)) for y in run if "=" in y):
                out.append("%s%s %s;" % (m.group(1), m.group(2), m.group(3)))
                pend.append("%s%s = %s;" % (m.group(1), m.group(3), m.group(4)))
                continue
        out.append(x)
    out += pend
    # locals are keyed by name: a block-local that reuses a name (two `s32 v;` in different blocks)
    # is renamed over its own block to v_b2, v_b3, ...
    seen, cnt = set(), {}
    sig = re.search(r"\((.*)\)\s*\{\s*$", out[start])
    if sig:
        for part in sig.group(1).split(","):
            pm = re.match(r"^.*?([A-Za-z_]\w*)\s*$", part)
            if pm:
                seen.add(pm.group(1))
    for k in range(start + 1, len(out)):
        m = DECL.match(out[k])
        if not m:
            continue
        for part in m.group(3).split(","):
            n = part.strip()
            if not re.fullmatch(r"[A-Za-z_]\w*", n):
                continue
            if n in seen:
                cnt[n] = cnt.get(n, 1) + 1
                nn = "%s_b%d" % (n, cnt[n])
                for j in range(k, block_end(out, k) + 1):
                    out[j] = re.sub(r"(?<![\w.>])%s\b" % re.escape(n), nn, out[j])
            seen.add(n)
    return out


L = split_inits(open(path, encoding="utf-8").read().split("\n"))
base = score(L, "base")
print("base", base, flush=True)
if "--split" in args or "--fresh" in args:
    sp = splits(L) if "--split" in args else freshes(L)
    print("splits", len(sp), flush=True)
    with ThreadPoolExecutor(jobs) as ex:
        ss = list(ex.map(lambda iu: score(iu[1][1], "x%d" % iu[0]), enumerate(sp)))
    rk = sorted(zip(ss, range(len(sp))))
    for s_, i_ in rk[:5]:
        print("  %d %s" % (s_, sp[i_][0]))
    if rk and rk[0][0] < base:
        print("best %d: split %s" % (rk[0][0], sp[rk[0][1]][0]))
        if write:
            open(path + ".vr_orig", "w", encoding="utf-8", newline="\n").write("\n".join(L))
            open(path, "w", encoding="utf-8", newline="\n").write("\n".join(sp[rk[0][1]][1]))
            print("written (original in %s.vr_orig)" % os.path.basename(path))
    else:
        print("no improvement (best %d)" % base)
    sys.exit(0)
c1 = candidates(L)
print("singles", len(c1), flush=True)
with ThreadPoolExecutor(jobs) as ex:
    s1 = list(ex.map(lambda ic: score(apply(L, *ic[1]), "s%d" % ic[0]), enumerate(c1)))
ranked = sorted(zip(s1, c1))
for s, c in ranked[:5]:
    print("  %d %s->%s @%d" % (s, c[0], c[1], c[2][0] + 1))
pairs = []
top = [c for s, c in ranked[:8]]
for c in c1:
    L1 = apply(L, *c)
    for c2 in candidates(L1):
        if c2[:2] == c[:2] or c2[0] == c[1]:
            continue
        # newly legal only because c freed c[0] (80132C60: f -> k, then s -> f), or two of the best singles
        if (c2 not in c1 and c2[1] == c[0]) or (c in top and c2 in top and c1.index(c2) > c1.index(c)):
            pairs.append((c, c2))
print("pairs", len(pairs), flush=True)
with ThreadPoolExecutor(jobs) as ex:
    s2 = list(ex.map(lambda ip: score(apply(apply(L, *ip[1][0]), *ip[1][1]), "p%d" % ip[0]), enumerate(pairs)))
best = min([(base, None)] + [(s, (c,)) for s, c in ranked] + [(s, p) for s, p in zip(s2, pairs)], key=lambda x: x[0])
if best[1] is None:
    print("no improvement (best %d)" % base)
else:
    print("best %d: %s" % (best[0], " then ".join("%s->%s @%d" % (c[0], c[1], c[2][0] + 1) for c in best[1])))
    if write:
        t = L
        for c in best[1]:
            t = apply(t, *c)
        open(path + ".vr_orig", "w", encoding="utf-8", newline="\n").write("\n".join(L))
        open(path, "w", encoding="utf-8", newline="\n").write("\n".join(t))
        print("written (original in %s.vr_orig)" % os.path.basename(path))
