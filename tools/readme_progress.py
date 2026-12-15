"""readme_progress.py: refresh the generated parts of docs/PUBLIC_README.md (the public repo's README).

Rewrites the text between `<!-- badges:start/end -->` (the badge row under the title) and
`<!-- progress:start/end -->` (the decompilation progress table), from tools/build.py count_blocks() (the same numbers build.py prints) and the
port version in port/src/version.h, dated today. Run it before every upload of the README:

  py tools/readme_progress.py          rewrite docs/PUBLIC_README.md
  py tools/readme_progress.py --show   print the generated block only
  --released                           the release badge (release: vX.Y.Z) even before that version's tag exists
"""
import datetime, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import build  # noqa: E402

README = os.path.join(ROOT, "docs", "PUBLIC_README.md")
LABELS = {  # what each code block holds, as players know it
    "code_main": "Main code",
    "overlay_0": "Overlay 0",
    "overlay_1": "Overlay 1 (front end)",
    "overlay_2": "Overlay 2 (races)",
}


def text_w(s):
    """the width of s in Verdana 11px (shields.io's font), near enough for a badge"""
    w = 0.0
    for ch in s:
        w += (3.9 if ch in "il.:;,'| !1" else 4.6 if ch in "frtj-()" else 10.2 if ch in "mwMW%" else
              8.0 if ch.isupper() else 7.0)
    return int(w + 0.5)


def badge(name, label, message, color):
    """a badge in shields.io's flat style, drawn here (docs/badges/NAME.svg) rather than loaded from shields.io: on
    GitHub external images go through its image proxy, which often timed out on them and showed the text instead"""
    lw, mw = text_w(label) + 10, text_w(message) + 10
    w = lw + mw
    esc = lambda s: s.replace("&", "&amp;").replace("<", "&lt;")
    svg = (
        '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="20" role="img" aria-label="%s: %s">'
        '<linearGradient id="s" x2="0" y2="100%%"><stop offset="0" stop-color="#bbb" stop-opacity=".1"/>'
        '<stop offset="1" stop-opacity=".1"/></linearGradient>'
        '<clipPath id="r"><rect width="%d" height="20" rx="3" fill="#fff"/></clipPath>'
        '<g clip-path="url(#r)"><rect width="%d" height="20" fill="#555"/><rect x="%d" width="%d" height="20" fill="#%s"/>'
        '<rect width="%d" height="20" fill="url(#s)"/></g>'
        '<g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,DejaVu Sans,sans-serif" font-size="11">'
        '<text x="%.1f" y="15" fill="#010101" fill-opacity=".3">%s</text><text x="%.1f" y="14">%s</text>'
        '<text x="%.1f" y="15" fill="#010101" fill-opacity=".3">%s</text><text x="%.1f" y="14">%s</text></g></svg>\n'
        % (w, esc(label), esc(message), w, lw, lw, mw, color, w,
           lw / 2, esc(label), lw / 2, esc(label), lw + mw / 2, esc(message), lw + mw / 2, esc(message)))
    os.makedirs(BADGES, exist_ok=True)
    open(os.path.join(BADGES, name + ".svg"), "w", encoding="utf-8", newline="\n").write(svg)
    return "![%s: %s](%sdocs/badges/%s.svg)" % (label, message, IMG, name)


def button(name, text, fill):
    """a button beside the RecompLauncher badge (docs/badges/NAME.svg): drawn here for the same reason as the
    badges. 48 px high, as the RecompLauncher badge"""
    w = int(text_w(text) * 1.6) + 40
    svg = (
        '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="48" role="img" aria-label="%s">'
        '<rect width="%d" height="48" rx="10" fill="#%s"/>'
        '<text x="%.1f" y="30.5" fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,DejaVu Sans,sans-serif"'
        ' font-size="16" font-weight="bold">%s</text></svg>\n' % (w, text, w, fill, w / 2, text))
    os.makedirs(BADGES, exist_ok=True)
    open(os.path.join(BADGES, name + ".svg"), "w", encoding="utf-8", newline="\n").write(svg)


def discord_button():
    button("discord", "Join us on Discord", "5865F2")


def released():
    """whether this version has been released: its tag (vX.Y.Z) exists"""
    import subprocess
    ver = re.search(r'XG2_VERSION\s+"([^"]+)"',
                    open(os.path.join(ROOT, "port", "src", "version.h"), encoding="utf-8").read()).group(1)
    git = os.environ.get("GIT") or (r"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions"
                                    r"\Microsoft\TeamFoundation\Team Explorer\Git\cmd\git.exe")  # (as tools/nightly.py)
    if not os.path.exists(git):
        git = "git"
    try:
        out = subprocess.run([git, "tag", "--list", "v" + ver], cwd=ROOT, capture_output=True, text=True).stdout
    except OSError:
        out = ""
    return ver, out.strip() == "v" + ver


def color(p):
    return "2ea44f" if p >= 90 else "97ca00" if p >= 75 else "dfb317" if p >= 50 else "fe7d37"


