"""emu_ram.py ROM OUTDIR FRAMES [--poke ADDR=NEW:EXPECT ...]: boot ROM in mupen64plus (as tools/emushots.py: the
bundle in Downloads or MUPEN64PLUS_DIR, its own config dir under OUTDIR, no input) and save the console's RAM at the
given frames (comma-separated retraces) as OUTDIR/ram_FRAME.bin: 8 MB, the N64's bytes in the N64's order.
--poke 800E4414=060606:XXXXXX writes bytes NEW at ADDR on every frame while the bytes there are EXPECT or NEW (a
value in an overlay that is not loaded yet is left alone): the attract demo's track table, to run the demo on any
track as XG2_DEMO_TRACK does in the port.
For comparing the port's memory with the console's (docs/PLAN.md, 2026-12-10: the AI's reads past the node table)."""
import ctypes, os, shutil, sys

MDIR = os.environ.get("MUPEN64PLUS_DIR",
                      os.path.expanduser(r"~\Downloads\mupen64plus-bundle-win64-2.6.0\Release"))
RAM = 8 << 20


def main():
    rom, out = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
    frames = sorted(int(x) for x in sys.argv[3].split(","))
    pokes = []
    args = sys.argv[4:]
    while args:
        assert args.pop(0) == "--poke"
        a, v = args.pop(0).split("=")
        new, exp = v.split(":")
        pokes.append((int(a, 16) & 0x7FFFFF, bytes.fromhex(new), bytes.fromhex(exp)))
    cfg = os.path.join(out, "cfg")
    shutil.rmtree(cfg, ignore_errors=True)
    os.makedirs(cfg)
    os.add_dll_directory(MDIR)
    os.chdir(MDIR)
    core = ctypes.CDLL(os.path.join(MDIR, "mupen64plus.dll"))
    log = open(os.path.join(out, "emu_log.txt"), "w", encoding="utf-8")
    DEBUG = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_int, ctypes.c_char_p)
    STATE = ctypes.CFUNCTYPE(None, ctypes.c_void_p, ctypes.c_int, ctypes.c_int)
    FRAME = ctypes.CFUNCTYPE(None, ctypes.c_uint)

    def on_debug(ctx, level, msg):
        if level <= 3:
            log.write("%d %s\n" % (level, (msg or b"").decode(errors="replace")))
    dbg = DEBUG(on_debug)
    st = STATE(lambda ctx, p, v: None)
    core.CoreStartup.argtypes = [ctypes.c_int, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_void_p, DEBUG,
                                 ctypes.c_void_p, STATE]
    core.CoreDoCommand.argtypes = [ctypes.c_int, ctypes.c_int, ctypes.c_void_p]
    core.CoreAttachPlugin.argtypes = [ctypes.c_int, ctypes.c_void_p]
    core.DebugMemGetPointer.restype = ctypes.c_void_p
    core.DebugMemGetPointer.argtypes = [ctypes.c_int]

    def check(what, r):
        if r:
            raise SystemExit("emu_ram: %s failed (%d)" % (what, r))
    check("CoreStartup", core.CoreStartup(0x020001, cfg.encode(), MDIR.encode(), None, dbg, None, st))
    data = open(rom, "rb").read()
    buf = ctypes.create_string_buffer(data, len(data))
    check("ROM_OPEN", core.CoreDoCommand(1, len(data), buf))
    libs = []
    for kind, name in ((2, "mupen64plus-video-glide64mk2"), (3, None), (4, "mupen64plus-input-sdl"),
                       (1, "mupen64plus-rsp-hle")):
        if not name:
            continue  # audio: the core's dummy
        lib = ctypes.CDLL(os.path.join(MDIR, name + ".dll"))
        lib.PluginStartup.argtypes = [ctypes.c_void_p, ctypes.c_void_p, DEBUG]
        check(name + " startup", lib.PluginStartup(core._handle, None, dbg))
        check(name + " attach", core.CoreAttachPlugin(kind, lib._handle))
        libs.append(lib)
    done = []

    def on_frame(n):
        try:
            p = core.DebugMemGetPointer(1)  # M64P_DBG_PTR_RDRAM: the RAM as 32-bit words in this computer's order
            if not p:
                log.write("no RDRAM pointer\n")
                core.CoreDoCommand(6, 0, None)
                return
            if n == 1:
                zero = ctypes.c_int(0)
                core.CoreDoCommand(17, 5, ctypes.byref(zero))  # CORE_STATE_SET, SPEED_LIMITER off
            for addr, new, exp in pokes:
                for i in range(len(new)):
                    cur = ctypes.c_ubyte.from_address(p + ((addr + i) ^ 3))
                    if all(ctypes.c_ubyte.from_address(p + ((addr + k) ^ 3)).value in (exp[k], new[k])
                           for k in range(len(new))):
                        cur.value = new[i]
            if n in frames and n not in done:
                done.append(n)
                words = ctypes.string_at(p, RAM)
                import array
                a = array.array("I", words)
                a.byteswap()
                open(os.path.join(out, "ram_%d.bin" % n), "wb").write(a.tobytes())
                log.write("saved frame %d\n" % n)
            if n >= frames[-1]:
                core.CoreDoCommand(6, 0, None)  # STOP
        except Exception as e:  # (an exception must not leave the callback)
            log.write("callback: %r\n" % (e,))
            core.CoreDoCommand(6, 0, None)
    cb = FRAME(on_frame)
    check("SET_FRAME_CALLBACK", core.CoreDoCommand(15, 0, ctypes.cast(cb, ctypes.c_void_p)))
    r = core.CoreDoCommand(5, 0, None)  # EXECUTE: returns when stopped
    log.write("execute returned %d\n" % r)
    core.CoreDoCommand(2, 0, None)
    core.CoreShutdown()
    log.close()
    print("emu_ram: saved", ", ".join(str(n) for n in done) or "nothing", "(log: %s)" % os.path.join(out, "emu_log.txt"))


if __name__ == "__main__":
    main()
