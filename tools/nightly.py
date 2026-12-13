"""nightly.py: the nightly dev build. Checks, builds and tests the port, then tags the build if everything passed.

  py tools/nightly.py            run every step
  py tools/nightly.py --no-rom   skip the ROM rebuild check (step 1)
  py tools/nightly.py --no-linux skip the Linux build and its replays (step 6)

Run it at the end of each night's work, after committing. Each step must pass before the next one runs, except
that the Linux half (step 6) runs beside steps 4 and 5 once the Windows build is done: the two use separate
builds and separate run folders, and a failure in either is reported with the other's results. Replays run
several at a time (JOBS; tools/replay_test.py --jobs says why that is safe and what is rerun alone), and the
game's windows are out of sight (--window hidden; port_smoke.py --hidden), so they neither appear nor take the
keyboard from whoever is at the PC: on Windows they open on a desktop of their own that is never shown, on Linux
the game draws with no window at all. Two things are left on purpose: the smoke run's sound is heard, and the one
replay on the newer Linux system opens a real window (about 25 s), the only check that the Linux program can
open one. If a step
fails, nothing is tagged, and the last good nightly is still the build to play. Steps:

  1. decomp     tools/build.py: every matched function still compiles to the original bytes (ROM identical)
  2. pins       drops the pins of newly matched functions (the match replaces the draft in the port). If a
                dropped pin had PC-only code (TARGET_PC), the step fails until that code is in src/.
                Pins changed since the last good nightly must be recorded in port/drafts/REVIEWS.txt
                (tools/port_pin.py promote checks the new pin with tools/equiv.py)
     checks     tools/stackobj.py, uninit.py, evalorder.py, addrnum.py and argwidth.py: no new C that the PC
                builds may run differently (a local struct smaller than the function given it takes; a value
                read before it is set; a result that depends on an evaluation order C leaves open; an address
                used as a number; a small number passed in fewer bytes than the function reads);
                tools/portptr.py: no port code reading a pointer the game keeps in 4 bytes as an 8-byte one
  3. build      port/build.bat
  4. smoke      tools/port_smoke.py: unattended intro, demo races and end credits, no crash, N64 audio
                running (sound tasks, voices started, non-silent output)
     datawidth  tools/datawidth.py: every value the game's C reads from its built-in data is held in the byte
                order and width the N64 code reads it (the rear-fire rockets' weave phases, 12-09)
  5. replays    tools/replay_test.py: recorded play replayed, no crash, same game state as the last good nightly;
                and attract, menus and race again with smooth frame pacing (240): still the same game state
  6. linux      the same commit built for Linux (port/build_linux.sh, in the WSL distribution XG2_WSL, default
                xg2-linux22: Ubuntu 22.04, the oldest system the release runs on) and every replay run there
                against the same references: Windows and Linux must play the same game. Then one replay of the
                same file on a newer system (XG2_WSL_NEWER, default xg2-linux: Ubuntu 24.04) when there is one.
                --no-linux leaves the step out (the report says so; no Linux release from that tag)
  7. tag        git tag nightly-YYYY-MM-DD (annotated with this report), pushed to the private origin only;
                the build is copied to builds/nightly/<tag>/ (exe, pdb, assets, and the Linux program with its
                debug file and map in linux/; the 10 newest are kept)

The report (builds/nightly/<tag>/report.md, also the tag message) lists what changed since the last good
nightly: new matches, pins dropped or changed, test results. It is the draft of the changelog for the next public
update (docs/PLAN.md, "Nightly builds").
"""
import argparse, datetime, glob, os, re, shutil, subprocess, sys, threading, time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GIT = os.environ.get("GIT") or (r"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions"
                                r"\Microsoft\TeamFoundation\Team Explorer\Git\cmd\git.exe")
if not os.path.exists(GIT):
    GIT = "git"
PY = sys.executable
REL = os.path.join(ROOT, "port", "build64", "Release")
LINUX_BUILD = os.path.join(ROOT, "port", "build-linux")
# the WSL distribution the Linux build is made and run in: Ubuntu 22.04, the oldest system the release promises
# to run on (port/build_linux.sh, port/recomplauncher.json)
WSL = os.environ.get("XG2_WSL", "xg2-linux22")
# a newer system the same program is started on as well, when there is one (Ubuntu 24.04): one replay
WSL_NEWER = os.environ.get("XG2_WSL_NEWER", "xg2-linux")
NEWER_REPLAY = "split"
JOBS = int(os.environ.get("XG2_REPLAY_JOBS", "4"))  # replays at a time, on each system
OUT = os.path.join(ROOT, "builds", "nightly")
sys.path.insert(0, os.path.join(ROOT, "tools"))


def git(*a):
    return subprocess.run([GIT] + list(a), cwd=ROOT, capture_output=True, text=True)


