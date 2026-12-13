"""sfx_match.py: which PC-version sound effect is each N64 sound effect? (a study; changes nothing in the game)

The N64 game's sound effects are samples in its sound-effect bank (libultra ALBankFile; func_8005C0BC loads it:
bank file at D_8004B660, size D_8004B664, sample file at D_8004B668; a sound's number is its place in the bank's
first instrument). The 1999 PC version has its effects as plain WAV files (WAVS/*.wav in the player's own copy).
This decodes every N64 sample and compares it with every PC file by the sound itself: both are brought to one
rate and the best lined-up likeness of the two waveforms is taken (1.0 = the same recording), at each rate the
N64 sample may be meant to play at.

  py -I tools/sfx_match.py --pc "<PC version folder>" [--rom FILE] [--out DIR]

Writes to DIR (default builds/scratch/sfx, not in git: game data):
  n64/NNN.wav       each N64 sound, decoded (at its nominal rate)
  matches.csv       per N64 sound: its length, the best PC files and how alike they are
  report.txt        the summary
Nothing of either game goes into the repo: only this tool does.
"""
import argparse, csv, os, struct, sys, wave
import numpy as np

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BOOT = 0x8004B400 - 0x1000  # ROM offset = address - BOOT (the boot segment starts at the entry point, 8004B400)
COMMON = 8000               # the rate both are compared at
RATES = (5512, 6000, 8000, 11025, 16000, 22050)


def be(fmt, data, off):
    return struct.unpack_from(">" + fmt, data, off)


