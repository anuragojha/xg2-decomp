"""package.py: build the release files players download (docs/PLAN.md, release plan).

  py tools/package.py [--build DIR] [--out DIR] [--rom FILE]        on Windows: the Windows zip
  python3 tools/package.py [--build DIR] [--out DIR] [--rom FILE]   on Linux: the Linux tarball
  py tools/package.py --linux                                       from Windows: the Linux tarball, made in WSL

Windows: takes the built port (default port/build64/Release) and writes
builds/release/SkylineDrop-v<version>-Windows-x64.zip. Linux: takes port/build-linux and writes
builds/release/SkylineDrop-v<version>-Linux-x64.tar.xz and, from the same files, ...-Linux-x64.AppImage
(--no-appimage leaves that out). (The names are RecompLauncher's, `<Name>-vX.Y.Z-<System>-<arch>`; the version
is port/src/version.h's.) Each holds one folder with:

  xg2.exe, xg2.pdb      Windows: the game; the .pdb lets crash logs name the function that crashed
  xg2                   Linux: the game, exactly the file the build made and the tests ran (its debug
                        information is beside the build as xg2.debug, not in the release)
  assets/               the renderer's shaders and shader list
  README.txt            for players: bring your own ROM, where saves and logs go, how to report a bug
  CHANGELOG.md          what changed in each version (the repo's CHANGELOG.md)

Beside the release files it writes SkylineDrop-v<version>-release-notes.md: this version's section of CHANGELOG.md,
for the GitHub release's description (RecompLauncher installs and updates from GitHub releases). It stops if
CHANGELOG.md has no section for the version.
  recomplauncher.json   how RecompLauncher sets the game up and starts it (port/recomplauncher.json)
  THIRD_PARTY.txt       the licences of the libraries built into the program
  LICENSE               our own licence (MIT)

Nothing of a player's own setup goes in (settings, saves, the ROM copy, logs, shader cache, imgui.ini).

The AppImage is that same folder with three files of its own on top (port/appimage: AppRun, the start script;
xg2.desktop; xg2.png, our own icon from tools/make_icon.py), packed by appimagetool behind the AppImage
project's runtime. RecompLauncher unpacks it and starts AppRun from a plain folder, where the game behaves as
from the tarball; started as a file, AppRun gives the game ~/.local/share/xg2 to write in (the image is
read-only). After it is written, it is unpacked again and every file compared with what went in.

Before anything is written, every file going in is scanned against the ROM (baserom.us.z64, or --rom) and the
decompressed code and assets in extracted/: any run of 32 or more bytes that also appears there (as stored, or with
16- or 32-bit byte swapping) fails the build, so no game data ships by accident. Runs of repeated or few distinct
bytes (padding, zero tables) are not counted.

Linux only, also before anything is written:
  - every library on the program's link line must have its licence in THIRD_PARTY.txt (LINUX_LIBS below);
  - the program may need only the system libraries in LINUX_NEEDED, no newer glibc than
    port/recomplauncher.json promises players (system.linux.glibc), and no newer C++ runtime than a system
    with that glibc has (LINUX_GLIBCXX). The build is made on Ubuntu 22.04 for that (port/build_linux.sh).
"""
import argparse, io, json, os, re, struct, subprocess, sys, tarfile, time, zipfile

LINUX = sys.platform.startswith("linux")
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAME = "SkylineDrop"
W = 16            # ROM windows of 16 bytes every 16 bytes: any common run of 31+ bytes hits one
MIN_RUN = 32      # a common run this long fails the scan
MIN_DISTINCT = 6  # windows with fewer distinct byte values are padding / tables of small numbers, not counted
# runs that are not game data, by their bytes (hex, without the zero bytes around them), each with the reason:
# constants written in our own C source, which a compiler gathers into a table as the N64's compiler did, and
# strings any program has
ALLOWED = {
    "46b6133f46b6133f46b613bf000000000000803f0000000046b6133f46b613bf46b613bf":
        "unit vectors (0, 1, 0.577) in port/drafts/80127918.c's local tables",
    "ef000000f30000000b0100000f0100001301000017010000fb000000ff00000003010000070100001b0100001f010000f7":
        "the 13 text numbers of the switch in src/overlay_1/800CB62C.c (clang makes the switch a table; Linux)",
    "803f000040400000803f0000803f0000803f0000803f000040400000c0400000704100002041":
        "the local table of 10 floats (1, 3, 1, 1, 1, 1, 3, 6, 15, 10) in port/drafts/8010D09C.c (Linux)",
    "30313233343536373839414243444546":
        "\"0123456789ABCDEF\": OpenSSL's hex digits (libcrypto, in libzip; Linux), as in the N64's printf",
}

