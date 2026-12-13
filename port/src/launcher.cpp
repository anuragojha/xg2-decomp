// Starting from RecompLauncher (https://github.com/elripalda/RecompLauncher, docs/DEVELOPERS.md) and from the
// command line. The launcher's recomplauncher.json (in every release zip, tools/package.py) starts
//   xg2.exe --rom <the player's ROM>
// with RECOMPLAUNCHER_DATA set to the one folder the game should write in (saves, settings, logs, the ROM copy,
// the shader cache); the launcher backs that folder up, moves it and keeps it through updates.
// Started by hand, with neither, nothing changes: the game writes next to xg2.exe and asks for the ROM itself.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>

#include <string>

namespace {
std::string Utf8(const wchar_t* w) {
    if (!w || !*w) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
    if (n <= 1) return {};
    std::string s(n - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w, -1, &s[0], n, nullptr, nullptr);
    return s;
}
}  // namespace

// --rom PATH or --rom=PATH on the command line (UTF-8; the C runtime's argv would lose non-ANSI characters)
std::string Xg2CommandLineRom() {
    int argc = 0;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return {};
    std::string rom;
    for (int i = 1; i < argc; i++) {
        const std::wstring a = argv[i];
        if (a == L"--rom" && i + 1 < argc) {
            rom = Utf8(argv[++i]);
        } else if (a.rfind(L"--rom=", 0) == 0) {
            rom = Utf8(a.c_str() + 6);
        }
    }
    LocalFree(argv);
    return rom;
}

// RECOMPLAUNCHER_DATA (UTF-8), or "" when not started by the launcher
std::string Xg2LauncherDataDir() {
    const wchar_t* d = _wgetenv(L"RECOMPLAUNCHER_DATA");
    return Utf8(d);
}
