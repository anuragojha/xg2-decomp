"""perf_waits.py FROM_S TO_S: from frame_log.txt (run folder), the drawn frames in that stretch: averages of the draw
call, its queue wait and Present, and a sample of consecutive frames around recordings."""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
log = os.path.join(ROOT, "tests", "replays", "out", "run", "frame_log.txt")
a, b = float(sys.argv[1]) * 1000, float(sys.argv[2]) * 1000
rows, recs = [], []
for l in open(log):
    p = l.split()
    if p[0] == "#":
        if p[1] == "rec":
            recs.append((float(p[2]), float(p[3])))
        continue
    rows.append([float(x) for x in p])
t0 = rows[0][0]
sel = [r for r in rows if a <= r[0] - t0 < b and len(r) >= 5]
n = len(sel)
out = ["%d frames in %.0f-%.0f s: %.0f fps" % (n, a / 1000, b / 1000, n / ((b - a) / 1000))]
out.append("draw call avg %.2f ms; of it queue wait %.2f, Present %.2f; so work %.2f" % (
    sum(r[2] for r in sel) / n, sum(r[3] for r in sel) / n, sum(r[4] for r in sel) / n,
    sum(r[2] - r[3] - r[4] for r in sel) / n))
rs = [r for r in recs if a <= r[0] - t0 < b]
out.append("recordings: %d, avg %.2f ms" % (len(rs), sum(r[1] for r in rs) / max(len(rs), 1)))
out.append("end ms   gap   draw  wait  present   (R = a recording before it)")
prev = None
k = 0
for r in sel[200:260]:
    while k < len(recs) and recs[k][0] < r[0] - r[2] - 20:
        k += 1
    mark = ""
    if prev is not None:
        for q in recs:
            if prev < q[0] <= r[0]:
                mark = "R %.2f" % q[1]
    out.append("%9.2f %5.2f %5.2f %5.2f %5.2f  %s" % (r[0] - t0, r[0] - prev if prev else 0, r[2], r[3], r[4], mark))
    prev = r[0]
open(os.path.join(ROOT, "builds", "scratch", "waits.txt"), "w").write("\n".join(out) + "\n")
