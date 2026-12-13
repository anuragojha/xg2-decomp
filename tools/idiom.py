#!/usr/bin/env python3
"""Idiom tester: greedy search over known matching idioms for a near-miss C file.
usage: idiom.py FILE.c [-r ROUNDS] [-j JOBS] [--write]
Each round tries every single-edit variant (see EDITS below) of the current best,
keeps the one with the fewest differing instructions, and repeats.  The file's base
name must start with the function address.  With --write (default when it improves)
the best version is written back; the original is kept as FILE.c.orig.
Prints one line per round plus the applied edits, so a whole search costs one call."""
import os, re, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PY = sys.executable

OPERAND = r"[A-Za-z_][\w]*(?:(?:->|\.)\w+|\[[^\[\]]{1,20}\])*"


def variants(src, addr=""):
    """Yield (description, new_source) single edits."""
    sig = max(src.rfind(f"func_{addr}("), 0)   # the function's own definition (last occurrence)
    body_start = src.find("{", sig)
    def subs(pattern, repl, label, flags=0):
        for m in re.finditer(pattern, src, flags):
            if m.start() < (sig if "decl" in label else body_start):
                continue
            new = src[:m.start()] + m.expand(repl) + src[m.end():]
            if new != src:
                yield f"{label} @{m.start()}: {m.group(0)[:40]!r}", new

    # compare operand swaps
    yield from subs(rf"({OPERAND}) (==|!=) ({OPERAND})", r"\3 \2 \1", "swap ==")
    flip = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
    for m in re.finditer(rf"({OPERAND}) (<=|>=|<|>) ({OPERAND})", src):
        if m.start() < body_start:
            continue
        new = src[:m.start()] + f"{m.group(3)} {flip[m.group(2)]} {m.group(1)}" + src[m.end():]
        yield f"flip cmp @{m.start()}: {m.group(0)[:40]!r}", new
    # commutative operand swaps
    yield from subs(rf"({OPERAND}) ([+*]) ({OPERAND})(?=[;) ,])", r"\3 \2 \1", "swap +*")
    # 2.0f * x -> x + x
    yield from subs(rf"2\.0f \* ({OPERAND})", r"(\1 + \1)", "2x->x+x")
    yield from subs(rf"\(({OPERAND}) \+ \1\)", r"2.0f * \1", "x+x->2x")
    # integer local/param type changes (declarations)
    for a, b in (("s16", "s32"), ("s32", "s16"), ("u16", "s32"), ("s32", "u32"), ("u32", "s32"),
                 ("u8", "s32"), ("s32", "u8"), ("u16", "u32")):
        yield from subs(rf"\b{a} (?=\w+[;,=)])", f"{b} ", f"decl {a}->{b}")
    # index form <-> pointer deref for simple a[0]
    yield from subs(rf"\*\(({OPERAND}) \+ ({OPERAND})\)", r"\1[\2]", "deref->index")
    # &a[i] <-> (a + i)
    yield from subs(rf"&({OPERAND})\[({OPERAND})\]", r"(\1 + \2)", "&a[i]->a+i")
    yield from subs(rf"\(({OPERAND}) \+ ({OPERAND})\)(?=->)", r"(&\1[\2])", "a+i->&a[i]")
    # if (x != 0) <-> if (x)
    yield from subs(rf"\(({OPERAND}) != 0\)", r"(\1)", "drop !=0")
    # copy a parameter into a local (shifts register-allocation priority)
    m = re.search(r"func_%s\(([^)]*)\)\s*\{" % addr, src[sig:])
    if m and m.group(1).strip() not in ("", "void"):
        for p in m.group(1).split(","):
            pm = re.match(r"\s*(.*?[\s*])(\w+)\s*$", p)
            if not pm or "..." in p:
                continue
            typ, name = pm.group(1).strip(), pm.group(2)
            hdr = m.group(0)
            newhdr = re.sub(r"\b%s\b(?=\s*[,)])" % name, name + "_", hdr, count=1)
            newhdr = newhdr + "\n    %s %s = %s_;" % (typ, name, name)
            yield f"param copy {name}", src[:sig + m.start()] + newhdr + src[sig + m.end():]
    # move a simple statement one position earlier (swap adjacent statements)
    stmts = [m for m in re.finditer(r"(?<=[;{}] )[^;{}]{3,120};", src) if m.start() > body_start]
    for a, b in zip(stmts, stmts[1:]):
        if src[a.end():b.start()].strip() == "" and not re.match(r"\s*(if|for|while|return|switch|case|break|else)\b", a.group(0)) \
                and not re.match(r"\s*(if|for|while|return|switch|case|break|else)\b", b.group(0)):
            new = src[:a.start()] + b.group(0) + src[a.end():b.start()] + a.group(0) + src[b.end():]
            yield f"swap stmts @{a.start()}: {a.group(0)[:30]!r}", new


