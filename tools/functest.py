"""functest.py ADDRS [FRAMES]: build the functional ROM with only the given drafts (comma list, "" = none,
"all" = every linkable draft) and boot it; prints how many reference screenshots it reached and whether the
last one matches the original ROM's. Reference shots are cached in build/bisect/ref."""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import emushots  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, "build", "bisect")


def main():
    addrs = sys.argv[1]
    frames = sys.argv[2] if len(sys.argv) > 2 else "1200,1800,2400,3000"
    os.makedirs(WORK, exist_ok=True)
    ref, _ = emushots.run(os.path.join(ROOT, "baserom.us.z64"), os.path.join(WORK, "ref"), frames)
    rom = os.path.join(WORK, "one.z64")
    if os.path.exists(rom):
        os.remove(rom)
    env = dict(os.environ)
    if addrs != "all":
        env["FUNCTIONAL_ONLY"] = addrs
    r = subprocess.run([sys.executable, "tools/build.py", "--functional", "--out", rom], cwd=ROOT,
                       capture_output=True, text=True, env=env)
    if r.returncode or not os.path.exists(rom):
        sys.exit("build failed:\n" + (r.stdout + r.stderr)[-1500:])
    print("\n".join(l for l in r.stdout.splitlines() if l.startswith(("functional", "ROM"))))
    files, log = emushots.run(rom, os.path.join(WORK, "one"), frames, timeout=240)
    same = len(files) == len(ref) and open(files[-1], "rb").read() == open(ref[-1], "rb").read()
    print("%s: %d/%d shots, last %s" % (addrs or "(none)", len(files), len(ref), "MATCHES" if same else "differs"))


if __name__ == "__main__":
    main()
