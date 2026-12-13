"""port_smoke.py [SECONDS] [--hidden]: run the built PC port unattended and fail on a crash.

With no input the game plays its intro, whose scenes load and draw real tracks, so this catches crashes in
track loading and rendering (both 12-07 crashes happened there, before any input). Run it after every port
build and before handing a build over or promoting a draft (tools/port_pin.py). Exit code 0 = passed.
A passed run also merges this PC's shader cache into the shipped shader list (tools/shader_list.py).
Refuses to run while xg2.exe is already running (the build and the log would be shared).
It runs in a folder of its own (port/build64/smoke, made afresh each time) with the default settings and only the
ROM set, as a new player starts: not with the settings of whoever last played this build (found 12-11: the
nightly's smoke test had run with the PC music and the experimental PC sound effects on).
Audio: the run sets the N64 music and the N64 sound effects explicitly (gXg2.Music 0, gXg2.PcSfx 0), clears every
XG2_ developer variable from its environment (a leftover XG2_PCSFX or XG2_FORCE_WEAPON in the terminal would change
the run), and turns on XG2_AUDIO_STATS. It fails unless the game's audio ran: its sound tasks were processed, voices
started, and the mixed output was not silent. This checks the game's own output, so it works without a sound
device.
--hidden: the game's window opens on a desktop of its own that is never shown (tools/replay_test.py,
hidden_desktop), so it neither appears nor takes the keyboard from whoever is at the PC. The game runs, draws and
plays its sound as usual (the sound is still heard)."""
import json, os, re, shutil, subprocess, sys, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REL = os.path.join(ROOT, "port", "build64", "Release")
EXE = os.path.join(REL, "xg2.exe")
SMOKE = os.path.join(ROOT, "port", "build64", "smoke")
LOG = os.path.join(SMOKE, "logs", "xg2.log")
# the first intro track loads after ~60 s; the attract-mode end credits run from ~230 s to ~345 s (a crash there
# on 12-07: byte-swapped format strings), so the default covers them
HIDDEN = "--hidden" in sys.argv[1:]
_args = [x for x in sys.argv[1:] if x != "--hidden"]
secs = int(_args[0]) if _args else 420


class HiddenProcess:
    """the game started on the hidden desktop (subprocess.Popen can't name a desktop): poll, kill, wait"""

    def __init__(self, exe, cwd, env):
        import ctypes
        from ctypes import wintypes as W
        sys.path.insert(0, os.path.join(ROOT, "tools"))
        import replay_test
        replay_test.DESKTOP = "xg2-replay-tests"
        self.k32 = k32 = ctypes.WinDLL("kernel32", use_last_error=True)

        class SI(ctypes.Structure):
            _fields_ = [("cb", W.DWORD), ("lpReserved", W.LPWSTR), ("lpDesktop", W.LPWSTR), ("lpTitle", W.LPWSTR),
                        ("dwX", W.DWORD), ("dwY", W.DWORD), ("dwXSize", W.DWORD), ("dwYSize", W.DWORD),
                        ("dwXCountChars", W.DWORD), ("dwYCountChars", W.DWORD), ("dwFillAttribute", W.DWORD),
                        ("dwFlags", W.DWORD), ("wShowWindow", W.WORD), ("cbReserved2", W.WORD),
                        ("lpReserved2", ctypes.c_void_p), ("hStdInput", W.HANDLE), ("hStdOutput", W.HANDLE),
                        ("hStdError", W.HANDLE)]

        class PI(ctypes.Structure):
            _fields_ = [("hProcess", W.HANDLE), ("hThread", W.HANDLE), ("dwProcessId", W.DWORD), ("dwThreadId", W.DWORD)]

        si = SI()
        si.cb = ctypes.sizeof(SI)
        si.lpDesktop = replay_test.hidden_desktop()
        block = ctypes.create_unicode_buffer(
            "".join("%s=%s\0" % kv for kv in sorted(env.items(), key=lambda kv: kv[0].upper())) + "\0")
        pi = PI()
        k32.CreateProcessW.argtypes = [W.LPCWSTR, W.LPWSTR, ctypes.c_void_p, ctypes.c_void_p, W.BOOL, W.DWORD,
                                       ctypes.c_void_p, W.LPCWSTR, ctypes.c_void_p, ctypes.c_void_p]
        cmdline = ctypes.create_unicode_buffer(subprocess.list2cmdline([exe]))
        if not k32.CreateProcessW(exe, cmdline, None, None, False, 0x400,  # CREATE_UNICODE_ENVIRONMENT
                                  ctypes.cast(block, ctypes.c_void_p), cwd, ctypes.byref(si), ctypes.byref(pi)):
            raise OSError(ctypes.get_last_error(), "CreateProcessW")
        k32.CloseHandle(pi.hThread)
        k32.WaitForSingleObject.argtypes = [W.HANDLE, W.DWORD]
        k32.TerminateProcess.argtypes = [W.HANDLE, W.UINT]
        self.h = pi.hProcess

    def poll(self):
        return None if self.k32.WaitForSingleObject(self.h, 0) != 0 else 0

    def kill(self):
        self.k32.TerminateProcess(self.h, 9)

    def wait(self):
        self.k32.WaitForSingleObject(self.h, 10000)