# The libraries built into the program (port/CMakeLists.txt, libultraship's cmake/dependencies, vcpkg's static
# triplets). libultraship's own fetched sources are in the build tree's _deps: the Linux build takes most of them
# from the Windows tree when there is one (port/build_linux.sh), so each is looked for in both.
DEPS = [os.path.join(ROOT, "port", "build-linux", "_deps"), os.path.join(ROOT, "port", "build64", "_deps")]
if LINUX:
    VCPKG = os.path.join(os.environ.get("VCPKG_ROOT") or os.path.expanduser("~/vcpkg"), "installed", "x64-linux", "share")
else:
    DEPS.reverse()
    VCPKG = os.path.join(ROOT, "port", "vcpkg", "installed", "x64-windows-static", "share")


def dep(*parts):
    """a file of one of libultraship's fetched sources, in whichever build tree has it"""
    for d in DEPS:
        if os.path.exists(os.path.join(d, *parts)):
            return os.path.join(d, *parts)
    return os.path.join(DEPS[0], *parts)


# Linux: each static library on the link line (port/build-linux/build.ninja) and the vcpkg package it comes from.
# A library that is not here stops the package: add it, with its licence, before it ships.
# alsa-lib and FriBidi (both LGPL) are not here on purpose: the build leaves them to the player's system, where SDL
# loads them when they are there (port/vcpkg-overlay), so one of them on the link line stops the package.
LINUX_LIBS = {"SDL3": "sdl3", "spdlog": "spdlog", "fmt": "fmt", "tinyxml2": "tinyxml2", "zip": "libzip", "z": "zlib",
              "bz2": "bzip2", "crypto": "openssl", "uring": "liburing"}
# Linux: the system libraries the program may ask for at start (the C and C++ runtimes, and OpenGL). Everything
# else (X11, Wayland, PipeWire, PulseAudio, ALSA, the graphics driver) SDL loads by itself when it is there.
LINUX_NEEDED = {"libc.so.6", "libm.so.6", "libdl.so.2", "libpthread.so.0", "librt.so.1", "ld-linux-x86-64.so.2",
                "libstdc++.so.6", "libgcc_s.so.1", "libGL.so.1"}
# Linux: the newest C++ runtime the program may ask for: the one Ubuntu 22.04 has (GCC 12's libstdc++), which every
# system with the glibc the launcher file promises has too
LINUX_GLIBCXX = "3.4.30"
LINUX_NOTE = """\
Everything listed here is built into the program. liburing is used under its MIT licence. The libraries of
your own system that the program uses when they are there (X11, Wayland, PipeWire, PulseAudio, ALSA, FriBidi,
OpenGL) are not part of this download.
"""
# Linux: what the AppImage is made with. Two downloads kept outside the repo (XG2_APPIMAGE, default ~/appimage),
# each used only as the exact file below (SHA-256 as GitHub lists it):
#   tool/appimagetool-x86_64.AppImage   github.com/AppImage/appimagetool, release 1.9.1: packs the folder
#   runtime/runtime-x86_64              github.com/AppImage/type2-runtime, release 20251108: the small program
#                                       at the start of every AppImage, which opens it. It becomes part of our
#                                       file, so its licence goes in the AppImage's THIRD_PARTY.txt
APPIMAGE_DIR = os.environ.get("XG2_APPIMAGE") or os.path.expanduser("~/appimage")
APPIMAGE_TOOL = ("tool/appimagetool-x86_64.AppImage", "ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0")
APPIMAGE_RUNTIME = ("runtime/runtime-x86_64", "2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d")
APPIMAGE_NOTE = """\
==============================================================================
AppImage runtime (the first part of the .AppImage file, which opens it; a program of its own, not part of xg2)
==============================================================================
Unchanged from https://github.com/AppImage/type2-runtime (release 20251108), where its source code is.

"""


