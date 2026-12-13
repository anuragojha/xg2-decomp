"""public_readme.py DEST: the public repo's README and its images, written into DEST (a clone of it).

README.md = docs/PUBLIC_README.md without its HTML comments; docs/badges/*.svg and docs/progress/*.svg as they are.
Stops if a personal path, e-mail address, the private repo's name or a token is in any of them (the same test as
tools/public_export.py), or if the README points at an image that is not there."""
import os, re, sys

if len(sys.argv) != 2:
    sys.exit(__doc__)
root, dest = os.path.dirname(os.path.dirname(os.path.abspath(__file__))), sys.argv[1]
if not os.path.isdir(os.path.join(dest, ".git")):
    sys.exit("public_readme: %s is not a git checkout" % dest)
BAD = re.compile(r"[\w.+-]+@(gmail|hotmail|outlook|yahoo)\.\w+|C:[\\/]+Users[\\/]+\w+|xg2-decomp-d[e]v|"
                 r"ghp_[A-Za-z0-9]{20}|github_pat_\w{20}|\bsk-[A-Za-z0-9-]{20}", re.I)
text = open(os.path.join(root, "docs", "PUBLIC_README.md"), encoding="utf-8").read().replace("\r\n", "\n")
text = re.sub(r"<!--.*?-->\n?", "", text, flags=re.S)
text = re.sub(r"\n{3,}", "\n\n", text)
out = {"README.md": text.encode("utf-8")}
for sub in ("badges", "progress"):
    d = os.path.join(root, "docs", sub)
    for f in sorted(os.listdir(d)):
        if f.endswith(".svg"):
            out["docs/%s/%s" % (sub, f)] = open(os.path.join(d, f), "rb").read().replace(b"\r\n", b"\n")
bad = []
for name, data in out.items():
    for m in BAD.finditer(data.decode("utf-8", "replace")):
        bad.append("%s: %s" % (name, m.group(0)))
for img in re.findall(r"\]\((docs/[\w/.-]+\.svg)\)", text):
    if img not in out:
        bad.append("README points at a missing image: " + img)
if "<!--" in text:
    bad.append("an HTML comment is left in the README")
if bad:
    sys.exit("public_readme: not written:\n  " + "\n  ".join(bad))
for name, data in out.items():
    p = os.path.join(dest, name.replace("/", os.sep))
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, "wb").write(data)
print("public_readme: %d files written" % len(out))