if b"xg2.exe" in subprocess.run(["tasklist", "/FI", "IMAGENAME eq xg2.exe"], capture_output=True).stdout:
    sys.exit("port_smoke: xg2.exe is already running; close it first")
rom = None
cfg = os.path.join(REL, "xg2.cfg.json")
if os.path.exists(cfg):
    rom = json.load(open(cfg, encoding="utf-8")).get("Game", {}).get("ROM")
    if rom and not os.path.isabs(rom):
        rom = os.path.join(REL, rom)
if not rom or not os.path.exists(rom):
    sys.exit("port_smoke: no ROM: start port/build64/Release/xg2.exe once and choose it")
shutil.rmtree(SMOKE, ignore_errors=True)
os.makedirs(SMOKE)
json.dump({"CVars": {"gXg2": {"Music": 0, "PcSfx": 0}}, "Game": {"ROM": rom}},
          open(os.path.join(SMOKE, "xg2.cfg.json"), "w", encoding="utf-8"), indent=4)
# the game keeps its shader cache in cache/ (beside the settings before 12-12)
REL_CACHE = [c for c in (os.path.join(REL, "cache", "shader_cache.bin"), os.path.join(REL, "shader_cache.bin"))
             if os.path.exists(c)]
if REL_CACHE:  # (the shaders compiled so far: as before, the run need not compile them again)
    os.makedirs(os.path.join(SMOKE, "cache"), exist_ok=True)
    shutil.copy2(REL_CACHE[0], os.path.join(SMOKE, "cache", "shader_cache.bin"))
env = {k: v for k, v in os.environ.items() if not k.upper().startswith("XG2_")}
env["XG2_AUDIO_STATS"] = "1"
p = HiddenProcess(EXE, SMOKE, env) if HIDDEN else subprocess.Popen([EXE], cwd=SMOKE, env=env)
t0 = time.time()
while time.time() - t0 < secs and p.poll() is None:
    time.sleep(1)
alive = p.poll() is None
if alive:
    p.kill()
    p.wait()
log = open(LOG, encoding="utf-8", errors="replace").read() if os.path.exists(LOG) else ""
crash = "CRASH" in log
tracks = log.count("track blocks")
# N64 audio: the stats lines every 300 sound tasks and every 300 output buffers (port/src/audio_rsp.c, main.cpp)
tasks = [int(m.group(1)) for m in re.finditer(r"\[xg2\] audio tasks \d+: .*voice starts (\d+)", log)]
outs = [(int(m.group(1)), int(m.group(2))) for m in re.finditer(r"\[xg2\] audio: \d+ buffers, (\d+) bytes, peak (\d+)", log)]
voices = max(tasks) if tasks else 0
peak = max((pk for _, pk in outs), default=0)
audio_ok = len(tasks) > 0 and voices > 0 and len(outs) > 0 and peak > 0
print("port_smoke: %s after %ds, %d track loads%s" % ("ran" if alive else "EXITED", int(time.time() - t0), tracks,
                                                      ", CRASH" if crash else ""))
print("port_smoke: N64 audio %s: %d task reports, %d voice starts, %d output reports, peak level %d"
      % ("ran" if audio_ok else "DID NOT RUN", len(tasks), voices, len(outs), peak))
if crash:
    i = log.index("CRASH")
    print(log[max(0, log.rfind("\n", 0, i - 200)):i + 1500])
if crash or not alive or tracks == 0 or not audio_ok:
    print("port_smoke: FAILED")
    sys.exit(1)
print("port_smoke: passed")
# keep the shipped shader list complete: every shader this PC has compiled (this run, earlier runs and play) goes
# into port/assets/xg2_shaders.txt, which players' first start prepares ahead (port/src/shaderprep.cpp); a shader
# missing from it costs players a one-time hitch in play. Only after a passed run.
for cache in REL_CACHE + [os.path.join(SMOKE, "cache", "shader_cache.bin")]:
    if os.path.exists(cache):
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "shader_list.py"), cache], cwd=ROOT)