def decode_adpcm(raw, order, npred, book):
    """libultra VADPCM: 9-byte frames (scale and predictor, then 16 four-bit samples) -> 16-bit samples"""
    table = np.zeros((npred, 8, order + 8), dtype=np.int64)
    for p in range(npred):
        for j in range(order):
            for k in range(8):
                table[p][k][j] = book[p * order * 8 + j * 8 + k]
        for k in range(1, 8):
            table[p][k][order] = table[p][k - 1][order - 1]
        table[p][0][order] = 2048
        for k in range(1, 8):
            for j in range(k, 8):
                table[p][j][k + order] = table[p][j - k][order]
    out = []
    state = [0] * 16
    tab = table.tolist()
    for f in range(len(raw) // 9):
        frame = raw[f * 9:f * 9 + 9]
        scale, pred = frame[0] >> 4, frame[0] & 15
        if pred >= npred:
            pred = 0
        ix = []
        for b in frame[1:]:
            for nib in (b >> 4, b & 15):
                ix.append((nib - 16 if nib & 8 else nib) << scale)
        vec = [0] * (order + 8)
        for j in range(2):
            for i in range(order):
                vec[i] = state[16 - order + i] if j == 0 else state[8 - order + i]
            for i in range(8):
                vec[order + i] = ix[j * 8 + i]
            rows = tab[pred]
            for i in range(8):
                row = rows[i]
                total = 0
                for k in range(order + 8):
                    total += row[k] * vec[k]
                v = total >> 11  # (floor, as the decoder's own division)
                state[j * 8 + i] = max(-32768, min(32767, v))
        out.extend(state)
    return np.array(out, dtype=np.int16)


def n64_sounds(rom):
    a = be("3I", rom, 0x8004B660 - BOOT)   # bank file, its size, the sample file
    ctl_at, ctl_size, tbl_at = a
    ctl = rom[ctl_at:ctl_at + ctl_size]
    rev, banks = be("hh", ctl, 0)
    if rev != 0x4231:
        sys.exit("no sound bank at %08X (revision %04X): not the expected ROM?" % (ctl_at, rev & 0xFFFF))
    bank = be("I", ctl, 4)[0]
    inst_count, _, _, bank_rate = be("hBBi", ctl, bank)
    inst = be("I", ctl, bank + 12)[0]
    count = be("h", ctl, inst + 14)[0]
    sounds = []
    for i in range(count):
        s = be("I", ctl, inst + 16 + i * 4)[0]
        env, keymap, wt = be("3I", ctl, s)
        key_base, detune = (be("Bb", ctl, keymap + 4) if keymap else (60, 0))
        base, length, kind = be("IiB", ctl, wt)
        raw = rom[tbl_at + base:tbl_at + base + length]
        loop = None
        if kind == 0:
            loop_at, book_at = be("2I", ctl, wt + 12)
            order, npred = be("2i", ctl, book_at)
            book = be("%dh" % (order * npred * 8), ctl, book_at + 8)
            pcm = decode_adpcm(raw, order, npred, book)
        else:
            loop_at = be("I", ctl, wt + 12)[0]
            pcm = np.frombuffer(raw[:len(raw) & ~1], dtype=">i2").astype(np.int16)
        if loop_at:
            loop = be("3I", ctl, loop_at)
        # the sound player's pitch for a sound: its key against middle C, on the bank's rate
        rate = bank_rate * 2.0 ** ((key_base * 100 + detune - 6000) / 1200.0)
        sounds.append({"n": i, "pcm": pcm, "rate": rate, "key": key_base, "detune": detune, "loop": loop,
                       "adpcm": kind == 0})
    return sounds, bank_rate, inst_count


def read_wav(path):
    with open(path, "rb") as f:
        d = f.read()
    at = d.find(b"fmt ")
    tag, ch, rate, _, _, bits = struct.unpack_from("<HHIIHH", d, at + 8)
    at = d.find(b"data")
    size = struct.unpack_from("<I", d, at + 4)[0]
    body = d[at + 8:at + 8 + size]
    if tag != 1 or bits not in (8, 16):
        return None, rate
    if bits == 16:
        x = np.frombuffer(body[:len(body) & ~1], dtype="<i2").astype(np.float32)
    else:
        x = (np.frombuffer(body, dtype=np.uint8).astype(np.float32) - 128.0) * 256.0
    if ch > 1:
        x = x[:len(x) // ch * ch].reshape(-1, ch).mean(axis=1)
    return x, rate


def to_common(x, rate):
    """x at rate -> COMMON Hz (band-limited first when it goes down), without its mean"""
    x = np.asarray(x, dtype=np.float32)
    if len(x) < 8:
        return np.zeros(0, dtype=np.float32)
    n = int(round(len(x) * COMMON / rate))
    if n < 8:
        return np.zeros(0, dtype=np.float32)
    spec = np.fft.rfft(x)
    keep = n // 2 + 1
    if keep < len(spec):
        spec = spec[:keep]
    y = np.fft.irfft(spec, n) * (n / len(x))
    return (y - y.mean()).astype(np.float32)


def likeness(a, b):
    """the best normalised cross-correlation of the shorter over the longer (1.0: the same waveform there), and
    the shift (in COMMON samples) of the shorter inside the longer"""
    if len(a) > len(b):
        a, b = b, a
    if len(a) < 200:
        return 0.0, 0
    size = 1 << int(np.ceil(np.log2(len(a) + len(b))))
    fa = np.fft.rfft(a[::-1], size)
    fb = np.fft.rfft(b, size)
    cc = np.fft.irfft(fa * fb, size)[len(a) - 1:len(b)]            # a wholly inside b
    energy = np.cumsum(np.concatenate(([0.0], b.astype(np.float64) ** 2)))
    win = energy[len(a):] - energy[:-len(a)]
    na = float(np.sqrt((a.astype(np.float64) ** 2).sum()))
    norm = na * np.sqrt(np.maximum(win[:len(cc)], 1e-9))
    floor = na * na * 0.02                                           # (no credit for lining up with near silence)
    score = np.where(norm > floor, cc / np.maximum(norm, 1e-9), 0.0)
    k = int(np.argmax(score))
    return float(score[k]), k


def cut(args):
    """per sound matched as the same recording at the PC file's own rate: the PC file on the N64 sample's
    timeline (so the bank's loop points still fit) and at its level (so the game's mix is unchanged), as
    big-endian 16-bit samples. Where the PC file does not reach, the N64 sample stays."""
    with open(args.rom, "rb") as f:
        sounds, _, _ = n64_sounds(f.read())
    with open(os.path.join(args.out, "matches.csv"), encoding="utf-8") as f:
        rows = list(csv.DictReader(f))
    swap = os.path.join(args.out, "swap")
    os.makedirs(swap, exist_ok=True)
    for old in os.listdir(swap):
        os.remove(os.path.join(swap, old))
    done, log, table = 0, [], []
    for r in rows:
        if float(r["likeness"]) < 0.85:
            continue
        s = sounds[int(r["n64"])]
        pc, rate = read_wav(os.path.join(args.pc, "WAVS", r["best"]))
        if pc is None or abs(rate - int(r["at_rate"])) > 2:
            continue
        a = s["pcm"].astype(np.float64)
        b = pc.astype(np.float64) - pc.mean()
        n = 1 << int(np.ceil(np.log2(len(a) + len(b))))
        cc = np.fft.irfft(np.fft.rfft(b, n) * np.conj(np.fft.rfft(a - a.mean(), n)), n)
        lag = int(np.argmax(cc))                      # b[i + lag] is a[i]
        if lag > n // 2:
            lag -= n
        i0, i1 = max(0, -lag), min(len(a), len(b) - lag)
        if i1 - i0 < 256:
            continue
        aa, bb = a[i0:i1] - a[i0:i1].mean(), b[i0 + lag:i1 + lag]
        gain = float(aa @ bb) / max(float(bb @ bb), 1e-9)   # the PC file's level -> the N64 sample's
        if not 0.05 < gain < 20:
            continue
        out = a.copy()
        out[i0:i1] = bb * gain
        np.clip(np.round(out), -32768, 32767).astype(">i2").tofile(os.path.join(swap, "%03d.raw" % s["n"]))
        done += 1
        table.append('    { %3d, "%s", %6d, %6d, %6d, %4d },' % (
            s["n"], r["best"].lower(), lag, len(pc), len(a), int(round(gain * 1000))))
        log.append("%3d %-14s lag %6d  gain %.3f  covers %5.1f%%%s" % (
            s["n"], r["best"], lag, gain, 100.0 * (i1 - i0) / len(a), "  loop" if s["loop"] else ""))
    with open(os.path.join(args.out, "swap.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(log) + "\n")
    # the list the port's option works from (Options > Audio > Experimental): names and numbers, no sound
    inc = os.path.join(ROOT, "port", "src", "pcsfx_table.inc")
    with open(inc, "w", encoding="ascii", newline="\n") as f:
        f.write("// Written by `tools/sfx_match.py --cut`: do not edit. Which of the PC version's sound files (WAVS/) is the\n"
                "// same recording as which N64 sound effect, found by comparing the waveforms (docs/ROADMAP.md).\n"
                "// { the sound's place in the N64 bank, the PC file, where the N64 sample's first sample lies in the PC\n"
                "//   file (samples; under 0: the N64 sample starts earlier), the PC file's length, the N64 sample's length,\n"
                "//   the PC file's level against the N64 sample's (thousandths) }\n")
        f.write("\n".join(table) + "\n")
    print("%d sounds written to %s; the list to %s" % (done, swap, inc))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pc", required=True, help="the PC version's folder (holds WAVS)")
    ap.add_argument("--rom", default=os.path.join(ROOT, "port", "build64", "Release", "rom", "xg2.z64"))
    ap.add_argument("--out", default=os.path.join(ROOT, "builds", "scratch", "sfx"))
    ap.add_argument("--cut", action="store_true",
                    help="no matching: from the matches.csv already in --out, write swap/NNN.raw for the port's "
                         "test switch XG2_SFX_TEST (each PC file cut to its N64 sample's start, length and level)")
    args = ap.parse_args()
    if args.cut:
        return cut(args)
    with open(args.rom, "rb") as f:
        rom = f.read()
    sounds, bank_rate, insts = n64_sounds(rom)
    os.makedirs(os.path.join(args.out, "n64"), exist_ok=True)
    for s in sounds:
        with wave.open(os.path.join(args.out, "n64", "%03d.wav" % s["n"]), "wb") as w:
            w.setnchannels(1)
            w.setsampwidth(2)
            w.setframerate(int(round(s["rate"])))
            w.writeframes(s["pcm"].astype("<i2").tobytes())
    wavs = os.path.join(args.pc, "WAVS")
    pcs = []
    for name in sorted(os.listdir(wavs)):
        if not name.lower().endswith(".wav"):
            continue
        x, rate = read_wav(os.path.join(wavs, name))
        if x is None or len(x) < 16:
            continue
        pcs.append({"name": name, "rate": rate, "secs": len(x) / rate, "c": to_common(x, rate)})
    rows = []
    for s in sounds:
        n = len(s["pcm"])
        # the rates this sample may be meant for: its nominal one, the usual ones, and per PC file the one at
        # which the two are the same length
        cache = {}
        def at(rate):
            key = int(round(rate))
            if key not in cache:
                cache[key] = to_common(s["pcm"], key)
            return cache[key]
        best = []
        for p in pcs:
            rates = {int(round(s["rate"]))} | set(RATES)
            implied = n / p["secs"]
            if 3000 <= implied <= 48000:
                rates.add(int(round(implied)))
            top = (0.0, 0, 0)
            for r in rates:
                if not 3000 <= r <= 48000:
                    continue
                sc, shift = likeness(at(r), p["c"])
                if sc > top[0]:
                    top = (sc, r, shift)
            best.append((top[0], p["name"], top[1], p["secs"], top[2]))
        best.sort(reverse=True)
        rows.append((s, best[:3]))
        print("%3d  %.2f  %s" % (s["n"], best[0][0], best[0][1]), flush=True)
    with open(os.path.join(args.out, "matches.csv"), "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["n64", "samples", "nominal_rate", "key", "detune", "loop", "adpcm", "best", "likeness", "at_rate",
                    "pc_secs", "margin", "second", "likeness2", "third", "likeness3"])
        for s, b in rows:
            w.writerow([s["n"], len(s["pcm"]), int(round(s["rate"])), s["key"], s["detune"],
                        "%d-%d x%d" % s["loop"] if s["loop"] else "", int(s["adpcm"]), b[0][1], "%.3f" % b[0][0],
                        b[0][2], "%.2f" % b[0][3], "%.3f" % (b[0][0] - b[1][0]), b[1][1], "%.3f" % b[1][0], b[2][1],
                        "%.3f" % b[2][0]])
    scores = [b[0][0] for _, b in rows]
    used = {}
    for s, b in rows:
        if b[0][0] >= 0.6:
            used.setdefault(b[0][1], []).append(s["n"])
    with open(os.path.join(args.out, "report.txt"), "w", encoding="utf-8") as f:
        f.write("N64 sound effects: %d (bank rate %d Hz, %d instrument(s)); PC files: %d\n" %
                (len(sounds), bank_rate, insts, len(pcs)))
        for lo, hi, what in ((0.85, 9, "the same recording (0.85 and up)"), (0.6, 0.85, "very likely (0.60-0.85)"),
                             (0.4, 0.6, "to listen to (0.40-0.60)"), (-1, 0.4, "no match found (under 0.40)")):
            f.write("  %-36s %d\n" % (what, sum(1 for x in scores if lo <= x < hi)))
        f.write("PC files matched by an N64 sound (0.60 and up): %d of %d\n" % (len(used), len(pcs)))
        f.write("PC files matched by more than one N64 sound: %d\n" % sum(1 for v in used.values() if len(v) > 1))
        f.write("N64 sounds with a loop: %d\n" % sum(1 for s in sounds if s["loop"]))
        rates = {}
        for s, b in rows:
            if b[0][0] >= 0.6:
                rates[b[0][2]] = rates.get(b[0][2], 0) + 1
        f.write("rates the matched N64 samples line up at: %s\n" % sorted(rates.items(), key=lambda kv: -kv[1])[:10])
    print(open(os.path.join(args.out, "report.txt"), encoding="utf-8").read())


if __name__ == "__main__":
    main()
