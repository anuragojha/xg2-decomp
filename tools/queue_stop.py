#!/usr/bin/env python3
"""Stop the permuter (for the user, no Claude needed; queue_stop.bat): ask tools/perm_rotate.py to stop
(perm/ROTATE_STOP: it ends its jobs within ~15 s), then end anything left (permuter workers, compilers)."""
import os, subprocess, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
os.makedirs(os.path.join(ROOT, "perm"), exist_ok=True)
open(os.path.join(ROOT, "perm", "ROTATE_STOP"), "w").close()
print("Asked the rotation to stop; waiting 20 s for it to end its jobs...")
time.sleep(20)
ps = ("Get-CimInstance Win32_Process | Where-Object { $_.ProcessId -ne $PID -and $_.CommandLine -match "
      "'perm_rotate|perm_queue|permuter|compile\\.sh|cc1n64|asn64|_convert_' } | "
      "ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue; $_.ProcessId }")
left = subprocess.run(["powershell", "-NoProfile", "-Command", ps], capture_output=True, text=True).stdout.split()
print("Stopped." + (f" (ended {len(left)} leftover processes)" if left else ""))
