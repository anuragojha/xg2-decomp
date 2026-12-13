#!/usr/bin/env python3
"""Plain-language status of the permuter rotation (for the user, no Claude needed; queue_status.bat)."""
import glob, os, re, subprocess, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)


def best(d):
    sc = [int(os.path.basename(p).split("-")[1]) for p in glob.glob(os.path.join("perm", d, "output-*"))]
    return min(sc) if sc else None


out = subprocess.run(["powershell", "-NoProfile", "-Command",
                      "Get-CimInstance Win32_Process -Filter \"Name='python.exe'\" | ForEach-Object CommandLine"],
                     capture_output=True, text=True).stdout
running = "perm_rotate.py" in out
print("Permuter:", "RUNNING" if running else "NOT running")

log = open("perm/ROTATE_LOG.txt", errors="ignore").read().splitlines() if os.path.exists("perm/ROTATE_LOG.txt") else []
begins = [i for i, l in enumerate(log) if " begin " in l]
if not begins:
    print("  no run recorded yet")
    raise SystemExit
run = log[begins[-1]:]
print("  this run:", run[0][9:], "- started", run[0][:8])
first_best, now_running, zeros, turns = {}, {}, [], 0
for l in run[1:]:
    m = re.match(r"(\S+) (\w+) (\S+)(?: best=(\S+))?", l)
    if not m:
        continue
    t, what, d, b = m.groups()
    if what == "start":
        turns += 1
        first_best.setdefault(d, b)
        now_running[d] = t
    elif what in ("rotate", "exited", "ZERO"):
        now_running.pop(d, None)
        if what == "ZERO":
            zeros.append(d)
    elif what == "stopped":
        now_running.clear()
print(f"  turns taken: {turns}   jobs tried so far: {len(first_best)}")
if running and now_running:
    print("  working on:", ", ".join(f"{d} (best {best(d)}, since {t})" for d, t in now_running.items()))
better = []
for d, b in first_best.items():
    nb = best(d)
    if nb is not None and (b in (None, "None") or nb < int(b)):
        better.append(f"{d} {b} -> {nb}")
print(f"  MATCHES found (score 0): {len(zeros)}" + (f"  ({', '.join(zeros)})" if zeros else ""))
print(f"  closer than before (lower is better): {len(better)}" + (f"  ({'; '.join(better[:12])})" if better else ""))
print("Claude checks and commits matches next session.")
