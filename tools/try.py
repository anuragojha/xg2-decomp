#!/usr/bin/env python3
"""One matching attempt, compact output.
usage: try.py FILE.c [-s OLD NEW]... [-n LINES] [--log NOTE] [--no-commit]
  -s OLD NEW   literal text substitution applied to FILE first (repeatable; no regex)
  -n LINES     how many differing lines to show (default 8)
  --log NOTE   on no match, append "ADDR FILE  # NOTE" to docs/skip_pending.txt
On MATCH the file is copied to src/<block>/ADDR.c and committed.
FILE's base name must start with the function address (e.g. build/m2/800CA29C.c)."""
import os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GIT = r"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\TeamFoundation\Team Explorer\Git\cmd\git.exe"


def block_of(addr):
    for b in ("funcs", "overlay_0", "overlay_1", "overlay_2"):
        if os.path.exists(os.path.join(ROOT, "asm", b, f"func_{addr}.s")):
            return b


def main():
    a = sys.argv[1:]
    path, subs, n, log, commit, auto = a[0], [], 8, None, True, False
    i = 1
    while i < len(a):
        if a[i] == "-s":
            subs.append((a[i + 1], a[i + 2])); i += 3
        elif a[i] == "-n":
            n = int(a[i + 1]); i += 2
        elif a[i] == "--log":
            log = a[i + 1]; i += 2
        elif a[i] == "--no-commit":
            commit = False; i += 1
        elif a[i] == "--auto":
            auto = True; i += 1
        else:
            sys.exit(f"unknown arg {a[i]}")
    if subs:
        s = open(path).read()
        for old, new in subs:
            if old not in s:
                sys.exit(f"substitution not found: {old[:60]}")
            s = s.replace(old, new)
        open(path, "w").write(s)
    os.chdir(ROOT)
    r = subprocess.run([sys.executable, "tools/cc.py", path, "--diff"], capture_output=True, text=True)
    out = r.stdout.splitlines()
    head = out[0] if out else r.stderr.strip()[:300]
    addr = os.path.basename(path)[:8].upper()
    if auto and "insn differ" in head:
        # let the idiom tester try the known tweaks before reporting back
        ir = subprocess.run([sys.executable, "tools/idiom.py", path, "-r", "3"], capture_output=True, text=True)
        print("idiom: " + " | ".join(l for l in ir.stdout.splitlines() if l.startswith(("start", "round"))))
        if os.path.exists(path + ".orig"):
            # statement swaps may change semantics: only keep idiom edits that reach a full match
            chk = subprocess.run([sys.executable, "tools/cc.py", path], capture_output=True, text=True).stdout
            if "MATCH" not in chk:
                shutil.copyfile(path + ".orig", path)
            os.remove(path + ".orig")
        r = subprocess.run([sys.executable, "tools/cc.py", path, "--diff"], capture_output=True, text=True)
        out = r.stdout.splitlines()
        head = out[0] if out else r.stderr.strip()[:300]
    if "MATCH" in head:
        blk = block_of(addr)
        dst = f"src/{blk}/{addr}.c"
        shutil.copyfile(path, dst)
        msg = f"MATCH -> {dst}"
        if commit:
            subprocess.run([GIT, "add", dst, "docs"], capture_output=True)
            subprocess.run([GIT, "commit", "-qm", f"{blk}: match {addr}"], capture_output=True)
            msg += " (committed)"
        print(msg)
        return
    print(head)
    if "ERROR" in head:
        print("\n".join(out[1:4]))
    else:
        print("\n".join([l for l in out[1:] if "|" in l][:n]))
    if log:
        with open("docs/skip_pending.txt", "a") as f:
            f.write(f"{addr} {path.replace(os.sep, '/')}  # {log}\n")
        print("logged to skip_pending.txt")


if __name__ == "__main__":
    main()
