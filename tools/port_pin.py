"""port_pin.py: the drafts the PC port compiles, pinned in port/drafts/ADDR.c.

Unmatched functions run in the PC port as drafts, and drafts are what matching tools rewrite to score closer
to the N64 code. A lower score does not mean the same behaviour (12-07: an overnight pass swapped pointer
operands and redirected a display-list pointer; the port crashed twice). So the port no longer builds from
whatever draft scores best: port/gen_sources.py compiles port/drafts/ADDR.c, a committed copy that changes
only through this tool, after a review.

  py tools/port_pin.py init REV      pin every unmatched function's port draft as of commit REV
  py tools/port_pin.py status        list unmatched functions whose current best draft differs from the pin
  py tools/port_pin.py diff ADDR     show what promoting ADDR would change
  py tools/port_pin.py promote ADDR [--from FILE] [--reviewed "why"]
                                     pin the current best draft (or FILE): only to fix a bug found in the port

The rules (docs/PLAN.md, "Nightly builds"):
  - A pin changes only when its function is matched (the match replaces it: `status --clean`, done by
    tools/nightly.py) or to fix a bug found in the port. A draft that only scores closer is never promoted:
    players gain nothing from it, and that is what crashed the port on 12-07.
  - promote runs tools/equiv.py on the new pin: SAME (behaves like the original code) is required; anything else
    needs --reviewed "reason" after reading the difference line by line. Every promotion is recorded in
    port/drafts/REVIEWS.txt, and tools/nightly.py refuses pins changed without a record.

A matched function (src/) always wins over its pin."""
import datetime, difflib, glob, hashlib, os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
os.chdir(ROOT)
import build  # noqa: E402

PIN = os.path.join(ROOT, "port", "drafts")
GIT = os.environ.get("GIT") or (r"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions"
                                r"\Microsoft\TeamFoundation\Team Explorer\Git\cmd\git.exe")  # (as tools/nightly.py)
if not os.path.exists(GIT):
    GIT = "git"


def matched():
    return {os.path.basename(f)[:8].upper() for f in glob.glob("src/*/*.c")}


def current():
    """address -> the draft the port would compile without pins (functional variant first, then best draft)."""
    have = matched()
    out = {}
    for addr, f in sorted(build.best_drafts().items()):
        if addr in have:
            continue
        fn = os.path.join(os.path.dirname(f), addr + "_fn.c")
        out[addr] = fn if os.path.exists(fn) else f
    return out


def git_show(rev, rel):
    r = subprocess.run([GIT, "show", "%s:%s" % (rev, rel)], capture_output=True)
    return r.stdout.decode("utf-8") if r.returncode == 0 else None


def read(p):
    return open(p, encoding="utf-8").read()


def write_pin(addr, text):
    os.makedirs(PIN, exist_ok=True)
    open(os.path.join(PIN, addr + ".c"), "w", encoding="utf-8", newline="\n").write(text)


def init(rev):
    t = int(subprocess.run([GIT, "log", "-1", "--format=%ct", rev], capture_output=True, text=True).stdout)
    bad = []
    for addr, f in current().items():
        rel = os.path.relpath(f, ROOT).replace("\\", "/")
        d = "drafts/" + rel[len("build/"):]
        m2 = "drafts/m2/"
        # the same file as committed at REV, else the m2 draft (or its _fn variant) as committed at REV
        text = git_show(rev, d)
        if text is None and os.path.getmtime(f) < t:
            text = read(f)  # untracked, but older than REV and untouched since
        if text is None:
            text = git_show(rev, m2 + addr + "_fn.c") or git_show(rev, m2 + addr + ".c")
            if text is not None:
                print("%s: %s is newer than %s; pinned %s's m2 draft instead" % (addr, rel, rev, rev))
        if text is None:
            bad.append((addr, rel))
            continue
        write_pin(addr, text)
    for addr, rel in bad:
        print("%s: no draft at %s (current %s): not pinned, review and promote by hand" % (addr, rev, rel))
    print("pinned %d" % len(glob.glob(os.path.join(PIN, "*.c"))))


def status(clean):
    cur = current()
    have = matched()
    for p in sorted(glob.glob(os.path.join(PIN, "*.c"))):
        addr = os.path.basename(p)[:8].upper()
        if addr in have:
            print("%s: matched; pin %s" % (addr, "removed" if clean else "obsolete (status --clean)"))
            if clean:
                os.remove(p)
    for addr, f in cur.items():
        p = os.path.join(PIN, addr + ".c")
        if not os.path.exists(p):
            print("%s: NOT PINNED (current %s)" % (addr, os.path.relpath(f, ROOT)))
        elif read(p) != read(f):
            print("%s: pin differs from %s" % (addr, os.path.relpath(f, ROOT)))


def diff(addr):
    f = current()[addr]
    p = os.path.join(PIN, addr + ".c")
    old = read(p).splitlines(True) if os.path.exists(p) else []
    sys.stdout.writelines(difflib.unified_diff(old, read(f).splitlines(True), "pin/" + addr, os.path.relpath(f, ROOT)))


REVIEWS = os.path.join(PIN, "REVIEWS.txt")


def content_hash(text):
    return hashlib.sha1(text.replace("\r\n", "\n").encode("utf-8")).hexdigest()[:12]


def reviewed_hashes():
    """address -> set of pin content hashes recorded in REVIEWS.txt"""
    out = {}
    if os.path.exists(REVIEWS):
        for line in open(REVIEWS, encoding="utf-8"):
            p = line.split()
            if len(p) >= 3 and not line.startswith("#"):
                out.setdefault(p[1].upper(), set()).add(p[2])
    return out


def equiv_status(path):
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "equiv.py"), path, "--trials", "300", "-j", "1"],
                       capture_output=True, text=True)
    lines = [l for l in r.stdout.splitlines() if l[:8].isalnum() and len(l) > 15]
    print("\n".join(lines) or r.stdout[-2000:] + r.stderr[-2000:])
    return lines[0].split()[1] if lines else "ERROR"


def promote(addr, src=None, note=None):
    f = src or current()[addr]
    text = read(f)
    st = equiv_status(f)
    if st not in ("SAME", "SAME~") and not note:
        sys.exit("%s: %s against the original code: not promoted. Read the difference (tools/equiv.py --trace), "
                 "then promote again with --reviewed \"why it is right\"" % (addr, st))
    write_pin(addr, text)
    new = not os.path.exists(REVIEWS)
    with open(REVIEWS, "a", encoding="utf-8", newline="\n") as fh:
        if new:
            fh.write("# port_pin.py promote: date, address, pin content hash, tools/equiv.py result, review note\n")
        fh.write("%s %s %s %s %s\n" % (datetime.date.today().isoformat(), addr, content_hash(text), st, note or "-"))
    print("%s: pinned %s (%s)" % (addr, os.path.relpath(f, ROOT), st))


if __name__ == "__main__":
    a = sys.argv[1:]
    opt = lambda k: a[a.index(k) + 1] if k in a and a.index(k) + 1 < len(a) else None
    if a[:1] == ["init"]:
        init(a[1])
    elif a[:1] == ["status"]:
        status("--clean" in a)
    elif a[:1] == ["diff"]:
        diff(a[1].upper())
    elif a[:1] == ["promote"]:
        promote(a[1].upper(), opt("--from"), opt("--reviewed"))
    else:
        print(__doc__)
