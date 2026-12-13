"""implicitcheck.py [FILE...]: compile each draft with -Wimplicit and list implicit function declarations,
i.e. calls to names the draft never declared. In a draft that almost always means an undefined MACRO used as
a function (80125BFC: GMAX(...) inside gDPLoadMultiBlock_4b compiled into two real calls; defining GMAX took
it 256 -> 70 and then to a match) or a missing prototype (wrong argument / return handling).
Default: every draft that docs/skip_pending.txt points at."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa: E402  (preprocess, TC)

CTX = os.path.join(ROOT, "include", "common.h")


def drafts():
    out = []
    for l in open(os.path.join(ROOT, "docs", "skip_pending.txt"), encoding="utf-8"):
        if not re.match(r"[0-9A-F]{8}\b", l):
            continue
        for rel in re.findall(r"build/(\S+?\.c)\b", l):
            p = os.path.join(ROOT, "build", rel)
            if os.path.exists(p) and p not in out:
                out.append(p)
    return out


def check(f):
    body = open(f, encoding="utf-8", errors="replace").read()
    txt = open(CTX).read() + "\n" + body
    base = os.path.join(ROOT, "build", "cc", "implicit_%d" % (abs(hash(f)) % 10**8))
    os.makedirs(os.path.dirname(base), exist_ok=True)
    open(base + ".i", "w").write(cc.preprocess(txt))
    r = subprocess.run([os.path.join(cc.TC, "cc1n64.exe"), "-quiet", "-O2", "-ffast-math", "-Wimplicit",
                        "-o", base + ".s", base + ".i"], capture_output=True, text=True)
    for ext in (".i", ".s"):
        try:
            os.remove(base + ext)
        except OSError:
            pass
    names = sorted(set(re.findall(r"implicit declaration of function `?'?(\w+)", r.stderr + r.stdout)))
    return f, names


files = [os.path.abspath(x) for x in sys.argv[1:]] or drafts()
with ThreadPoolExecutor(6) as ex:
    res = list(ex.map(check, files))
n = 0
for f, names in res:
    if names:
        n += 1
        print("%s: %s" % (os.path.relpath(f, ROOT), ", ".join(names)))
print("%d drafts with implicit declarations" % n)
