"""stray_check.py: does the port read memory "as what it is not" the way the N64 does?

The N64 game's AI reads past its tables (func_800F8088 takes "no next node" for a node; docs/PLAN.md, 2026-12-10),
and what it finds there steers the computer's bikes. The port gives those reads the N64's bytes
(port/src/assets.cpp, xg2_stray_view) and, with XG2_STRAY_LOG=file, logs each one: the address and the bytes it
made. This compares them with a real console's memory: an emulator's RAM at the same address (tools/emu_ram.py).

  py -I tools/stray_check.py --tracks [N ...]
      for each race track (all 12 by default): the attract demo on that track in the emulator (three snapshots)
      and in the port (replay demo_N), then the comparison. Needs baserom.us.z64, the PC build, and the
      mupen64plus bundle (see tools/emu_ram.py); an emulator window opens for each track. Works in
      builds/scratch/emu/ (snapshots are game data: never committed). About 30 s a track.
  py -I tools/stray_check.py LOG RAM [RAM ...]
      one log against one run's snapshots. With more than one (the same run at other frames) a read is right if
      it matches any of them: what is there can change during a race.

Lists what differs; exit code 1 if anything does. A difference means the port types that memory wrongly: see
xg2_heap_kind (the track loader names what is not 32-bit words)."""
import os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EMU = os.path.join(ROOT, "builds", "scratch", "emu")
FRAMES = (2500, 3500, 4500)
DEMO_TABLE = "800E4414"   # the attract demo's tracks {0, 3, 11}, in the title overlay
TRACK_FIELD = 0x182EA8 + 0x16DC  # the track being raced (D_80182EA8.f16DC), to check the poke took


def check(log, ram_paths, out):
    rams = [open(p, "rb").read() for p in ram_paths]
    kinds = {0: "node", 1: "table entry"}
    total = good = 0
    bad = []
    for line in open(log):
        f = line.split()
        if not f:
            continue
        if f[0] == "table":
            out.append("node table %08X, %d nodes" % (int(f[1], 16), int(f[2]) // 56))
        if f[0] != "stray":
            continue
        what, addr, made = int(f[1]), int(f[2], 16), bytes.fromhex(f[3])
        total += 1
        if not addr:
            bad.append((what, addr, made, None, "outside the game's RAM"))
            continue
        o = addr - 0x80000000
        there = [r[o:o + len(made)] for r in rams]
        if made in there:
            good += 1
        else:
            bad.append((what, addr, made, there[0], ""))
    out.append("%d reads of memory as what it is not; %d as the emulator has them, %d not" % (total, good, len(bad)))
    for what, addr, made, there, note in bad[:40]:
        out.append("  %s at %08X %s" % (kinds[what], addr, note))
        if there is not None:
            for i in range(0, len(made), 4):
                if made[i:i + 4] != there[i:i + 4]:
                    out.append("    +%02X  port %s  emulator %s" % (i, made[i:i + 4].hex(), there[i:i + 4].hex()))
    return len(bad)


def tracks(which):
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import replay_test as rt
    report = open(os.path.join(EMU, "stray_tracks.txt"), "w")
    wrong = 0

    def say(s):
        report.write(s + "\n")
        report.flush()
        print(s, flush=True)
    for t in which:
        d = os.path.join(EMU, "t%d" % t)
        os.makedirs(d, exist_ok=True)
        subprocess.run([sys.executable, "-I", os.path.join(ROOT, "tools", "emu_ram.py"),
                        os.path.join(ROOT, "baserom.us.z64"), d, ",".join(str(f) for f in FRAMES),
                        "--poke", "%s=%s:00030b" % (DEMO_TABLE, "%02x" % t * 3)], capture_output=True, text=True)
        rams = [os.path.join(d, "ram_%d.bin" % f) for f in FRAMES]
        say("=== track %d" % t)
        if not all(os.path.exists(r) for r in rams):
            say("  no emulator snapshots (see %s)" % os.path.join(d, "emu_log.txt"))
            wrong += 1
            continue
        on = int.from_bytes(open(rams[1], "rb").read()[TRACK_FIELD:TRACK_FIELD + 4], "big")
        if on != t:
            say("  the emulator raced track %d: the demo's track table was not replaced" % on)
            wrong += 1
            continue
        log = os.path.join(EMU, "port_stray_demo_%d.txt" % t)
        if os.path.exists(log):
            os.remove(log)
        name = "demo_%d" % t
        spec = rt.replays([name])[0][1]
        status = rt.run_game(dict(rt.env_for(spec), XG2_STRAY_LOG=log), os.path.join(rt.OUT, name + ".stray.fp"),
                             rt.pak_for(name))[0]
        if status != "ok" or not os.path.exists(log):
            say("  the port's run: %s" % status)
            wrong += 1
            continue
        out = []
        wrong += check(log, rams, out)
        for line in out:
            say(line)
    say("stray_check: %s" % ("all as the emulator has them" if not wrong else "%d wrong" % wrong))
    return 1 if wrong else 0


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    if sys.argv[1] == "--tracks":
        os.makedirs(EMU, exist_ok=True)
        return tracks([int(x) for x in sys.argv[2:]] or list(range(12)))
    out = []
    bad = check(sys.argv[1], sys.argv[2:], out)
    print("\n".join(out))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