def appimage_parts():
    """the AppImage's own files and the two checked downloads: {extras, tool, runtime_path, runtime}"""
    import hashlib
    got = {}
    for key, (rel, sha) in (("tool", APPIMAGE_TOOL), ("runtime", APPIMAGE_RUNTIME)):
        p = os.path.join(APPIMAGE_DIR, rel)
        if not os.path.exists(p):
            sys.exit("package: %s is missing: the AppImage needs it (see APPIMAGE_TOOL / APPIMAGE_RUNTIME in "
                     "tools/package.py for where it comes from), or pass --no-appimage" % p)
        data = open(p, "rb").read()
        if hashlib.sha256(data).hexdigest() != sha:
            sys.exit("package: %s is not the file this script was written for (SHA-256 differs)" % p)
        got[key] = (p, data)
    src = os.path.join(ROOT, "port", "appimage")

    def text(name):  # (a Windows checkout may hold these with CRLF)
        return open(os.path.join(src, name), "rb").read().replace(b"\r\n", b"\n")
    return {"extras": [("AppRun", text("AppRun"), 0o755), ("xg2.desktop", text("xg2.desktop"), 0o644),
                       ("xg2.png", open(os.path.join(src, "xg2.png"), "rb").read(), 0o644)],
            "tool": got["tool"][0], "runtime_path": got["runtime"][0], "runtime": got["runtime"][1]}


def write_appimage(parts, files, out):
    """packs files (the tarball's) and the AppImage's own into out, then unpacks it again and compares"""
    import tempfile
    files = files + parts["extras"]
    with tempfile.TemporaryDirectory() as tmp:  # (a Linux folder: file modes and the icon's link)
        d = os.path.join(tmp, "AppDir")
        for name, data, mode in files:
            p = os.path.join(d, name)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, "wb") as f:
                f.write(data)
            os.chmod(p, mode)
        os.symlink("xg2.png", os.path.join(d, ".DirIcon"))
        made = os.path.join(tmp, "out.AppImage")
        # (--appimage-extract-and-run: the tool is an AppImage itself, and this needs no FUSE;
        # --runtime-file: our checked copy, so nothing is fetched; no AppStream file: we are in no app store)
        r = subprocess.run([parts["tool"], "--appimage-extract-and-run", "--no-appstream", "--runtime-file",
                            parts["runtime_path"], d, made], env=dict(os.environ, ARCH="x86_64"),
                           capture_output=True, text=True, cwd=tmp)
        if r.returncode or not os.path.exists(made):
            sys.exit("package: appimagetool failed:\n" + (r.stdout + r.stderr)[-2000:])
        blob = open(made, "rb").read()
        # the AppImage starts with our checked runtime, byte for byte, except in the places the tool fills in
        # (its sections for a checksum of the image, update information and a signature; we use the first only)
        rt = parts["runtime"]
        shoff, = struct.unpack_from("<Q", rt, 0x28)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", rt, 0x3A)
        secs = [struct.unpack_from("<IIQQQQ", rt, shoff + i * shentsize) for i in range(shnum)]
        names = secs[shstrndx][4]
        fill = [(off, off + size) for name, _, _, _, off, size in secs
                if rt[names + name:rt.index(b"\0", names + name)] in (b".digest_md5", b".upd_info", b".sha256_sig", b".sig_key")]
        odd = [i for i in range(len(rt)) if blob[i] != rt[i] and not any(lo <= i < hi for lo, hi in fill)]
        if len(blob) <= len(rt) or odd:
            sys.exit("package: the AppImage does not start with the checked runtime (first difference at %#x)"
                     % (odd[0] if odd else len(blob)))
        back = os.path.join(tmp, "back")
        r = subprocess.run(["unsquashfs", "-q", "-n", "-o", str(len(parts["runtime"])), "-d", back, made],
                           capture_output=True, text=True)
        if r.returncode:
            sys.exit("package: could not unpack the AppImage again (unsquashfs, squashfs-tools): " + r.stderr[-500:])
        inside = {}
        for dp, _, fs in os.walk(back):
            for f in fs:
                p = os.path.join(dp, f)
                inside[os.path.relpath(p, back)] = None if os.path.islink(p) else (open(p, "rb").read(),
                                                                                  os.stat(p).st_mode & 0o777)
        want = {name: (data, mode) for name, data, mode in files}
        want[".DirIcon"] = None
        if inside != want:
            odd = sorted(set(inside) ^ set(want)) or sorted(n for n in want if inside[n] != want[n])
            sys.exit("package: the AppImage does not hold what went in: " + " ".join(odd[:10]))
        with open(out, "wb") as f:
            f.write(blob)
    os.chmod(out, 0o755)
    print("package: wrote %s (%.1f MB; %d files, the same as went in)" % (out, len(blob) / 1e6, len(want)))