BARS = os.path.join(ROOT, "docs", "progress")  # the table's bar images; the README sits at the public repo's root
BADGES = os.path.join(ROOT, "docs", "badges")   # the badge row's images
# the images by their full address in the public repo, not a path inside it: RecompLauncher shows the README too
# and can't follow a relative path (it showed the badges' text). GitHub serves these as images (image/svg+xml).
IMG = "https://raw.githubusercontent.com/jrnelluc/xg2-decomp/main/"
BAR_W, BAR_H = 240, 22


def bar_svg(p, text):
    """a progress bar image, the same size for every cell: grey track, filled to p% in the progress colour, the
    text centred on it (shields.io's look; its badges size themselves to their text, so they don't line up)"""
    fill = max(0.0, min(1.0, p / 100.0)) * BAR_W
    t = text.replace("&", "&amp;").replace("<", "&lt;")
    return (
        '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" role="img" aria-label="%s">'
        '<clipPath id="r"><rect width="%d" height="%d" rx="4"/></clipPath><g clip-path="url(#r)">'
        '<rect width="%d" height="%d" fill="#555"/><rect width="%.1f" height="%d" fill="#%s"/></g>'
        '<g fill="#fff" text-anchor="middle" font-family="Verdana,DejaVu Sans,sans-serif" font-size="11">'
        '<text x="%d" y="15.5" fill="#010101" fill-opacity=".3">%s</text><text x="%d" y="14.5">%s</text></g></svg>\n'
        % (BAR_W, BAR_H, t, BAR_W, BAR_H, BAR_W, BAR_H, fill, BAR_H, color(p), BAR_W // 2, t, BAR_W // 2, t))


def cell(name, done, total, kb=False):
    """a table cell: an equal-width bar image (docs/progress/NAME.svg, written here) showing the percentage and
    the count (bytes shown as KB)"""
    p = pct(done, total)
    if kb:
        done, total = done // 1024, total // 1024
    text = "%.1f%%  ·  %s / %s%s" % (p, f"{done:,}", f"{total:,}", " KB" if kb else "")
    os.makedirs(BARS, exist_ok=True)
    open(os.path.join(BARS, name + ".svg"), "w", encoding="utf-8", newline="\n").write(bar_svg(p, text))
    return "![%s](%sdocs/progress/%s.svg)" % (text.replace("  ·  ", ": "), IMG, name)


def pct(a, b):
    return 100.0 * a / b


def generate():
    blocks = build.count_blocks()
    done, total, db, tb = build.count_funcs()
    pf, pb = pct(done, total), pct(db, tb)
    # the version once it is out (its tag vX.Y.Z exists); before that "in development" (the test builds already
    # carry the coming version's number)
    ver, out = released()
    out = out or "--released" in sys.argv  # (the README written for release day, before the tag is made)
    discord_button()  # (docs/badges/kofi.svg beside it is Ko-fi's own "Buy me a coffee" button,
    # kofi2.png from ko-fi.com, inside an SVG 48 px high: Quiver Launcher ignores <img height> and showed the PNG at
    # its full 580x146; kept as a file, not made here)
    badges = " ".join([badge("functions", "functions decompiled", "%.1f%%" % pf, color(pf)),
                       badge("code", "code decompiled", "%.1f%%" % pb, color(pb)),
                       badge("port", "release", "v" + ver, "2ea44f") if out else
                       badge("port", "port", "in development", "fe7d37"),
                       badge("platform", "platforms", "Windows | Linux | Steam Deck", "0078d6")])
    lines = [
        "## Decompilation progress",
        "",
        "| | Functions matched | Code matched (by size) |",
        "| --- | --- | --- |",
        "| **Whole game** | %s | %s |" % (cell("game_functions", done, total), cell("game_code", db, tb, kb=True)),
    ]
    for name, d, t, b, s in blocks:
        lines.append("| %s | %s | %s |" % (LABELS.get(name, name), cell(name + "_functions", d, t),
                                          cell(name + "_code", b, s, kb=True)))
    lines += [
        "",
        "*Matched* means the C compiles, with the game's original compiler, to exactly the bytes in the "
        "cartridge. The functions still to match are mostly the largest ones, so the code-size figure trails the "
        "function count. Until a function is matched, the port runs a working C draft of it. "
        "Libraries (the N64 SDK) are not counted. *Updated %s.*" % datetime.date.today().strftime("%d %B %Y").lstrip("0"),
    ]
    return {"badges": badges, "progress": "\n".join(lines)}


def main():
    blocks = generate()
    if "--show" in sys.argv:  # (the bar images in docs/progress/ are still rewritten)
        print("\n\n".join(blocks.values()))
        return
    text = open(README, encoding="utf-8").read()
    for name, block in blocks.items():  # <!-- badges:start --> ... <!-- badges:end -->, same for progress
        text, n = re.subn(r"(<!-- %s:start -->\n)(?:.*?\n)?(<!-- %s:end -->)" % (name, name),
                          lambda m: m.group(1) + block + "\n" + m.group(2), text, flags=re.S)
        if n != 1:
            sys.exit("readme_progress.py: %s markers not found in docs/PUBLIC_README.md" % name)
    open(README, "w", encoding="utf-8", newline="\n").write(text)
    print("docs/PUBLIC_README.md: badges and progress refreshed")


if __name__ == "__main__":
    main()
