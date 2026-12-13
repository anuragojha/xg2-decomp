#!/usr/bin/env python3
"""Create a decomp-permuter work dir for a near miss.
usage: perm_setup.py ADDR SRC.c      -> perm/ADDR/ (base.c, target.o, compile.sh, settings.toml)
Then run: tools\\permute.bat ADDR   (see docs/TOOLS.md)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa

addr, src = sys.argv[1].upper(), sys.argv[2]
d = os.path.join(cc.ROOT, "perm", addr)
os.makedirs(d, exist_ok=True)
ctx = open(os.path.join(cc.ROOT, "include", "common.h")).read()
open(os.path.join(d, "base.c"), "w").write(cc.preprocess(ctx + "\n" + open(src).read()))
# target.o only needs to be a valid ELF object (perm_objdump compares against the ROM): compile the draft
if cc.compile_one(src, os.path.join(d, "target.o"), os.path.join(cc.ROOT, "include", "common.h")):
    sys.exit("could not compile " + src)
tools = os.path.join(cc.ROOT, "tools").replace("\\", "/")
# base.c loses comments, so carry a per-file /* CC_FLAGS: ... */ directive through the environment
import re
m = re.search(r"/\*\s*CC_FLAGS:\s*(.*?)\s*\*/", open(src).read())
extra = f"import os\nos.environ['CC_EXTRA_FLAGS'] = {m.group(1)!r}\n" if m else ""
open(os.path.join(d, "compile.sh"), "w").write(
    extra +
    "import runpy, sys\n"
    f"sys.argv = ['{tools}/perm_compile.py'] + sys.argv[1:]\n"
    f"runpy.run_path('{tools}/perm_compile.py', run_name='__main__')\n")
py = sys.executable.replace("\\", "/")
open(os.path.join(d, "settings.toml"), "w").write(
    f'func_name = "func_{addr}"\n'
    'compiler_type = "gcc"\n'
    f'objdump_command = "\\"{py}\\" \\"{tools}/perm_objdump.py\\" {addr}"\n')
print("created", d)