def notices(build):
    """[(library, licence file)] for the program in build"""
    common = [
        ("libultraship", os.path.join(ROOT, "port", "libultraship", "LICENSE")),
        ("Dear ImGui", dep("imgui-src", "LICENSE.txt")),
        ("thread-pool", dep("threadpool-src", "LICENSE.txt")),
        ("prism-processor", dep("prism-src", "LICENSE")),
        ("Monocypher", dep("monocypher-src", "LICENCE.md")),
        ("stb_image", dep("stb", "stb_image.h")),
        # the OGG decoder for the optional soundtracks read from the player's own PC version (port/src/pcmusic.cpp)
        ("stb_vorbis", os.path.join(ROOT, "port", "third_party", "stb", "stb_vorbis.c")),
        ("Roboto (the menus' font)", os.path.join(ROOT, "port", "src", "ui", "Roboto-LICENSE.txt")),
    ]
    # SDL reads controllers through its own copy of HIDAPI (the Switch Online N64 pad, PlayStation pads): the copy
    # of its BSD licence kept in port/third_party (from SDL's src/hidapi/LICENSE-bsd.txt)
    hidapi = [("HIDAPI (inside SDL: controllers)", os.path.join(ROOT, "port", "third_party", "hidapi-LICENSE-bsd.txt"))]
    if not LINUX:
        libs = ["sdl3", "spdlog", "fmt", "nlohmann-json", "tinyxml2", "libzip", "zlib", "bzip2", "glew"]
        return common + [(lib, os.path.join(VCPKG, lib, "copyright")) for lib in libs] + hidapi
    ninja = open(os.path.join(build, "build.ninja"), encoding="utf-8", errors="replace").read()
    linked = sorted(set(re.findall(r"installed/x64-linux/lib/lib([\w+.-]+?)\.a\b", ninja)))
    unknown = [l for l in linked if l not in LINUX_LIBS]
    if unknown:
        sys.exit("package: libraries on the link line with no licence entry (LINUX_LIBS): " + " ".join(unknown))
    libs = ["nlohmann-json"] + [LINUX_LIBS[l] for l in linked]  # (nlohmann-json is headers only: never on the line)
    common.append(("Microsoft GSL", dep("gsl-src", "LICENSE")))
    return common + [(lib, os.path.join(VCPKG, lib, "copyright")) for lib in sorted(libs)] + hidapi


