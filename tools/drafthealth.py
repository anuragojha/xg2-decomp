"""drafthealth.py [FILE...]: run every draft sanity checker in one go and print a short report.
Static (fast, no compile): fbcheck (freshblock renames of live vars), deadvar (written never read),
uninitcheck (read before set), narrowcheck (narrow types holding wide values).
Compiled (slower): callcheck (called functions), constcheck (immediates), fieldcheck (field offsets/widths),
framecheck (length / frame). Pass --fast to skip the compiled ones.
None of these prove a draft right or wrong; each hit needs a look (see docs/NOTES.md 12-03 entries).
Run it after any tool sweep: tool rewrites and permuter output can silently change a draft's meaning."""
import os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
args = sys.argv[1:]
fast = "--fast" in args
files = [a for a in args if a != "--fast"]
static = ["fbcheck", "webcheck", "deadvar", "uninitcheck", "narrowcheck", "implicitcheck", "aritycheck"]
compiled = ["callcheck", "constcheck", "fieldcheck", "widthcheck", "framecheck"]
for t in static + ([] if fast else compiled):
    r = subprocess.run([sys.executable, os.path.join("tools", t + ".py")] + files, cwd=ROOT, capture_output=True, text=True)
    lines = [l for l in r.stdout.splitlines() if l.strip()]
    print("== %s: %s" % (t, lines[-1] if lines else "(no output)"))
    for l in lines[:-1][:25]:
        print("   " + l[:160])
    if len(lines) > 26:
        print("   ... %d more" % (len(lines) - 26))
