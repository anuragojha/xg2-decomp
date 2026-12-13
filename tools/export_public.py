"""export_public.py: write the public source tree (github.com/jrnelluc/xg2-decomp) from this repo.

  py tools/export_public.py --out DIR [--rom FILE]

DIR is a checkout of the public repo: everything in it except .git is replaced by the export, so `git status`
there shows exactly what an upload would change. Nothing is committed or pushed.

What goes out is a fixed list (PUBLIC below), never "everything but": our own C (src/, the port's drafts),
the port, the tools, the decomp's config and symbol files, the replay tests (inputs and fingerprints), and the
public docs (docs/BUILDING.md says how to build). What never goes out: asm/ (the ROM disassembly) and anything else made from the ROM, the working
notes (docs/NOTES.md, PLAN.md and the rest), drafts/ and backup/, .claude/, local scripts, and the championship
recording made from the user's own save (tests/replays/champ.*, any .mpk). NEVER below is checked on the final
list as a second guard. README.md is
docs/PUBLIC_README.md without its first comment (the note to us); .gitignore is written here for the public tree.

Before anything is written, two checks, each of which stops the export:
  - game data: every file is scanned against the ROM and the decompressed code and assets in extracted/, as the
    release packages are (tools/package.py: any shared run of 32+ bytes, as stored or byte-swapped); the number
    lists in C initialisers are scanned too, packed as the N64 stores them (big-endian 8/16/32-bit and floats);
  - private text: e-mail addresses, home folders and local paths, the private repo's name, network shares, keys.
"""
import argparse, os, re, shutil, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import package  # noqa: E402  (the ROM scan the release packages use)

GIT = os.environ.get("GIT") or (r"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions"
                                r"\Microsoft\TeamFoundation\Team Explorer\Git\cmd\git.exe")
if not os.path.exists(GIT):
    GIT = "git"

# tracked files that go public: folders (with a trailing /) and single files
PUBLIC = [
    "src/", "include/", "port/", "tools/", "tests/", ".github/",
    "LICENSE", "CHANGELOG.md", ".gitattributes",
    "build.bat", "xg2_main.yaml", "xg2_main.ld", "symbol_addrs.txt", "undefined_funcs_auto.txt",
    "undefined_syms_auto.txt",
    "docs/BUILDING.md", "docs/libultra_map.txt", "docs/badges/", "docs/progress/",
]
# inside those, left out all the same
NOT_PUBLIC = [
    # the championship recording, made from the user's own save (champ.mpk is a copy of it): the old export
    # (public_export.py, 12-11) kept it private; the replay tests go without it when it is absent. (12-12: went out
    # with the first source export; left out from the next one if the user agrees.)
    re.compile(r"(^|/)champ\.(fp|mpk|xg2r)$"), re.compile(r"\.mpk$"),
    # this machine's working setup, of no use to anyone else
    re.compile(r"^tools/(keep_working|save_drafts|queue_status|queue_stop)\.py$"),
    # the old export scripts, if they ever come back from an older branch (removed 12-12; this file replaces them)
    re.compile(r"^tools/(public_export|public_readme)\.py$"),
]
# a second guard, checked on the final list whatever PUBLIC and NOT_PUBLIC say: the export stops if any is there
NEVER = re.compile(r"^(asm|extracted|drafts|backup|\.claude|perm)/|(^|/)champ\.(fp|mpk|xg2r)$|\.mpk$|\.z64$|"
                   r"^docs/(NOTES|PLAN|CONTINUE_PROMPT|PROCESS_REVIEW)\.md$")

# top-level names in --out the export leaves as they are: git's own folder, and the ownership file Quiver Launcher's
# developer portal asks a project to add (quiverlauncher.com; a code it gives, committed straight to the public repo)
KEEP_IN_OUT = {".git", ".quiver-verify"}

PRIVATE = [
    (re.compile(r"[\w.+-]+@(?:gmail|hotmail|outlook|yahoo|icloud|proton(?:mail)?)\.\w+", re.I), "an e-mail address"),
    (re.compile(r"[A-Z]:[\\/]+Users[\\/]", re.I), "a Windows home folder"),
    (re.compile(r"/mnt/[a-z]/Users/", re.I), "a Windows home folder (WSL path)"),
    (re.compile(r"/home/(?!runner\b)[a-z_][\w-]*/", re.I), "a Linux home folder"),
    (re.compile(r"jrnel(?!luc)", re.I), "the PC's user name"),
    (re.compile(r"xg2-decomp-dev"), "the private repo's name"),
    (re.compile(r"\b192\.168\.\d+\.\d+|\\\\192\.|Z:[\\/]+PROJECT", re.I), "a network share"),
    (re.compile(r"OneDrive", re.I), "a OneDrive path"),
    (re.compile(r"\b(?:ghp|gho|github_pat)_[A-Za-z0-9_]{10,}"), "a GitHub token"),
]
# number lists allowed to match the ROM: a function's own local constant table, written in its C (the code needs
# it; the N64's compiler put it beside the code, as every decomp's C has them). (file, reason)
NUMBERS_OK = {
    "port/drafts/8010D09C.c": "the local table of 10 floats (1, 3, 1, 1, 1, 1, 3, 6, 15, 10) in the function",
    "src/overlay_2/80100A04.c": "the local table of 25 small numbers (-1 to 4) in the function, a button map",
}
# lines allowed to match (file, text the line contains, why)
PRIVATE_OK = [
    ("tools/export_public.py", "", "this file's own patterns"),
]