README_HEAD = """SkylineDrop, version {version}{system}

A decompilation and native port of Extreme-G 2 (N64). A fan project, and not the 1999 PC version of
the game. It contains no game data: you need your own Extreme-G 2 ROM (the US cartridge, .z64 / .n64 /
.v64, or a .zip holding one).
"""
README_START_WINDOWS = """
Starting
  Run xg2.exe. The first time, it asks for your ROM: it lists the ROM files it finds in your Downloads,
  Desktop and Documents (pick one with the mouse or a controller), or use Browse to find it elsewhere.
  The ROM is checked and a copy is kept in the rom folder, so this happens only once.
"""
README_START_LINUX = """
Starting
  Unpack this folder somewhere in your home folder and run xg2 from it: double-click it in your file
  manager, or ./xg2 in a terminal. The first time, it asks for your ROM: it lists the ROM files it finds
  in your Downloads, Desktop and Documents (pick one with the mouse or a controller), or use Browse to
  find it elsewhere. The ROM is checked and a copy is kept in the rom folder, so this happens only once.
  The .AppImage download is the same game as one file: make it executable (chmod +x, or Properties in
  your file manager) and run it.

Steam Deck
  In Desktop Mode, unpack this folder and put your ROM in Downloads. Then in Steam choose
  Games > Add a Non-Steam Game to My Library > Browse and pick the xg2 file. After that it starts from
  Gaming Mode like any other game.

What it needs
  A 64-bit Intel or AMD PC with a Linux from 2022 or later (glibc {glibc} or newer: Ubuntu 22.04,
  Linux Mint 21, Fedora 36, Debian 12, SteamOS 3.5) and a graphics driver with OpenGL 3.0 or newer.
  Sound plays through PipeWire, PulseAudio or ALSA, whichever your system has.
"""
README_BODY = """
Controls and options
  A controller works out of the box (Z trigger = gas, A = fire). Press Esc / F1, or the controller's
  View (Back) button, for the options menu: graphics, controls and more. Options marked (original) are
  how the N64 did it.

Music
  The game plays its N64 music. If you own the 1999 PC version of Extreme-G 2 (it is sold on Steam) and
  have it installed, Options > Audio > Music can play its soundtrack instead, or the Extreme-G, XG3 and
  XGRA soundtracks that come with it, or all of them at random (Jukebox). The tracks are read from your
  own install while you play; none of that music is in this download. The game finds a Steam install by
  itself; Browse picks the folder if yours is elsewhere.

Playing at the N64's pace
  Extreme-G 2 was built for 30 fps, but the N64 rarely holds it: races run at roughly 10 to 30 fps,
  often below 20. The PC holds the full 30. A few of the game's rules move a fixed step per update, so
  they would run faster than on a real N64. Where that changes how a race plays, the port keeps the
  N64's pace: energy pools refill at the N64's race speed (an empty bar takes about 4 seconds, as timed
  on original hardware), not twice as fast. If anything else feels off compared with your N64, tell us
  in Discussions.

Files it makes, all next to {exe}
{where}
  xg2.cfg.json   your settings
  saves/         the Controller Pak (save data)
  logs/          xg2.log for this run, xg2-previous.log for the one before

Reporting a bug
  Please report problems at https://github.com/jrnelluc/xg2-decomp/issues and attach
  logs/xg2.log (after a crash, start the game once more and attach logs/xg2-previous.log instead: it
  holds the crash). Questions and feedback: https://github.com/jrnelluc/xg2-decomp/discussions

Licences: THIRD_PARTY.txt lists the libraries this port is built with.
"""


def version():
    t = open(os.path.join(ROOT, "port", "src", "version.h"), encoding="utf-8").read()
    return re.search(r'XG2_VERSION\s+"([^"]+)"', t).group(1)


def changelog(ver):
    """CHANGELOG.md for players (without its note on how the file is kept) and this version's section of it, the
    text for the GitHub release's description: RecompLauncher installs and updates from GitHub releases, so the
    release description is where players see what changed. Stops if the version has no section."""
    t = open(os.path.join(ROOT, "CHANGELOG.md"), encoding="utf-8").read().replace("\r\n", "\n")
    t = re.sub(r"\n<!--.*?-->\n", "\n", t, flags=re.S)
    m = re.search(r"^## \[%s\][^\n]*\n(.*?)(?=^## \[|^\[[^\]]+\]: )" % re.escape(ver), t, flags=re.S | re.M)
    if not m:
        sys.exit("package: CHANGELOG.md has no section for %s: rename \"Unreleased\" to \"[%s] - YYYY-MM-DD\" first"
                 % (ver, ver))
    if "not released yet" in m.group(0).split("\n")[0]:
        print("package: note: CHANGELOG.md's %s section has no release date yet (fine for a test package)" % ver)
    # one line per paragraph and per list item: GitHub's release page (and a launcher showing the text as it
    # is) keeps every line break, so the file's wrapped lines would show as broken ones
    out = []
    for line in m.group(1).strip().split("\n"):
        cont = line.startswith("  ") or not re.match(r"(#|- |\s*$)", line)
        if cont and out and out[-1].strip() and not out[-1].startswith("#"):
            out[-1] += " " + line.strip()
        else:
            out.append(line)
    return t, "\n".join(out) + "\n"


def swaps(b):
    """the ROM as stored and with 16- and 32-bit byte swapping (how its data would look converted for the PC)"""
    n = len(b) & ~3
    b = b[:n]
    s16 = bytearray(n); s16[0::2] = b[1::2]; s16[1::2] = b[0::2]
    s32 = bytearray(n); s32[0::4] = b[3::4]; s32[1::4] = b[2::4]; s32[2::4] = b[1::4]; s32[3::4] = b[0::4]
    return [("as stored", bytes(b)), ("16-bit swapped", bytes(s16)), ("32-bit swapped", bytes(s32))]