def score(path, text, addr, idx):
    d = tempfile.mkdtemp(prefix=f"idiom{idx}_", dir=os.path.join(ROOT, "build"))
    p = os.path.join(d, f"{addr}.c")
    open(p, "w").write(text)
    try:
        env = dict(os.environ, CC_TAG=f"_i{idx}")
        if "--adiff" in sys.argv:
            # the aligned metric the other tools use (the positional one below overweights shifts)
            r = subprocess.run([PY, os.path.join(ROOT, "tools", "adiff.py"), p], capture_output=True, text=True,
                               timeout=120, env=env, cwd=ROOT)
            m = re.search(r"aligned diff count: (\d+)", r.stdout)
            shutil.rmtree(d, ignore_errors=True)
            for ext in (".i", ".s", ".obj", ".o"):
                try:
                    os.remove(os.path.join(ROOT, "build", "cc", f"{addr}_i{idx}{ext}"))
                except OSError:
                    pass
            return int(m.group(1)) if m else None
        r = subprocess.run([PY, os.path.join(ROOT, "tools", "cc.py"), p], capture_output=True, text=True, timeout=120, env=env)
        out = r.stdout
    except subprocess.TimeoutExpired:
        out = ""
    shutil.rmtree(d, ignore_errors=True)
    for ext in (".i", ".s", ".obj", ".o"):  # tagged intermediates are unique per variant: remove them
        try:
            os.remove(os.path.join(ROOT, "build", "cc", f"{addr}_i{idx}{ext}"))
        except OSError:
            pass
    if "MATCH" in out:
        return 0
    m = re.search(r"(\d+) insn differ \(mine (\d+)B, target (\d+)B\)", out)
    if not m:
        return None
    n, mine, tgt = int(m.group(1)), int(m.group(2)), int(m.group(3))
    return n + abs(mine - tgt)  # size mismatch is worse than it looks


def main():
    a = sys.argv[1:]
    path = a[0]
    rounds = int(a[a.index("-r") + 1]) if "-r" in a else 3
    jobs = int(a[a.index("-j") + 1]) if "-j" in a else 8
    addr = os.path.basename(path)[:8].upper()
    best = open(path).read()
    best_score = score(path, best, addr, "base")
    print(f"start: {best_score}")
    applied = []
    for rnd in range(rounds):
        cands = list(variants(best, addr))
        only = os.environ.get("IDIOM_ONLY")
        if only:
            cands = [c for c in cands if c[0].startswith(only)]
        if not cands:
            break
        with ThreadPoolExecutor(jobs) as ex:
            scores = list(ex.map(lambda iv: score(path, iv[1][1], addr, f"{rnd}_{iv[0]}"), enumerate(cands)))
        ranked = sorted((s, i) for i, s in enumerate(scores) if s is not None)
        if "-v" in a:
            print(f"  compiled {len(ranked)}/{len(cands)}; top: " +
                  ", ".join(f"{s}:{cands[i][0][:30]}" for s, i in ranked[:5]))
        if not ranked or ranked[0][0] >= best_score:
            print(f"round {rnd + 1}: {len(cands)} variants, no improvement (best {ranked[0][0] if ranked else '-'})")
            break
        s, i = ranked[0]
        best, best_score = cands[i][1], s
        applied.append(cands[i][0])
        print(f"round {rnd + 1}: {len(cands)} variants -> {s}  [{cands[i][0]}]")
        if s == 0:
            break
    if applied:
        # always refresh: a stale .orig from an old run would be "restored" over newer work by try.py
        shutil.copyfile(path, path + ".orig")
        open(path, "w").write(best)
        print(("MATCH" if best_score == 0 else f"best {best_score}") + f" written to {path}")
    else:
        print("no change")


if __name__ == "__main__":
    main()
