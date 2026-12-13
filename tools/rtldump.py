"""rtldump.py FILE.c [FLAGS]: compile FILE with cc1 RTL dumps (default `-dS -dl`: after sched1 and after
local-alloc) and print where they landed (build/cc/<name>_rtld.i.sched / .lreg). Use it on register-tie
near-misses: in the .sched dump, local-alloc priority for a pseudo is ~ log2(refs)*refs / (death - birth)
over the post-sched1 insn order, and higher priority takes the lower free hard reg (80111E80: x/y/z got
f8/f10/f12 in order of shortest life). Other useful letters: -dc (combine) -dL (loop) -dg (greg)."""
import os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
f = sys.argv[1]
flags = sys.argv[2] if len(sys.argv) > 2 else "-dS -dl"
env = dict(os.environ, CC_TAG="_rtld", CC_EXTRA_FLAGS=flags)
subprocess.run([sys.executable, "tools/cc.py", f], cwd=ROOT, env=env, capture_output=True, text=True)
base = os.path.splitext(os.path.basename(f))[0] + "_rtld"
d = os.path.join(ROOT, "build", "cc")
for n in sorted(os.listdir(d)):
    if n.startswith(base) and not n.endswith((".o", ".obj", ".s")):
        print(os.path.join("build", "cc", n))