def build_index(rom):
    """windows of the ROM and of the decompressed code and assets (extracted/, made by the decomp build: most of the
    ROM is compressed, so its data as the game uses it appears only there)"""
    idx = {}
    blobs = [rom]
    ex = os.path.join(ROOT, "extracted")
    for dp, _, fs in os.walk(ex):
        for f in sorted(fs):
            blobs.append(open(os.path.join(dp, f), "rb").read())
    if len(blobs) == 1:
        print("package: WARNING: no extracted/ (run the decomp build): only the ROM as stored is scanned")
    names = ["ROM"] + [os.path.relpath(os.path.join(dp, f), ROOT) for dp, _, fs in os.walk(ex) for f in sorted(fs)]
    forms = []
    for nm, b in zip(names, blobs):
        forms += [(nm + ", " + how, d) for how, d in swaps(b)]
    for fi, (_, data) in enumerate(forms):
        for o in range(0, len(data) - W + 1, W):
            w = data[o:o + W]
            if len(set(w)) >= MIN_DISTINCT:
                idx.setdefault(w, (fi, o))
    return idx, forms


def scan(data, idx, forms):
    """runs of MIN_RUN+ bytes shared with the ROM: [(file offset, length, form name, ROM offset)]"""
    hits = []
    i, n = 0, len(data) - W + 1
    get = idx.get
    while i < n:
        h = get(data[i:i + W])
        if h is None:
            i += 1
            continue
        fi, ro = h
        rom = forms[fi][1]
        a, b = i, ro
        while a > 0 and b > 0 and data[a - 1] == rom[b - 1]:
            a -= 1; b -= 1
        e, f = i + W, ro + W
        while e < len(data) and f < len(rom) and data[e] == rom[f]:
            e += 1; f += 1
        run = data[a:e]
        if e - a >= MIN_RUN and len(set(run)) >= MIN_DISTINCT and run.strip(b"\0").hex() not in ALLOWED:
            hits.append((a, e - a, forms[fi][0], b))
        i = e
    return hits


def ver_key(v):
    return tuple(int(x) for x in v.split("."))


def linux_program(exe, manifest):
    """checks what the Linux program asks of a player's system; returns the glibc version the release promises"""
    def objdump(flag):
        r = subprocess.run(["objdump", flag, exe], capture_output=True, text=True)
        if r.returncode:
            sys.exit("package: objdump %s failed (binutils is needed): %s" % (flag, r.stderr.strip()[:200]))
        return r.stdout
    head = objdump("-p")
    needed = set(re.findall(r"NEEDED\s+(\S+)", head))
    extra = sorted(needed - LINUX_NEEDED)
    if extra:
        sys.exit("package: the program needs system libraries a player may not have (LINUX_NEEDED): " + " ".join(extra))
    if ".debug_info" in subprocess.run(["objdump", "-h", exe], capture_output=True, text=True).stdout:
        sys.exit("package: the program still holds its debug information (the build moves it to xg2.debug)")
    syms = objdump("-T")
    need = max(re.findall(r"GLIBC_(\d+(?:\.\d+)+)", syms), key=ver_key)
    promised = manifest.get("system", {}).get("linux", {}).get("glibc")
    if not promised or ver_key(need) > ver_key(promised):
        sys.exit("package: the program needs glibc %s, but port/recomplauncher.json promises players %s "
                 "(system.linux.glibc)" % (need, promised))
    cxx = max(re.findall(r"GLIBCXX_(\d+(?:\.\d+)+)", syms) or ["0"], key=ver_key)
    if ver_key(cxx) > ver_key(LINUX_GLIBCXX):
        sys.exit("package: the program needs the C++ runtime GLIBCXX_%s, newer than a system with glibc %s has "
                 "(LINUX_GLIBCXX, %s): build it on the release's build system (port/build_linux.sh)"
                 % (cxx, promised, LINUX_GLIBCXX))
    print("package: needs %s; glibc %s (the launcher file says %s), C++ runtime %s"
          % (" ".join(sorted(needed)), need, promised, cxx))
    return promised


def home_name():
    """the user name in the folder the release is built in (the folder after Users, on Windows or WSL, or after
    home on Linux), or None"""
    m = re.search(r"[\\/](?:Users|home)[\\/]([^\\/]+)[\\/]", os.path.abspath(ROOT), re.I)
    return m.group(1) if m else None


