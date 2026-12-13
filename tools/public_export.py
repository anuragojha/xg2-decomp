"""tools/public_export.py DEST: write the public repository's tree into DEST (a clone of the public repo).

Copies every tracked file except what must stay private, puts docs/PUBLIC_README.md in as README.md, and
refuses to finish if a personal path, e-mail address or token is found. DEST's .git is kept; every other file
in DEST is replaced, so DEST ends up exactly the public tree. Review with git status / git diff there, then
commit and push by hand (with the user's go-ahead).

Never public: asm/ (the ROM's disassembly: regenerated from the player's own ROM), drafts/ (backup of
non-matching work in progress), .claude/ and the permuter queue scripts (this machine's setup),
docs/CONTINUE_PROMPT.md (session notes), the private repo's own README, backup/ (the session memory notes,
kept in the private repo as a second copy) and tests/replays/champ.* (a championship recording made from the
user's own save: the replay tests run it when it is there and go without it when it is not).

The list is checked twice: files matching EXCLUDE are left out, and the export stops if anything matching
NEVER is still about to be written (so loosening EXCLUDE by mistake cannot publish them)."""
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXCLUDE = re.compile(r"^(asm/|drafts/|\.claude/|queue_\w+\.bat$|README\.md$|docs/PUBLIC_README\.md$|"
                     r"docs/CONTINUE_PROMPT\.md$|tools/keep_working\.py$|backup/|tests/replays/champ\.)")
# never written, whatever EXCLUDE says: the private top-level folders (port/drafts/, the port's pins, is
# public), the recording wherever it sits, and any Controller Pak file
NEVER = re.compile(r"^(asm|drafts|\.claude|backup)/|(^|/)champ\.(fp|mpk|xg2r)$|\.mpk$")
# lines dropped from these files (private-repo housekeeping)
DROP = {"docs/PLAN.md": (re.compile(r"^   - Repos \(2026-12-06\)"), re.compile(r"^4\. "))}
BAD = re.compile(r"[\w.+-]+@(gmail|hotmail|outlook|yahoo)\.\w+|C:[\\/]+Users[\\/]+\w+|xg2-decomp-d[e]v|"
                 r"ghp_[A-Za-z0-9]{20}|github_pat_\w{20}|\bsk-[A-Za-z0-9-]{20}", re.I)
EXTRA_IGNORE = "\n# generated from your own ROM, or private work in progress: never committed\n/asm/\n/drafts/\n/.claude/\n"


GIT = shutil.which("git") or (r"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE"
                              r"\CommonExtensions\Microsoft\TeamFoundation\Team Explorer\Git\cmd\git.exe")


def git(*a):
    return subprocess.run([GIT, "-C", ROOT] + list(a), capture_output=True, text=True, check=True).stdout


def main(dest):
    if not os.path.isdir(os.path.join(dest, ".git")):
        sys.exit("public_export: %s is not a git checkout" % dest)
    files = [f for f in git("ls-files", "-z").split("\0") if f and not EXCLUDE.match(f)]
    private = [f for f in files if NEVER.search(f)]
    if private:  # before anything in DEST is touched
        sys.exit("public_export: private files would be published, nothing written:\n  " + "\n  ".join(private))
    for e in os.listdir(dest):
        if e != ".git":
            p = os.path.join(dest, e)
            shutil.rmtree(p) if os.path.isdir(p) else os.remove(p)
    bad = []
    for f in files + ["docs/PUBLIC_README.md"]:
        out = "README.md" if f == "docs/PUBLIC_README.md" else f
        data = open(os.path.join(ROOT, f), "rb").read()
        if f in DROP:
            start, stop = DROP[f]
            lines, keep, skipping = data.decode("utf-8").split("\n"), [], False
            for l in lines:
                if start.match(l):
                    skipping = True
                elif skipping and (stop.match(l) or not l.startswith("     ")):
                    skipping = False
                if not skipping:
                    keep.append(l)
            data = "\n".join(keep).encode("utf-8")
        if f == ".gitignore":
            data += EXTRA_IGNORE.encode()
        text = data.decode("utf-8", "replace")
        for m in BAD.finditer(text):
            bad.append("%s:%d %s" % (out, text.count("\n", 0, m.start()) + 1, m.group(0)))
        p = os.path.join(dest, out)
        os.makedirs(os.path.dirname(p) or dest, exist_ok=True)
        open(p, "wb").write(data)
    if bad:
        sys.exit("public_export: personal or private text found, fix before publishing:\n  " + "\n  ".join(bad))
    print("public_export: %d files written to %s" % (len(files) + 1, dest))


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
