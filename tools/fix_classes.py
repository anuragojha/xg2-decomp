"""fix_classes.py: arguments passed as a float where the function takes a number of the same size, or the reverse
(tools/abi64_ast.py "class"; include/common.h PC_PARAM_AS, PC_DECL_AS, PC_ARG_AS).

On the N64 both travel as the same 32 bits (and the 32-bit PC build passes both on the stack): the function reads
the bits. 64-bit conventions pass floats and numbers in different registers. For each such argument position,
from every direct call (port/build64/abi64_calls.json, written by tools/abi64_ast.py):
  - the definition takes what most callers pass: if that is not its own type, the parameter becomes
    PC_PARAM_AS(T, P, name) with PC_PARAM_BITS(T, P, name) first in the body;
  - a file whose calls pass the other type declares that parameter PC_DECL_AS(T, P) and passes PC_ARG_AS(T, P, e).
A file that calls without a prototype is listed (it needs one in the 64-bit build: a float would become a double).
Nothing changes on the N64 (tools/build.py checks). Run tools/abi64_ast.py first, and again after.
usage: py tools/fix_classes.py [--dry]
"""
import collections, json, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from abi64 import close_paren, split_args  # noqa: E402
from mark_p32 import mask  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TYPE = {"f": "f32", "i": "s32"}


def cls(k):
    return "f" if k.startswith("f") else ("i" if k[0] in "ip" else k)


def definition(s, name):
    """(open paren, close paren) of name's definition in s"""
    ms = mask(s)
    for x in re.finditer(r"\b%s\s*\(" % re.escape(name), ms):
        c = close_paren(ms, x.end() - 1)
        if c > 0 and re.match(r"\s*\{", ms[c + 1:]):
            return x.end() - 1, c
    return None


def fix_definition(path, name, positions, dry):
    """positions: {index: P}"""
    s = open(path, encoding="utf-8", newline="").read()
    d = definition(s, name)
    if not d:
        print("no definition:", path, name)
        return 0
    o, c = d
    parts = split_args(mask(s)[o + 1:c])
    bits = []
    for i in sorted(positions, reverse=True):
        a, b = parts[i]
        pm = re.fullmatch(r"(\s*)((?:const\s+)?\w+)\s+(\w+)(\s*)", s[o + 1 + a:o + 1 + b])
        if not pm:
            print("by hand (definition):", os.path.relpath(path, ROOT), name, "arg", i + 1)
            continue
        T, pname, P = pm.group(2), pm.group(3), positions[i]
        s = s[:o + 1 + a] + "%sPC_PARAM_AS(%s, %s, %s)%s" % (pm.group(1), T, P, pname, pm.group(4)) + s[o + 1 + b:]
        bits.insert(0, "PC_PARAM_BITS(%s, %s, %s)" % (T, P, pname))
    if bits:
        o, c = definition(s, name)
        brace = c + 1 + mask(s)[c + 1:].index("{")
        s = s[:brace + 1] + " " + " ".join(bits) + s[brace + 1:]
        if not dry:
            open(path, "w", encoding="utf-8", newline="").write(s)
    return len(bits)


