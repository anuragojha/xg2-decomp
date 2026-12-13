#!/usr/bin/env python3
"""Delete regenerable scratch under build/ (never the draft .c files).

usage: clean.py [-n]     -n = only report what would be removed

Removes:
  build/cc/*            compiler intermediates (.i .s .obj .o, _convert_*.sh)
  build/perm/           permuter candidate copies
  build/idiom*_*/       idiom-tester temp dirs left by interrupted runs
  build/m2/v/           variant scratch used while trying edits by hand
Keeps everything else: build/m2/*.c, build/ov*/, build/b*/ etc. hold work-in-progress C
that docs/skip*.txt and the permuter queue point at; build/xg2.z64 is the last ROM build.
"""
import glob
import os
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def targets():
    b = os.path.join(ROOT, "build")
    for p in glob.glob(os.path.join(b, "cc", "*")):
        yield p
    for p in [os.path.join(b, "perm"), os.path.join(b, "m2", "v")] + glob.glob(os.path.join(b, "idiom*_*")):
        if os.path.isdir(p):
            yield p


def clean(dry=False, quiet=False):
    files = dirs = 0
    for p in list(targets()):
        if os.path.isdir(p):
            dirs += 1
            if not dry:
                shutil.rmtree(p, ignore_errors=True)
        else:
            files += 1
            if not dry:
                try:
                    os.remove(p)
                except OSError:
                    pass
    if not quiet:
        print(f"{'would remove' if dry else 'removed'} {files} files and {dirs} scratch dirs under build/")
    return files, dirs


if __name__ == "__main__":
    clean(dry="-n" in sys.argv)
