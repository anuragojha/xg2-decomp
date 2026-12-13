#!/usr/bin/env python3
"""Compile script for decomp-permuter: perm_compile.py IN.c -o OUT.o
The object is also kept next to OUT as OUT-minus-.o + '.c' so perm_objdump can find it."""
import os, shutil, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa

src, out = sys.argv[1], sys.argv[3]
# build() names outputs after the source basename; give each candidate a unique name
tmp = os.path.join(cc.ROOT, "build", "perm", os.path.basename(out)[:-2] + ".c")
os.makedirs(os.path.dirname(tmp), exist_ok=True)
shutil.copyfile(src, tmp)
rc = cc.compile_one(tmp, out, None)
os.remove(tmp)
sys.exit(rc)
