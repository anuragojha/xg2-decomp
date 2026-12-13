"""perf_replay.py NAME RATE [user] [prof] [K=V ...]: replay a recording in real time with smooth pacing at RATE, then report
drawn frames per second and frame times from frame_log.txt (tests/replays/out/run).
user: the player's own picture settings (window, resolution, anti-aliasing, aspect) instead of the tests' 320x240.
prof: XG2_PROFILE=1, then the top functions of the slowest 15 s, split into recording passes and drawn frames."""
import bisect, collections, json, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import replay_test as rt

name, rate = sys.argv[1], sys.argv[2]
flags = [a for a in sys.argv[3:] if "=" not in a]
extra = dict(a.split("=", 1) for a in sys.argv[3:] if "=" in a)
tag = "%s_%s%s" % (name, rate, "_user" if "user" in flags else "")
os.makedirs(rt.OUT, exist_ok=True)
log = os.path.join(rt.RUN, "frame_log.txt")
prof = os.path.join(rt.RUN, "profile.txt")
for f in (log, prof):
    if os.path.exists(f):
        os.remove(f)
if "user" in flags:
    base = rt.setup_run

    def setup(pak=None, config=None):
        p = base(pak, config)
        cfgp = os.path.join(rt.RUN, "xg2.cfg.json")
        cfg = json.load(open(cfgp, encoding="utf-8"))
        mine = json.load(open(os.path.join(rt.REL, "xg2.cfg.json"), encoding="utf-8"))
        cfg["Window"] = mine.get("Window", {})
        cv, mv = cfg["CVars"], mine.get("CVars", {})
        for k in ("gInternalResolution", "gMSAAValue", "gAdvancedResolution", "gSdlWindowedFullscreen", "gVsyncEnabled"):
            if k in mv:
                cv[k] = mv[k]
            else:
                cv.pop(k, None)
        if "vsync" in flags:
            cv["gVsyncEnabled"] = 1
        json.dump(cfg, open(cfgp, "w", encoding="utf-8"), indent=4)
        print("settings:", {k: cv.get(k) for k in ("gInternalResolution", "gMSAAValue", "gAdvancedResolution")},
              cfg["Window"].get("Width"), cfg["Window"].get("Height"), cfg["Window"].get("Fullscreen"))
        return p
    rt.setup_run = setup
env = {"XG2_REPLAY": os.path.join(rt.REPLAYS, name + ".xg2r"), "XG2_TEST_PACED": "1", "XG2_TEST_SMOOTH": rate,
       "XG2_INTERP_LOG": "1"}
if "prof" in flags:
    env["XG2_PROFILE"] = "1"
env.update(extra)
st, secs, tail = rt.run_game(env, os.path.join(rt.OUT, name + "_perf.fp"), rt.pak_for(name), timeout=600)
out = ["run: %s %.0fs" % (st, secs)]
ts, recs, t0abs = [], [], 0.0
for l in open(log):
    p = l.split()
    if p[0] == "#":
        if p[1] == "rec":
            recs.append((float(p[2]), float(p[3])))
        elif p[1] == "t0":
            t0abs = float(p[2])
        continue
    ts.append((float(p[0]), float(p[1])))
if not ts:
    sys.exit("no frames logged")
t0 = ts[0][0]
win = 5000.0
i = 0
slow = (1e9, 0.0)
while i < len(ts):
    w0 = ts[i][0]
    j = i
    while j < len(ts) and ts[j][0] < w0 + win:
        j += 1
    d = sorted(ts[k][0] - ts[k - 1][0] for k in range(max(i, 1), j))
    r = [x[1] for x in recs if w0 <= x[0] < w0 + win]
    if d:
        fps = len(d) / (sum(d) / 1000.0)
        if fps < slow[0] and j < len(ts):
            slow = (fps, w0)
        out.append("%6.0fs  %5.0f fps  median %.2f ms  99%% %.2f ms  worst %.2f ms  record avg %.2f ms (%d)" % (
            (w0 - t0) / 1000, fps, d[len(d) // 2], d[int(len(d) * 0.99)], d[-1], sum(r) / len(r) if r else 0, len(r)))
    i = j
if "prof" in flags and os.path.exists(prof):
    syms = []
    for l in open(os.path.join(rt.REL, "xg2.map"), errors="replace"):
        m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{16})\s", l)
        if m and int(m.group(2), 16):
            syms.append((int(m.group(2), 16), m.group(1)))
    syms.sort()
    addrs = [s[0] for s in syms]
    lo, hi = slow[1] - 5000, slow[1] + 10000
    rs = sorted((a, a + b) for a, b in recs)
    starts = [r[0] for r in rs]
    cnt = {"record": collections.Counter(), "draw": collections.Counter()}
    for l in open(prof):
        p = l.split()
        if len(p) < 2:
            continue
        t = float(p[0]) - t0abs
        if not lo <= t < hi:
            continue
        k = bisect.bisect_right(starts, t) - 1
        kind = "record" if k >= 0 and t < rs[k][1] else "draw"
        a = int(p[1], 16)
        n = bisect.bisect_right(addrs, a) - 1
        if 0 <= n and a - addrs[n] < 0x20000 and a < addrs[-1] + 0x20000:
            fn = syms[n][1]
        else:  # a system or driver DLL: name it by the nearest of our callers on the stack
            fn = "(outside)"
            for q in p[2:3]:
                c = int(q, 16) + (addrs[0] & ~0xFFFFFFFF)
                n = bisect.bisect_right(addrs, c) - 1
                if n >= 0:
                    fn = "(outside) <- " + syms[n][1]
        cnt[kind][fn[:90]] += 1
    for kind in ("record", "draw"):
        tot = sum(cnt[kind].values())
        out.append("")
        out.append("%s passes, %.0f-%.0f s: %d samples (about ms)" % (kind, (lo - t0) / 1000, (hi - t0) / 1000, tot))
        for fn, c in cnt[kind].most_common(28):
            out.append("  %5.1f%%  %s" % (100.0 * c / max(tot, 1), fn))
open(os.path.join(ROOT, "builds", "scratch", "perf_%s.txt" % tag), "w", encoding="utf-8").write("\n".join(out) + "\n")
print("wrote perf_%s.txt" % tag)