def fix_caller(path, name, positions, dry):
    """positions: {index: P}: the file's declaration(s) and every call of name"""
    s = open(path, encoding="utf-8", newline="").read()
    ms = mask(s)
    edits = []  # (start, end, replacement)
    n_decl = n_call = 0
    types = {}  # index -> the type the file's declaration gives that parameter
    for x in re.finditer(r"\b%s\s*\(" % re.escape(name), ms):
        o = x.end() - 1
        c = close_paren(ms, o)
        if c < 0:
            continue
        before = ms[max(0, x.start() - 60):x.start()]
        after = ms[c + 1:c + 3].lstrip()
        is_decl = re.search(r"(\b(void|s8|u8|s16|u16|s32|u32|f32|f64|int|char|short|extern|static|[A-Z]\w*)|\*)\s*$", before) \
            and not re.search(r"\b(return|else|case)\s*$", before) and (after.startswith(";") or after.startswith(",") or after.startswith("{"))
        parts = split_args(ms[o + 1:c]) if ms[o + 1:c].strip() else []
        if is_decl:
            if after.startswith("{"):
                continue  # the definition itself
            if not parts:
                print("by hand (no prototype):", os.path.relpath(path, ROOT), name)
                continue
            for i, P in positions.items():
                a, b = parts[i]
                text = s[o + 1 + a:o + 1 + b]
                pm = re.fullmatch(r"(\s*)((?:const\s+)?\w+)(\s+\w+)?(\s*)", text)
                if not pm or "PC_DECL_AS" in text:
                    continue
                edits.append((o + 1 + a, o + 1 + b, "%sPC_DECL_AS(%s, %s)%s%s" % (pm.group(1), pm.group(2), P, pm.group(3) or "", pm.group(4))))
                types[i] = pm.group(2)
                n_decl += 1
        else:
            for i, P in positions.items():
                if i >= len(parts):
                    continue
                a, b = parts[i]
                text = s[o + 1 + a:o + 1 + b]
                if "PC_ARG_AS(" in text:
                    continue
                lead = len(text) - len(text.lstrip())
                trail = len(text.rstrip())
                T = types.get(i)
                if not T:
                    print("by hand (call before any declaration):", os.path.relpath(path, ROOT), name)
                    continue
                edits.append((o + 1 + a + lead, o + 1 + a + trail, "PC_ARG_AS(%s, %s, %s)" % (T, P, text.strip())))
                n_call += 1
    for a, b, rep in sorted(edits, reverse=True):
        s = s[:a] + rep + s[b:]
    if edits and not dry:
        open(path, "w", encoding="utf-8", newline="").write(s)
    return n_decl, n_call


def main():
    dry = "--dry" in sys.argv
    d = json.load(open(os.path.join(ROOT, "port", "build64", "abi64_calls.json")))
    defs = d["defs"]
    tab = collections.defaultdict(lambda: collections.defaultdict(list))
    for name, args, here in d["calls"]:
        p = defs.get(name.upper())
        for i, a in enumerate(args):
            if p and i < len(p) and cls(p[i]) in "fi" and cls(a) in "fi":
                tab[(name, i)][cls(a)].append(here)
    def_fix = collections.defaultdict(dict)                       # (file, name) -> {i: P}
    call_fix = collections.defaultdict(lambda: collections.defaultdict(dict))  # file -> name -> {i: P}
    deffile = {}
    for l in open(os.path.join(ROOT, "port", "build64", "abi64_ast.txt")):
        m = re.match(r"\S+?:\d+: class: (func_\w+) arg \d+: passes \w+, takes \w+ \((\S+?):\d+\)", l.strip())
        if m:
            deffile[m.group(1)] = m.group(2)
    for (name, i), v in tab.items():
        dc = cls(defs[name.upper()][i])
        if all(c == dc for c in v):
            continue
        counts = {c: len(l) for c, l in v.items()}
        maj = max(sorted(counts), key=counts.get)
        if maj != dc:
            def_fix[(deffile[name], name)][i] = TYPE[maj]
        for c, sites in v.items():
            if c != maj:
                for here in sites:
                    call_fix[here.rsplit(":", 1)[0]][name][i] = TYPE[maj]
    nd = sum(fix_definition(os.path.join(ROOT, f), n, pos, dry) for (f, n), pos in sorted(def_fix.items()))
    ncd = ncc = 0
    for f in sorted(call_fix):
        for name, pos in sorted(call_fix[f].items()):
            a, b = fix_caller(os.path.join(ROOT, f), name, pos, dry)
            ncd += a
            ncc += b
            print("%s %s: %d declaration params, %d call args" % (f, name, a, b))
    print("fix_classes: %d definition params, %d declaration params, %d call args%s" % (nd, ncd, ncc, " (dry run)" if dry else ""))


if __name__ == "__main__":
    main()
