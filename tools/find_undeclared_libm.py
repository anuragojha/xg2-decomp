"""List game C files (port build list) that call a C library maths function without declaring it. MSVC then
assumes 'int f()', passing doubles and reading the result from eax while the real float result stays on the
x87 stack (PC port only). usage: py tools/find_undeclared_libm.py"""
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAMES = ["sqrtf", "sqrt", "sinf", "cosf", "sin", "cos", "fabsf", "fabs", "atan2f", "atan2", "atanf", "acosf",
         "asinf", "tanf", "powf", "pow", "floorf", "ceilf", "fmodf", "expf", "logf"]

files = []
for line in open(os.path.join(ROOT, "port", "gen", "sources.cmake"), encoding="utf-8"):
    line = line.strip().strip('"')
    if line.endswith(".c"):
        files.append(line.replace("${XG2_ROOT}", ROOT))
n = 0
for f in files:
    s = open(f, encoding="utf-8", errors="replace").read()
    s = re.sub(r"/\*.*?\*/", " ", s, flags=re.S)
    for name in NAMES:
        uses = [m for m in re.finditer(r"(?<![\w.>])" + name + r"\s*\(", s)]
        if not uses:
            continue
        decl = re.search(r"\b(f32|f64|float|double)\s+" + name + r"\s*\(", s)
        if not decl:
            n += 1
            print(f"{os.path.relpath(f, ROOT)}: {name}")
print(n, "undeclared")