def scrub_home(name, data):
    """xg2.pdb holds the build's object, library and compiler-setting paths, which start in the builder's home
    folder: the name is replaced there by as many x's (the same length, so nothing in the file moves). A debugger
    still finds functions and lines: it looks them up by address, not by these paths. Any path part that is the
    name is replaced, not only one after Users or home: the .pdb keeps its data in 4 KB pages that are not in order
    in the file, so a path can be cut between "C:\\Users" and the rest (12-15, building in xg2-decomp-release-1.0)."""
    pat = re.compile(rb"(?i)(?<=[\\/])" + re.escape(name.encode()) + rb"(?=[\\/])")
    return pat.sub(b"x" * len(name), data)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--build", default=os.path.join(ROOT, "port", "build-linux") if LINUX
                    else os.path.join(ROOT, "port", "build64", "Release"))
    ap.add_argument("--out", default=os.path.join(ROOT, "builds", "release"))
    ap.add_argument("--rom", default=os.path.join(ROOT, "baserom.us.z64"))
    ap.add_argument("--linux", action="store_true", help="on Windows: make the Linux tarball and AppImage, in WSL")
    ap.add_argument("--no-appimage", action="store_true", help="Linux: the tarball only")
    a = ap.parse_args()
    if a.linux and not LINUX:
        # the Linux build and its libraries' licences live in the WSL distribution it is built in
        # (XG2_WSL, default xg2-linux22: Ubuntu 22.04); wsl.exe starts in this folder as Linux sees it
        sys.exit(subprocess.call(["wsl", "-d", os.environ.get("XG2_WSL", "xg2-linux22"), "-u", "root",
                                  "python3", "tools/package.py"] + (["--no-appimage"] if a.no_appimage else []),
                                 cwd=ROOT))

    ver = version()
    log_text, notes_text = changelog(ver)
    manifest_raw = open(os.path.join(ROOT, "port", "recomplauncher.json"), "rb").read()
    files = []  # (name in the release, bytes, Unix mode)
    if LINUX:
        glibc = linux_program(os.path.join(a.build, "xg2"), json.loads(manifest_raw))
        files.append(("xg2", open(os.path.join(a.build, "xg2"), "rb").read(), 0o755))
        readme = (README_HEAD.format(version=ver, system=", Linux") + README_START_LINUX.format(glibc=glibc)
                  + README_BODY.format(exe="xg2", where="(started from the .AppImage file: in ~/.local/share/xg2; "
                                       "from RecompLauncher: in its\nrecompdata folder)"))
        app = None if a.no_appimage else appimage_parts()
    else:
        for f in ("xg2.exe", "xg2.pdb"):
            data = open(os.path.join(a.build, f), "rb").read()
            if f == "xg2.pdb" and home_name():
                data = scrub_home(home_name(), data)
            files.append((f, data, 0o644))
        readme = (README_HEAD.format(version=ver, system="") + README_START_WINDOWS
                  + README_BODY.format(exe="xg2.exe", where="(started from RecompLauncher: in its recompdata "
                                       "folder instead)")).replace("\n", "\r\n")
    adir = os.path.join(a.build, "assets")
    for dp, _, fs in os.walk(adir):
        for f in sorted(fs):
            p = os.path.join(dp, f)
            name = "assets/" + os.path.relpath(p, adir).replace(os.sep, "/")
            if name == "assets/xg2_shaders.txt":
                # the list as the repo has it now: the nightly's smoke test adds the shaders it met to it
                # (tools/port_smoke.py), after the build made its own copy
                p = os.path.join(ROOT, "port", "assets", "xg2_shaders.txt")
            files.append((name, open(p, "rb").read(), 0o644))
    files.append(("README.txt", readme.encode("ascii"), 0o644))
    files.append(("CHANGELOG.md", (log_text if LINUX else log_text.replace("\n", "\r\n")).encode("utf-8"), 0o644))
    # RecompLauncher's file (port/launcher.cpp): at the top of the release, next to the program, in every release
    files.append(("recomplauncher.json", manifest_raw, 0o644))
    notes = ["SkylineDrop: third-party software built into %s and their licences.\n"
             % ("xg2" if LINUX else "xg2.exe")]
    if LINUX:
        notes.append(LINUX_NOTE)
    for lib, p in notices(a.build):
        if not os.path.exists(p):
            sys.exit("package: missing licence file for %s: %s" % (lib, p))
        t = open(p, encoding="utf-8", errors="replace").read()
        if lib.startswith("stb_"):  # the licence is the comment block at the end of the file
            t = t[t.rindex("This software is available under 2 licenses"):].strip().rstrip("*/").strip()
        notes.append("=" * 78 + "\n" + lib + "\n" + "=" * 78 + "\n" + t.strip() + "\n")
    text = "\n".join(notes).replace("\r\n", "\n")
    files.append(("THIRD_PARTY.txt", (text if LINUX else text.replace("\n", "\r\n")).encode("utf-8"), 0o644))
    lic = os.path.join(ROOT, "LICENSE")
    if os.path.exists(lic):
        files.append(("LICENSE", open(lic, "rb").read(), 0o644))
    else:
        sys.exit("package: no LICENSE in the repo")

    scanned = list(files)
    if LINUX and app:  # the AppImage's own files and the runtime at its start
        scanned += app["extras"] + [("the AppImage runtime", app["runtime"], 0)]
    print("package: scanning %d files (%.1f MB) against the ROM ..."
          % (len(scanned), sum(len(d) for _, d, _ in scanned) / 1e6), flush=True)
    idx, forms = build_index(open(a.rom, "rb").read())
    bad = 0
    for name, data, _ in scanned:
        for off, ln, form, ro in scan(data, idx, forms):
            bad += 1
            if bad <= 20:
                print("  %s +%X: %d bytes match the ROM (%s) at %X" % (name, off, ln, form, ro))
    if bad:
        sys.exit("package: FAILED: %d runs of game data found; nothing written" % bad)
    print("package: no game data found")
    # and nothing that names the builder: their home folder's name, anywhere in any file (as a word of its own, so
    # a longer name that starts the same, such as the GitHub account in a link, is not counted)
    who = home_name()
    if who:
        pat = re.compile(rb"(?i)" + re.escape(who.encode()) + rb"(?![A-Za-z0-9_])")
        wide = re.compile(re.escape(who.encode("utf-16-le")), re.I)
        found = [name for name, data, _ in scanned if pat.search(data) or wide.search(data)]
        if found:
            sys.exit("package: FAILED: the builder's user name is in %s; nothing written" % ", ".join(found))
        print("package: no user name found")

    os.makedirs(a.out, exist_ok=True)
    # the GitHub release's description, pasted in when the release is made (not uploaded as a file)
    rn = os.path.join(a.out, "%s-v%s-release-notes.md" % (NAME, ver))
    open(rn, "w", encoding="utf-8", newline="\n").write(notes_text)
    print("package: wrote %s (paste it into the GitHub release's description)" % rn)
    top = "%s-v%s" % (NAME, ver)  # one top folder: unpacks tidily
    if LINUX:
        out = os.path.join(a.out, "%s-v%s-Linux-x64.tar.xz" % (NAME, ver))
        now = int(time.time())
        with tarfile.open(out, "w:xz", format=tarfile.PAX_FORMAT) as t:
            def add(name, data=None, mode=0o755):
                ti = tarfile.TarInfo(name)
                ti.mode, ti.mtime, ti.uname, ti.gname = mode, now, "root", "root"
                if data is None:
                    ti.type = tarfile.DIRTYPE
                    t.addfile(ti)
                else:
                    ti.size = len(data)
                    t.addfile(ti, io.BytesIO(data))
            dirs = {top}
            for name, _, _ in files:
                parts = name.split("/")[:-1]
                dirs.update(top + "/" + "/".join(parts[:i + 1]) for i in range(len(parts)))
            for d in sorted(dirs):
                add(d)
            for name, data, mode in files:
                add(top + "/" + name, data, mode)
        if app:
            print("package: wrote %s (%.1f MB)" % (out, os.path.getsize(out) / 1e6))
            note = (APPIMAGE_NOTE + open(os.path.join(ROOT, "port", "third_party", "appimage-runtime-LICENSE.txt"),
                                         encoding="utf-8").read().replace("\r\n", "\n")).encode("utf-8")
            out = os.path.join(a.out, "%s-v%s-Linux-x64.AppImage" % (NAME, ver))
            write_appimage(app, [(n, d + b"\n" + note if n == "THIRD_PARTY.txt" else d, m) for n, d, m in files], out)
            return
    else:
        out = os.path.join(a.out, "%s-v%s-Windows-x64.zip" % (NAME, ver))
        with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            for name, data, _ in files:
                z.writestr(top + "/" + name, data)
    print("package: wrote %s (%.1f MB)" % (out, os.path.getsize(out) / 1e6))


if __name__ == "__main__":
    main()