GITIGNORE = """# the ROM and everything made from it stay on your own PC
baserom*
*.z64
*.n64
*.v64
asm/
extracted/
build/
# tools and output
.venv*/
__pycache__/
toolchain/
perm/
builds/
tests/replays/out/
tests/replays/out-linux/
# libultraship (cloned by the build setup, docs/BUILDING.md) and the port's build output
port/libultraship/
port/build*/
port/vcpkg/
port/*.log
port/gen/
port/x64/
port/Release/
port/run/
"""


def tracked():
    out = subprocess.run([GIT, "ls-files", "-z"], cwd=ROOT, capture_output=True).stdout.decode("utf-8")
    return [f for f in out.split("\0") if f]


def chosen(files):
    pick = []
    for f in files:
        if not any(f == p or (p.endswith("/") and f.startswith(p)) for p in PUBLIC):
            continue
        if any(r.search(f) for r in NOT_PUBLIC):
            continue
        pick.append(f)
    return pick


def readme():
    t = open(os.path.join(ROOT, "docs", "PUBLIC_README.md"), encoding="utf-8").read()
    return re.sub(r"<!-- Draft of README\.md.*?-->\n\n", "", t, count=1, flags=re.S).encode("utf-8")


NUM = re.compile(r"-?(?:0[xX][0-9a-fA-F]+|\d+\.\d*(?:[eE][-+]?\d+)?[fF]?|\d+[fF]|\d+)[uUlL]*")


def number_runs(text):
    """the number lists in C initialisers ({ 1, 2, 0x30, 1.5f, ... }), packed as the N64 stores them"""
    out = []
    for body in re.findall(r"=\s*\{([^{}]*)\}", text):
        nums = NUM.findall(body)
        if len(nums) < 4:
            continue
        ints, floats = [], []
        for n in nums:
            s = n.rstrip("uUlL")
            if re.search(r"[.eEfF]", s) and not s.lower().startswith(("0x", "-0x")):
                v = float(s.rstrip("fF"))
                floats.append(v)
                ints.append(None)
            else:
                ints.append(int(s, 0))
                floats.append(None)
        for fmt, mask in ((">I", 0xFFFFFFFF), (">H", 0xFFFF), (">B", 0xFF)):
            b = b"".join(struct.pack(fmt, (i if i is not None else 0) & mask) for i in ints)
            out.append(b)
        if any(f is not None for f in floats):
            out.append(b"".join(struct.pack(">f", f if f is not None else float(i or 0)) for f, i in zip(floats, ints)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out")
    ap.add_argument("--rom", default=os.path.join(ROOT, "baserom.us.z64"))
    ap.add_argument("--check", action="store_true", help="the checks only; nothing written")
    a = ap.parse_args()
    out = os.path.abspath(a.out or ".")
    if not a.check and (not a.out or os.path.abspath(ROOT) == out or not os.path.isdir(os.path.join(out, ".git"))):
        sys.exit("export_public: --out must be a checkout of the public repo (a folder with .git), not this repo")

    files = [(f, open(os.path.join(ROOT, f), "rb").read()) for f in chosen(tracked())]
    files += [("README.md", readme()), (".gitignore", GITIGNORE.encode())]
    never = [f for f, _ in files if NEVER.search(f)]
    if never:
        sys.exit("export_public: FAILED: never-public files on the list: " + " ".join(never))
    have = {f for f, _ in files}
    for need in ("docs/BUILDING.md", "port/functions.txt"):
        if need not in have and not a.check:
            sys.exit("export_public: %s is not tracked yet" % need)

    # private text
    bad = 0
    for f, data in files:
        if any(f == ok for ok, _, _ in PRIVATE_OK):
            continue
        try:
            text = data.decode("utf-8")
        except UnicodeDecodeError:
            continue
        for n, line in enumerate(text.splitlines(), 1):
            for rx, what in PRIVATE:
                if rx.search(line):
                    bad += 1
                    if bad <= 40:
                        print("  private text (%s): %s:%d: %s" % (what, f, n, line.strip()[:120]))
    if bad:
        sys.exit("export_public: FAILED: %d lines with private text; nothing written" % bad)
    print("export_public: %d files, no private text" % len(files))

    # game data
    print("export_public: scanning %d files (%.1f MB) against the ROM ..."
          % (len(files), sum(len(d) for _, d in files) / 1e6), flush=True)
    idx, forms = package.build_index(open(a.rom, "rb").read())
    hits = 0
    for f, data in files:
        blobs = [("", data)]
        if f.endswith((".c", ".h", ".inc", ".cpp")) and f not in NUMBERS_OK:
            blobs += [(" (numbers)", b) for b in number_runs(data.decode("utf-8", "replace"))]
        for how, b in blobs:
            for off, ln, form, ro in package.scan(b, idx, forms):
                hits += 1
                if hits <= 20:
                    print("  %s%s +%X: %d bytes match the ROM (%s) at %X" % (f, how, off, ln, form, ro))
    if hits:
        sys.exit("export_public: FAILED: %d runs of game data found; nothing written" % hits)
    print("export_public: no game data found")
    if a.check:
        return

    # write: everything in --out except .git (and files a launcher's site asked to have in the public repo, added
    # there, not here) is replaced
    for name in os.listdir(out):
        if name in KEEP_IN_OUT:
            continue
        p = os.path.join(out, name)
        shutil.rmtree(p) if os.path.isdir(p) else os.remove(p)
    for f, data in files:
        p = os.path.join(out, f)
        os.makedirs(os.path.dirname(p) or out, exist_ok=True)
        open(p, "wb").write(data)
    print("export_public: wrote %d files to %s" % (len(files), out))


if __name__ == "__main__":
    main()