def run(cmd, timeout=None):
    t = time.time()
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=timeout)
    return r.returncode, r.stdout + r.stderr, time.time() - t


class Fail(Exception):
    pass


def linux_half(names, res):
    """step 6, in a thread of its own beside the Windows steps. res: lines (for the report), error, done.
    The build's first seconds rewrite the generated sources (port/gen, the same content): the Windows side is in
    its smoke run then, which only uses the built program."""
    try:
        wsl = ["wsl", "-d", WSL, "-u", "root"]
        code, out, secs = run(wsl + ["bash", "port/build_linux.sh"])
        res["lines"].append("- **linux build:** %s (%ds)" % ("ok" if code == 0 else "FAILED", secs))
        if code != 0:
            errs = [l for l in out.splitlines() if "error" in l.lower()][:15]
            res["error"] = "Linux build failed:\n" + "\n".join(errs or out.splitlines()[-20:])
            return
        # (a login shell: the display and sound of the WSL session)
        code, out, secs = run(wsl + ["bash", "-lc", "python3 tools/replay_test.py --compare --window hidden --jobs %d" % JOBS])
        summary = [l for l in out.splitlines() if l.startswith("replay_test:")]
        res["lines"].append("- **linux replays (%ds):** " % secs
                            + ("; ".join(s[len("replay_test: "):] for s in summary) or "?"))
        if code != 0:
            res["error"] = "replay test on Linux failed:\n" + out[-3000:]
            return
        # the same file on a newer system: it must start and play the same there too
        if WSL_NEWER in names.split() and WSL_NEWER != WSL:
            code, out, secs = run(["wsl", "-d", WSL_NEWER, "-u", "root", "bash", "-lc",
                                   "python3 tools/replay_test.py --compare " + NEWER_REPLAY])
            summary = [l for l in out.splitlines() if l.startswith("replay_test:")]
            res["lines"].append("- **linux, newer system (%s):** %s" % (WSL_NEWER,
                                "; ".join(s[len("replay_test: "):] for s in summary) or "?"))
            if code != 0:
                res["error"] = ("the Linux program built on %s does not play the same on %s:\n%s"
                                % (WSL, WSL_NEWER, out[-3000:]))
                return
        else:
            res["lines"].append("- **linux, newer system:** not run (no WSL distribution %s)" % WSL_NEWER)
        res["done"] = True
    except Exception:  # noqa
        import traceback
        res["error"] = "tool error in the Linux half:\n" + traceback.format_exc()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--no-rom", action="store_true")
    ap.add_argument("--no-linux", action="store_true")
    a = ap.parse_args()
    linux_done = False
    linux, linux_res = None, {"lines": [], "error": None, "done": False}
    started = time.time()
    today = datetime.date.today().isoformat()
    report = ["# Nightly %s" % today, ""]
    head = git("rev-parse", "--short", "HEAD").stdout.strip()
    tags = [t for t in git("tag", "--list", "nightly-*", "--sort=-creatordate").stdout.split() if t]
    prev = tags[0] if tags else None
    report.append("Commit %s; previous good nightly: %s" % (head, prev or "none (first nightly)"))
    report.append("")
    status = "PASS"
    try:
        if b"xg2.exe" in subprocess.run(["tasklist", "/FI", "IMAGENAME eq xg2.exe"], capture_output=True).stdout:
            raise Fail("xg2.exe is running: close the game first (the build replaces it)")
        dirty = [l for l in git("status", "--porcelain", "--", "src", "include", "port/drafts", "port/src").stdout.splitlines() if l.strip()]
        if dirty:
            raise Fail("uncommitted changes (commit first, so the tag is what was built):\n  " + "\n  ".join(dirty[:10]))

        # 1. decomp
        if not a.no_rom:
            code, out, secs = run([PY, os.path.join("tools", "build.py")])
            m = re.search(r"functions in C: (\d+)/(\d+).*?([\d,]+)/([\d,]+) bytes", out)
            same = "ROM identical to original: YES" in out
            line = "functions in C: %s/%s, %s/%s bytes" % m.groups() if m else "functions: ?"
            report.append("- **decomp:** %s; ROM identical to the original: %s (%ds)" % (line, "yes" if same else "NO", secs))
            if not same:
                raise Fail("the ROM build differs from the original:\n" + out[-3000:])
        new = [os.path.basename(p)[:8] for p in git("diff", "--name-only", "--diff-filter=A", prev, "HEAD", "--", "src").stdout.split()] if prev else []
        if prev:
            report.append("- **new matches since %s:** %s" % (prev, ", ".join(new) if new else "none"))

        # 2. pins
        import port_pin
        removed = []
        for p in sorted(glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))):
            addr = os.path.basename(p)[:8].upper()
            if addr in port_pin.matched():
                text = open(p, encoding="utf-8").read()
                src = glob.glob(os.path.join(ROOT, "src", "*", addr + ".c"))
                if "TARGET_PC" in text and not ("TARGET_PC" in open(src[0], encoding="utf-8").read() if src else False):
                    raise Fail("%s is matched, but its pin has PC-only code (TARGET_PC): move that code into %s first"
                               % (addr, os.path.relpath(src[0], ROOT) if src else "the matched file"))
                removed.append(addr)
        unpinned = [x for x in port_pin.current() if not os.path.exists(os.path.join(ROOT, "port", "drafts", x + ".c"))]
        if unpinned:
            raise Fail("unmatched functions without a pin (review, then tools/port_pin.py promote): " + " ".join(unpinned))
        changed = []
        if prev:
            for rel in git("diff", "--name-only", "--diff-filter=AM", prev, "HEAD", "--", "port/drafts").stdout.split():
                if rel.endswith(".c"):
                    changed.append(os.path.basename(rel)[:8].upper())
        rv = port_pin.reviewed_hashes()
        unreviewed = []
        for addr in changed:
            p = os.path.join(ROOT, "port", "drafts", addr + ".c")
            if os.path.exists(p) and port_pin.content_hash(open(p, encoding="utf-8").read()) not in rv.get(addr, ()):
                unreviewed.append(addr)
        if unreviewed:
            raise Fail("pins changed without tools/port_pin.py promote (no record in port/drafts/REVIEWS.txt): "
                       + " ".join(unreviewed))
        if removed:
            for addr in removed:
                os.remove(os.path.join(ROOT, "port", "drafts", addr + ".c"))
            git("add", "-A", "port/drafts")
            msg = os.path.join(os.environ.get("TEMP", ROOT), "nightly_msg.txt")
            open(msg, "w", encoding="ascii").write(
                "Nightly: drop the pins of matched functions (%s)\n\nCo-Authored-By: Claude Fable 5.2 <noreply@anthropic.com>\n"
                % ", ".join(removed))
            git("commit", "-q", "-F", msg)
            head = git("rev-parse", "--short", "HEAD").stdout.strip()
        report.append("- **pins:** %d in the port; dropped (now matched): %s; changed (reviewed): %s"
                      % (len(glob.glob(os.path.join(ROOT, "port", "drafts", "*.c"))), ", ".join(removed) or "none",
                         ", ".join(changed) or "none"))

        # 2b. the C the PC builds may run differently (see "checks" above)
        for tool in ("stackobj", "uninit", "evalorder", "addrnum", "argwidth", "portptr"):
            code, out, secs = run([PY, os.path.join("tools", tool + ".py")])
            last = out.strip().splitlines()[-1] if out.strip() else "(no output)"
            report.append("- **%s:** %s (%ds)" % (tool, last, secs))
            if code == 1:
                where = "" if tool == "portptr" else " (port/build64/%s.txt)" % tool
                raise Fail("tools/%s.py lists new places%s:\n%s" % (tool, where, out[-2000:]))

        # 3. build
        code, out, secs = run(["cmd", "/c", os.path.join("port", "build.bat")])
        ok = "BUILD OK" in out
        report.append("- **build:** %s (%ds)" % ("ok" if ok else "FAILED", secs))
        if not ok:
            errs = [l for l in out.splitlines() if "error" in l.lower()][:15]
            raise Fail("port build failed:\n" + "\n".join(errs or out.splitlines()[-20:]))

        # 6 starts here: the Linux half, beside steps 4 and 5
        if not a.no_linux:
            names = subprocess.run(["wsl", "-l", "-q"], capture_output=True).stdout.decode("utf-16-le", "replace")
            if WSL not in names.split():
                raise Fail("no WSL distribution %s for the Linux build (XG2_WSL names another; --no-linux leaves "
                           "the step out)" % WSL)
            linux = threading.Thread(target=linux_half, args=(names, linux_res), daemon=True)
            linux.start()

        # 4. smoke
        code, out, secs = run([PY, os.path.join("tools", "port_smoke.py"), "--hidden"])
        line = [l for l in out.splitlines() if l.startswith("port_smoke: ") and "after" in l]
        report.append("- **smoke test:** %s" % (line[0][len("port_smoke: "):] if line else "?") + ("" if code == 0 else " FAILED"))
        aline = [l for l in out.splitlines() if l.startswith("port_smoke: N64 audio")]
        report.append("- **smoke test audio:** %s" % (aline[0][len("port_smoke: "):] if aline else "?"))
        if code != 0:
            raise Fail("smoke test failed:\n" + out[-3000:])

        # 4b. the game's data in the byte order its code reads it (needs the build: it reads the game's memory)
        code, out, secs = run([PY, os.path.join("tools", "datawidth.py")])
        last = out.strip().splitlines()[-1] if out.strip() else "(no output)"
        report.append("- **datawidth:** %s (%ds)" % (last, secs))
        if code != 0:
            raise Fail("tools/datawidth.py: data the PC holds in another byte order than the code reads it:\n"
                       + out[-2000:])

        # 5. replays
        if os.path.exists(os.path.join(ROOT, "tools", "replay_test.py")):
            code, out, secs = run([PY, os.path.join("tools", "replay_test.py"), "--compare", "--jobs", str(JOBS), "--window", "hidden"])
            summary = [l for l in out.splitlines() if l.startswith("replay_test:")]
            report.append("- **replays (%ds):** " % secs + ("; ".join(s[len("replay_test: "):] for s in summary) or "?"))
            if code != 0:
                raise Fail("replay test failed:\n" + out[-3000:])
            # the same with smooth frame pacing: the display's timing must not change the game (the flares'
            # depth comes from the game frame itself, 12-09)
            code, out, secs = run([PY, os.path.join("tools", "replay_test.py"), "--compare", "--jobs", str(JOBS), "--window", "hidden",
                                   "--smooth", "240", "attract", "menus", "race"])
            summary = [l for l in out.splitlines() if l.startswith("replay_test:")]
            report.append("- **replays, smooth pacing 240:** "
                          + ("; ".join(s[len("replay_test: "):] for s in summary) or "?"))
            if code != 0:
                raise Fail("replay test with smooth frame pacing failed:\n" + out[-3000:])

        # 6. Linux: this commit built in WSL (wsl.exe starts in this folder as Linux sees it), then every replay
        # against the same references as Windows (linux_half, started after the build)
        if a.no_linux:
            report.append("- **linux:** not run (--no-linux)")
        else:
            linux.join()
            report += linux_res["lines"]
            linux_res["lines"] = []
            if linux_res["error"]:
                raise Fail(linux_res["error"])
            linux_done = linux_res["done"]
    except Fail as e:
        status = "FAIL"
        report.append("")
        report.append("**FAILED:** " + str(e))
    except Exception as e:  # noqa
        import traceback
        status = "FAIL"
        report.append("")
        report.append("**FAILED (tool error):** " + traceback.format_exc())
    if linux is not None and (linux.is_alive() or linux_res["lines"]):
        # a Windows step failed while the Linux half was still going: its results belong in the same report
        linux.join()
        report.append("")
        report += linux_res["lines"]
        if linux_res["error"]:
            report.append("**FAILED as well:** " + linux_res["error"])
    report.append("")
    report.append("(%d minutes)" % round((time.time() - started) / 60))

    report.append("")
    if status == "PASS":
        tag = "nightly-" + today
        n = 2
        while git("rev-parse", "-q", "--verify", "refs/tags/" + tag).returncode == 0:
            tag = "nightly-%s.%d" % (today, n)
            n += 1
        report[0] = "# %s" % tag
        report.append("**Result: PASS**, tagged %s" % tag)
        dest = os.path.join(OUT, tag)
        os.makedirs(dest, exist_ok=True)
        for f in ("xg2.exe", "xg2.pdb"):
            shutil.copy2(os.path.join(REL, f), dest)
        if os.path.isdir(os.path.join(REL, "assets")):
            shutil.copytree(os.path.join(REL, "assets"), os.path.join(dest, "assets"), dirs_exist_ok=True)
        if linux_done:  # the Linux program as tested, with its debug information and map (crash reports)
            os.makedirs(os.path.join(dest, "linux"), exist_ok=True)
            for f in ("xg2", "xg2.debug", "xg2.map"):
                shutil.copy2(os.path.join(LINUX_BUILD, f), os.path.join(dest, "linux"))
        text = "\n".join(report) + "\n"
        open(os.path.join(dest, "report.md"), "w", encoding="utf-8", newline="\n").write(text)
        msgf = os.path.join(os.environ.get("TEMP", ROOT), "nightly_tag.txt")
        open(msgf, "w", encoding="utf-8").write(text)
        git("tag", "-a", tag, "-F", msgf)
        r = git("push", "-q", "origin", "refs/tags/" + tag)   # the private origin (never the public repo)
        if r.returncode:
            print("nightly: tag not pushed: " + r.stderr.strip())
        keep = sorted(glob.glob(os.path.join(OUT, "nightly-*")), key=os.path.getmtime)
        for old in keep[:-10]:
            shutil.rmtree(old, ignore_errors=True)
    else:
        report.append("**Result: FAIL**, not tagged; the last good nightly is %s" % (prev or "none"))
        text = "\n".join(report) + "\n"
        os.makedirs(OUT, exist_ok=True)
        open(os.path.join(OUT, "failed-%s.md" % today), "w", encoding="utf-8", newline="\n").write(text)
    print(text)
    sys.exit(0 if status == "PASS" else 1)


if __name__ == "__main__":
    main()
