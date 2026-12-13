"""emushots.py ROM OUTDIR [frames]: boot ROM in mupen64plus (path in MUPEN64PLUS_DIR, default the bundle in
Downloads), screenshot at the given frames (default "120,300,600,900,1200,1800,2400,3000"), then quit.
Used for docs/PLAN.md Phase 2: run the original and the functional ROM with the same frames and compare.
Uses its own config dir under OUTDIR so the user's emulator settings are untouched. No input is sent, so
this covers boot, logos and whatever the game shows on its own (attract/demo)."""
import glob
import os
import shutil
import subprocess
import sys

MDIR = os.environ.get("MUPEN64PLUS_DIR",
                      os.path.expanduser(r"~\Downloads\mupen64plus-bundle-win64-2.6.0\Release"))


def run(rom, out, frames="120,300,600,900,1200,1800,2400,3000", timeout=600):
    rom = os.path.abspath(rom)
    out = os.path.abspath(out)
    shots = os.path.join(out, "shots")
    cfg = os.path.join(out, "cfg")
    for d in (shots, cfg):
        shutil.rmtree(d, ignore_errors=True)
        os.makedirs(d)
    args = [os.path.join(MDIR, "mupen64plus-ui-console.exe"), "--corelib", os.path.join(MDIR, "mupen64plus.dll"),
            "--plugindir", MDIR, "--datadir", MDIR, "--configdir", cfg, "--sshotdir", shots,
            "--gfx", "mupen64plus-video-glide64mk2", "--audio", "dummy", "--nospeedlimit", "--noosd", "--windowed",
            "--resolution", "640x480", "--testshots", frames]
    # EMU_NOPAK=1: no Controller Pak in controller 1 (the game then shows its "no Controller Pak" warning,
    # as the PC port does until it emulates a Pak)
    if os.environ.get("EMU_NOPAK"):
        args += ["--set", "Input-SDL-Control1[plugin]=1"]
    args.append(rom)
    try:
        r = subprocess.run(args, cwd=MDIR, capture_output=True, text=True, timeout=timeout)
        log = r.stdout + r.stderr
    except subprocess.TimeoutExpired as e:
        log = "TIMEOUT\n" + (e.stdout or b"").decode(errors="replace") if isinstance(e.stdout, bytes) else "TIMEOUT"
    open(os.path.join(out, "log.txt"), "w", encoding="utf-8").write(log)
    files = sorted(glob.glob(os.path.join(shots, "*.png")), key=os.path.getmtime)
    return files, log


if __name__ == "__main__":
    files, log = run(sys.argv[1], sys.argv[2], *(sys.argv[3:4]))
    print("%d screenshots" % len(files))
    for f in files:
        print(f)
    print("\n".join(l for l in log.splitlines() if "rror" in l or "TIMEOUT" in l)[:2000])
