#!/usr/bin/env python3
"""decomp.me test loop.
usage: dme.py ADDR file.c [--ctx ctx.h] [--diff]
Creates (or reuses, cached in build/dme_slugs.json) a scratch for func_ADDR with
target asm from tools/mksym.py, compiles file.c and prints the score.
--diff prints differing asm rows.  --asm FILE overrides target asm.
"""
import json, os, sys, urllib.request, argparse
sys.path.insert(0, os.path.dirname(__file__))
import mksym

API = "https://decomp.me/api"
COMPILER, FLAGS = "gcc2.8.1sn", "-O2 -ffast-math"
CACHE = "build/dme_slugs.json"


import time
_last = [0.0]
GAP = 4.0  # seconds between requests (Cloudflare rate limit)


def post(url, data):
    body = json.dumps(data).encode()
    for attempt in range(8):
        dt = time.time() - _last[0]
        if dt < GAP:
            time.sleep(GAP - dt)
        _last[0] = time.time()
        req = urllib.request.Request(url, body, {
            "Content-Type": "application/json", "User-Agent": "xg2-decomp-tool"})
        try:
            with urllib.request.urlopen(req, timeout=120) as r:
                return json.loads(r.read())
        except urllib.error.HTTPError as e:
            if e.code in (403, 429, 502, 503, 504):
                w = 30 * (attempt + 1)
                print(f"[http {e.code}, waiting {w}s]", file=sys.stderr)
                time.sleep(w)
                continue
            raise
    raise RuntimeError("rate limited too long")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("addr", help="hex addr, or 'all' to run every build/try/*.c")
    ap.add_argument("src", nargs="?")
    ap.add_argument("--ctx", default=None); ap.add_argument("--diff", action="store_true")
    ap.add_argument("--asm", default=None); ap.add_argument("--new", action="store_true")
    a = ap.parse_args()
    if a.addr == "all":
        import glob
        for f in sorted(glob.glob(a.src or "build/try/*.c")):
            b = argparse.Namespace(**vars(a)); b.addr = os.path.basename(f)[:8]; b.src = f
            sys.stdout.write(b.addr + " "); sys.stdout.flush()
            try:
                run(b)
            except Exception as e:
                print("ERR", e)
        return
    run(a)


def run(a):
    addr = int(a.addr, 16); name = f"func_{addr:08X}"
    src = open(a.src).read()
    ctx = open(a.ctx).read() if a.ctx else ""
    os.makedirs("build", exist_ok=True)
    cache = json.load(open(CACHE)) if os.path.exists(CACHE) else {}
    slug = None if a.new else cache.get(name)
    if not slug:
        asm = open(a.asm).read() if a.asm else mksym.conv(addr)[0]
        r = post(f"{API}/scratch", {"platform": "n64", "compiler": COMPILER,
                 "compiler_flags": FLAGS, "target_asm": asm, "context": ctx,
                 "source_code": src, "diff_label": name, "name": name})
        slug = r["slug"]; cache[name] = slug
        json.dump(cache, open(CACHE, "w"), indent=1)
    r = post(f"{API}/scratch/{slug}/compile", {"compiler": COMPILER,
             "compiler_flags": FLAGS, "source_code": src, "context": ctx})
    d = r.get("diff_output") or {}
    if not r.get("success", True) or not d:
        print(slug, "COMPILE ERROR"); print(r.get("compiler_output", "")[:3000]); return
    print(slug, "score", d.get("current_score"), "/", d.get("max_score"))
    if a.diff:
        for row in d.get("rows", []):
            b = row.get("base") or {}; c = row.get("current") or {}
            bt = "".join(x["text"] for x in b.get("text", [])) if b else ""
            ct = "".join(x["text"] for x in c.get("text", [])) if c else ""
            mark = " " if bt == ct else "|"
            print(f"{bt:<50.50} {mark} {ct}")


if __name__ == "__main__":
    main()
