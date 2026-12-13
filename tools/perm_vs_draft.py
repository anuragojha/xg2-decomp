#!/usr/bin/env python3
"""Compare every permuter job's best output with the draft it came from, by aligned diff (tools/adiff.py).

usage: perm_vs_draft.py [--adopt] [JOB...]

The permuter's own score is not comparable with adiff, and its outputs are only harvested at score 0, so a
much closer near miss can sit in perm/JOB/output-*/ unnoticed (12-08: 80127918 325 -> 154, 80072AD4 led to a
match). For each job (all jobs if none given; matched functions skipped) this prints
    JOB  perm=<adiff of best output>  draft=<adiff of draft>  [BETTER]
using the output with the lowest permuter score. Outputs are preprocessed, so the common.h declarations at
the top are stripped and the CC_FLAGS of the job are put back; the result is written to
build/pcand/JOB/d/ADDR.c.

--adopt replaces the draft (build/m2/ADDR.c, or wherever the draft lives) when BETTER; the old draft is kept
as ADDR_prev.c. READ perm/JOB/output-*/diff.txt FIRST: the permuter can change behaviour (wrap a statement in
`if (x) {} else {...}`, move a `return` across a `case` label, cast a float constant to an integer). cc.py does
not check jump tables, so a moved case label can even score 0. Such outputs are hints about the structure the
compiler wants (e.g. 80072AD4: a duplicated block instead of a fallthrough), not drafts.
"""
import glob, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import cc  # noqa: E402


def adiff(path, ctx=None):
    a = [sys.executable, "tools/adiff.py", path] + (["--ctx", ctx] if ctx else [])
    out = subprocess.run(a, cwd=ROOT, capture_output=True, text=True).stdout
    m = re.findall(r"aligned diff count: (\d+)", out)
    return int(m[-1]) if m else 999999


def chunks(text):
    out, cur, depth = [], [], 0
    for ch in text:
        cur.append(ch)
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        elif ch == ";" and depth == 0:
            out.append("".join(cur))
            cur = []
    return out, "".join(cur)


def name_of(c):
    c2 = re.sub(r"\{.*\}", "{}", c, flags=re.S)
    m = re.search(r"(\w+)\s*\(", c2) if "typedef" not in c2 else None
    if m and not re.search(r"\(\s*\*\s*\w+\s*\)", c2):
        return m.group(1)
    ids = re.findall(r"[A-Za-z_]\w*", c2.split("[")[0])
    return ids[-1] if ids else None


RISKY = re.compile(r"\b(case|return|goto|default)\b|^\W\s*\w+:\s*$|\b(if|while|for)\s*\(|\belse\b"
                   r"|\b(char|short|s8|u8|s16|u16|long)\b\s+new_var|\((unsigned )?(char|short|long|long long|s8|u8|s16|u16)\)")


def risky_edits(diff_path):
    """Added lines in the permuter's diff that can change behaviour: control flow, or a narrower/odd type
    for a temp (12-08: 801029D4 stored a u32 through an `unsigned char new_var`)."""
    if not os.path.exists(diff_path):
        return []
    out = []
    for l in open(diff_path):
        if l.startswith("+") and not l.startswith("+++") and RISKY.search(l[1:]):
            out.append(l[1:].strip())
    return out


def matched():
    have = set()
    for f in glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True):
        m = re.match(r"(8[0-9A-F]{7})", os.path.basename(f))
        if m:
            have.add(m.group(1))
    return have


def draft_for(addr):
    p = os.path.join(ROOT, "build", "m2", addr + ".c")
    if os.path.exists(p):
        return p
    hits = [h for h in glob.glob(os.path.join(ROOT, "build", "**", addr + ".c"), recursive=True)
            if os.sep + "pcand" + os.sep not in h]
    return hits[0] if hits else None


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    adopt = "--adopt" in sys.argv
    common = set()
    pc, _ = chunks(cc.preprocess(open(os.path.join(ROOT, "include", "common.h")).read() + "\n"))
    for c in pc:
        n = name_of(c)
        if n:
            common.add(n)
    have = matched()
    jobs = args or sorted(d for d in os.listdir(os.path.join(ROOT, "perm")) if re.match(r"8[0-9A-F]{7}", d))
    for job in jobs:
        addr = job[:8]
        if addr in have:
            continue
        jd = os.path.join(ROOT, "perm", job)
        outs = []
        for o in glob.glob(os.path.join(jd, "output-*")):
            m = re.match(r"output-(\d+)-", os.path.basename(o))
            if m and os.path.exists(os.path.join(o, "source.c")):
                outs.append((int(m.group(1)), o))
        if not outs:
            continue
        outs.sort()
        best = outs[0][1]
        sc, tail = chunks(open(os.path.join(best, "source.c")).read())
        keep = []
        for c in sc:
            if not keep and name_of(c) in common and "func_" + addr not in c:
                continue
            keep.append(c)
        flags = ""
        cs = os.path.join(jd, "compile.sh")
        if os.path.exists(cs):
            m = re.search(r"CC_EXTRA_FLAGS'\] = '([^']*)'", open(cs).read())
            if m:
                flags = "/* CC_FLAGS: %s */\n" % m.group(1)
        outd = os.path.join(ROOT, "build", "pcand", job, "d")
        os.makedirs(outd, exist_ok=True)
        cand = os.path.join(outd, addr + ".c")
        open(cand, "w").write(flags + "/* from permuter job %s, %s */\n" % (job, os.path.basename(best))
                              + "".join(keep) + tail + "\n")
        d = draft_for(addr)
        pa, da = adiff(cand), (adiff(d) if d else 999999)
        better = pa < da
        risky = risky_edits(os.path.join(best, "diff.txt"))
        print("%-12s perm=%-6d draft=%-6d %s %s%s" % (job, pa, da, "BETTER" if better else "      ",
                                                      os.path.relpath(best, ROOT),
                                                      "  RISKY: " + " | ".join(risky[:3]) if risky else ""),
              flush=True)
        if adopt and better and d and risky:
            print("    not adopted (risky edits; check diff.txt and adopt by hand)")
        elif adopt and better and d:
            shutil.copy(d, d[:-2] + "_prev.c")
            shutil.copy(cand, d)
            print("    adopted into", os.path.relpath(d, ROOT))


if __name__ == "__main__":
    main()
