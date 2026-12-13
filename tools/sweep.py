#!/usr/bin/env python3
"""Re-run the idiom tester (try.py --auto) on every logged near miss.
usage: sweep.py [ONLY]   ONLY restricts idiom edits by description prefix (e.g. "param copy").
Prints one line per function; matches are committed by try.py."""
import glob, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
sys.path.insert(0, os.path.join(ROOT, "tools"))
import clean  # noqa: E402
clean.clean()
env = dict(os.environ)
if len(sys.argv) > 1:
    env["IDIOM_ONLY"] = sys.argv[1]
todo, seen = [], set()
for p in ("docs/skip.txt", "docs/skip_pending.txt"):
    with open(p) as fh:
        lines = fh.readlines()
    for line in lines:
        m = re.match(r"([0-9A-F]{8}) (build/\S+\.c)", line)
        if m and m.group(1) not in seen and os.path.exists(m.group(2)) and not glob.glob(f"src/*/{m.group(1)}.c"):
            seen.add(m.group(1))
            todo.append(m.groups())
for addr, path in todo:
    r = subprocess.run([sys.executable, "tools/try.py", path, "--auto", "-n", "0"], capture_output=True, text=True, env=env)
    out = [l for l in r.stdout.splitlines() if l.strip()]
    print(addr, "|", " / ".join(out[-2:]), flush=True)
