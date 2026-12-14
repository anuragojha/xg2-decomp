// port/src/crash.cpp: print the call stack (function names from the PDB) when the PC build crashes, so a
// crash in game code points straight at the decompiled function. Installed first thing in main().
#include <windows.h>
#include <dbghelp.h>

#include <dxgi.h>

#include <io.h>
#include <share.h>

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <exception>
#include <string>

#include "version.h"
#include "p32.h"

#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "advapi32.lib")

// game globals worth seeing in a crash report (the game's memory allocator state)
extern "C" int D_80090CF8, D_80090D00, D_80090D04, D_80090D08, D_80090D0C, D_80192880;

extern "C" unsigned int D_80092CB8;                   // task count
extern "C" struct { void* P32 desc; unsigned flags; int count; } D_80182348[];  // task list (func_800625C0)
extern "C" unsigned int xg2_pc_to_n64(const void* p);
extern "C" const char* xg2_low_note(void);  // port/src/lowmem.cpp
extern "C" void* g_xg2_last_cmd;       // libultraship interpreter (port/patches/libultraship.patch)
extern "C" void xg2_print_gfx_stack(void);
extern "C" unsigned short D_80092B78;  // handle of the loaded text
extern "C" unsigned int D_80092B74;    // language code

// the attract-mode caption table (func_8010AAC8 builds it, func_8010ACFC draws it): a crash there read a string
// pointer of 0x0000000F (12-07); list the table so the next report shows which entry was bad
extern "C" int D_80168FB0, D_80092B84, D_80091E74;
extern "C" unsigned short* P32* P32 D_80168FAC;

// a source file as a crash report names it: inside the project, the path from the project folder
// (port\src\romdata.cpp), so a player's log does not show the folder the release was built in (it held the
// builder's Windows user name, issue #4). Elsewhere (the C++ library, Windows' own builds) a user folder's name is
// left out too.
static const char* XG2SourceName(const char* f) {
    // everything of ours is under <project>\port\ (our code, libultraship, vcpkg's packages): from there on
    const char* port = nullptr;
    for (const char* p = f; *p; p++)
        if ((*p == '\\' || *p == '/') && _strnicmp(p + 1, "port", 4) == 0 && (p[5] == '\\' || p[5] == '/')) {
            port = p + 1;
            break;
        }
    if (port) return port;
    static thread_local char buf[512];
    const char* u = nullptr;
    for (const char* p = f; *p; p++)
        if ((*p == '\\' || *p == '/') && _strnicmp(p + 1, "Users", 5) == 0 && (p[6] == '\\' || p[6] == '/')) u = p + 7;
    if (!u) return f;
    const char* rest = u;
    while (*rest && *rest != '\\' && *rest != '/') rest++;
    std::snprintf(buf, sizeof buf, "%.*s...%s", (int)(u - f), f, rest);
    return buf;
}

static void XG2DumpCaptions() {
    __try {
        if (!D_80168FAC || D_80168FB0 <= 0 || D_80168FB0 > 400) return;
        std::fprintf(stderr, "[xg2] captions: mode %d timer %d count %d table %p\n", D_80092B84, D_80091E74,
                     D_80168FB0, (void*)D_80168FAC);
        for (int k = -2; k < D_80168FB0 + 2; k++) {
            unsigned short* s = D_80168FAC[k];
            char buf[28] = {0};
            if ((unsigned)(size_t)s >= 0x10000)
                for (int j = 0; j < 24 && s[j]; j++) buf[j] = s[j] >= 32 && s[j] < 127 ? (char)s[j] : '?';
            std::fprintf(stderr, "    [%d] %p \"%s\"\n", k, (void*)s, buf);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        std::fprintf(stderr, "    (caption table unreadable)\n");
    }
}

static LONG WINAPI XG2CrashFilter(EXCEPTION_POINTERS* ep) {
    std::fprintf(stderr, "[xg2] heap: next %08X  pool %08X size %08X  pool2 %08X size %08X  last header %08X\n",
                 D_80090CF8, D_80090D00, D_80090D04, D_80090D08, D_80090D0C, D_80192880);
    std::fprintf(stderr, "[xg2] text handle %u language %08X\n", D_80092B78, D_80092B74);
    XG2DumpCaptions();
    if (g_xg2_last_cmd) {  // display-list command being drawn, with the 16 before it, and the calls leading there
        const unsigned* c = (const unsigned*)g_xg2_last_cmd;
        std::fprintf(stderr, "[xg2] last gfx command at %p (N64 %08X):\n", (void*)c, xg2_pc_to_n64(c));
        for (int i = -16; i <= 0; i++) std::fprintf(stderr, "    %08X %08X\n", c[i * 2], c[i * 2 + 1]);
        xg2_print_gfx_stack();
    }
    for (unsigned i = 0; i < D_80092CB8 && i < 32; i++) {
        void* P32* d = (void* P32*)D_80182348[i].desc;
        std::fprintf(stderr, "[xg2] task %u: desc N64 %08X flags %X  callbacks %p %p %p %p\n", i,
                     xg2_pc_to_n64(d), D_80182348[i].flags, d ? d[0] : 0, d ? d[1] : 0, d ? d[2] : 0, d ? d[3] : 0);
    }
    HANDLE proc = GetCurrentProcess();
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
    SymInitialize(proc, nullptr, TRUE);
    std::fprintf(stderr, "\n[xg2] CRASH: exception 0x%08lX at %p\n", ep->ExceptionRecord->ExceptionCode,
                 ep->ExceptionRecord->ExceptionAddress);
    if (ep->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2) {
        std::fprintf(stderr, "[xg2] %s address %p\n", ep->ExceptionRecord->ExceptionInformation[0] ? "writing" : "reading",
                     (void*)ep->ExceptionRecord->ExceptionInformation[1]);
    }
    CONTEXT ctx = *ep->ContextRecord;
    STACKFRAME64 frame = {};
    const DWORD machine = IMAGE_FILE_MACHINE_AMD64;
    frame.AddrPC.Offset = ctx.Rip;
    frame.AddrFrame.Offset = ctx.Rbp;
    frame.AddrStack.Offset = ctx.Rsp;
    frame.AddrPC.Mode = frame.AddrFrame.Mode = frame.AddrStack.Mode = AddrModeFlat;
    char buf[sizeof(SYMBOL_INFO) + 256];
    for (int i = 0; i < 40; i++) {
        if (!StackWalk64(machine, proc, GetCurrentThread(), &frame, &ctx, nullptr,
                         SymFunctionTableAccess64, SymGetModuleBase64, nullptr) ||
            frame.AddrPC.Offset == 0) {
            break;
        }
        auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 255;
        DWORD64 disp = 0;
        IMAGEHLP_LINE64 line = {sizeof(line)};
        DWORD ldisp = 0;
        const char* name = SymFromAddr(proc, frame.AddrPC.Offset, &disp, sym) ? sym->Name : "?";
        if (SymGetLineFromAddr64(proc, frame.AddrPC.Offset, &ldisp, &line)) {
            std::fprintf(stderr, "  #%02d %s+0x%llx  %s:%lu\n", i, name, (unsigned long long)disp, XG2SourceName(line.FileName),
                         line.LineNumber);
        } else {
            std::fprintf(stderr, "  #%02d %s+0x%llx\n", i, name, (unsigned long long)disp);
        }
    }
    std::fflush(stderr);
    return EXCEPTION_EXECUTE_HANDLER;
}

// the crash report, for a thread that runs its own top-level handler (test mode's fixed stacks, port/src/ultra.cpp)
extern "C" LONG xg2_crash_filter(EXCEPTION_POINTERS* ep) {
    return XG2CrashFilter(ep);
}

// the call stack from a thread context, to the error log (testmode.cpp's XG2_HWWATCH)
extern "C" LONG xg2_crash_stack(CONTEXT* ctx, int frames) {
    HANDLE proc = GetCurrentProcess();
    static bool init = false;
    if (!init) {
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
        SymInitialize(proc, nullptr, TRUE);
        init = true;
    }
    STACKFRAME64 frame = {};
    const DWORD machine = IMAGE_FILE_MACHINE_AMD64;
    frame.AddrPC.Offset = ctx->Rip;
    frame.AddrFrame.Offset = ctx->Rbp;
    frame.AddrStack.Offset = ctx->Rsp;
    frame.AddrPC.Mode = frame.AddrFrame.Mode = frame.AddrStack.Mode = AddrModeFlat;
    char buf[sizeof(SYMBOL_INFO) + 256];
    for (int i = 0; i < frames; i++) {
        if (!StackWalk64(machine, proc, GetCurrentThread(), &frame, ctx, nullptr, SymFunctionTableAccess64,
                         SymGetModuleBase64, nullptr) ||
            frame.AddrPC.Offset == 0) {
            break;
        }
        auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 255;
        DWORD64 disp = 0;
        IMAGEHLP_LINE64 line = {sizeof(line)};
        DWORD ldisp = 0;
        const char* name = SymFromAddr(proc, frame.AddrPC.Offset, &disp, sym) ? sym->Name : "?";
        if (SymGetLineFromAddr64(proc, frame.AddrPC.Offset, &ldisp, &line))
            std::fprintf(stderr, "  #%02d %s+0x%llx  %s:%lu\n", i, name, (unsigned long long)disp, XG2SourceName(line.FileName),
                         line.LineNumber);
        else
            std::fprintf(stderr, "  #%02d %s+0x%llx\n", i, name, (unsigned long long)disp);
    }
    std::fflush(stderr);
    return 0;
}

// name of the function containing a code address (for diagnostics), or "?"
extern "C" const char* xg2_symbol(void* addr) {
    static bool init = false;
    static char buf[sizeof(SYMBOL_INFO) + 256];
    HANDLE proc = GetCurrentProcess();
    if (!init) {
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
        SymInitialize(proc, nullptr, TRUE);
        init = true;
    }
    auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    DWORD64 disp = 0;
    return SymFromAddr(proc, (DWORD64)(uintptr_t)addr, &disp, sym) ? sym->Name : "?";
}

// abort() (an uncaught C++ exception, a failed check in the C++ library) skips the exception filter: print its
// call stack too
static void XG2PrintStack(const char* why) {
    std::fprintf(stderr, "\n[xg2] CRASH: %s\n", why);
    HANDLE proc = GetCurrentProcess();
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
    SymInitialize(proc, nullptr, TRUE);
    void* frames[48];
    USHORT n = CaptureStackBackTrace(1, 48, frames, nullptr);
    char buf[sizeof(SYMBOL_INFO) + 256];
    for (USHORT i = 0; i < n; i++) {
        auto* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 255;
        DWORD64 disp = 0;
        IMAGEHLP_LINE64 line = {sizeof(line)};
        DWORD ldisp = 0;
        DWORD64 a = (DWORD64)(uintptr_t)frames[i];
        const char* name = SymFromAddr(proc, a, &disp, sym) ? sym->Name : "?";
        if (SymGetLineFromAddr64(proc, a, &ldisp, &line))
            std::fprintf(stderr, "  #%02d %s+0x%llx  %s:%lu\n", i, name, (unsigned long long)disp, XG2SourceName(line.FileName), line.LineNumber);
        else
            std::fprintf(stderr, "  #%02d %s+0x%llx  (%p)\n", i, name, (unsigned long long)disp, frames[i]);
    }
    std::fflush(stderr);
}
static void XG2OnAbort(int) {
    XG2PrintStack("abort (signal)");
}
static void XG2OnTerminate() {
    const char* what = "std::terminate (an uncaught C++ exception)";
    char buf[512];
    if (auto e = std::current_exception()) {
        try {
            std::rethrow_exception(e);
        } catch (const std::exception& ex) {
            std::snprintf(buf, sizeof buf, "uncaught C++ exception: %s", ex.what());
            what = buf;
        } catch (...) {
        }
    }
    XG2PrintStack(what);
    std::_Exit(3);
}

// start a fresh copy of the game (same exe, folder and command line); the caller then closes this one
extern "C" int xg2_start_new_instance(void) {
    wchar_t exe[MAX_PATH], dir[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, exe, MAX_PATH) || !GetCurrentDirectoryW(MAX_PATH, dir)) return 0;
    std::wstring cmd = GetCommandLineW();  // CreateProcessW may write to it: a copy
    STARTUPINFOW si = {sizeof(si)};
    PROCESS_INFORMATION pi = {};
    if (!CreateProcessW(exe, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, dir, &si, &pi)) return 0;
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return 1;
}

// the window's thread, for the freeze report (port/src/ultra.cpp): a handle another thread can pause and read
extern "C" void* xg2_main_thread;  // port/src/main.cpp
extern "C" void xg2_note_main_thread(void) {
    HANDLE self = nullptr;
    if (DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &self,
                        THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, 0)) {
        xg2_main_thread = self;
    }
}

extern "C" void xg2_install_crash_handler(void) {
    SetUnhandledExceptionFilter(XG2CrashFilter);
    std::signal(SIGABRT, XG2OnAbort);
    std::set_terminate(XG2OnTerminate);
}

// The log players attach to bug reports: everything the port prints (system info, its [xg2] lines, a crash's
// call stack) goes to logs/xg2.log. libultraship's own warnings are in logs/libultraship.txt. The run before is kept as
// logs/xg2-previous.log. Started with stderr already going to a file or pipe (development), it stays there.
extern "C" void xg2_open_log(const char* logDir) {
    HANDLE h = GetStdHandle(STD_ERROR_HANDLE);
    DWORD type = (h && h != INVALID_HANDLE_VALUE) ? GetFileType(h) : FILE_TYPE_UNKNOWN;
    if (type == FILE_TYPE_DISK || type == FILE_TYPE_PIPE) return;
    std::string dir = logDir;
    CreateDirectoryA(dir.c_str(), nullptr);
    std::string log = dir + "\\xg2.log", prev = dir + "\\xg2-previous.log";
    MoveFileExA(log.c_str(), prev.c_str(), MOVEFILE_REPLACE_EXISTING);
    // opened shared, so the log can be read while the game runs (freopen_s would lock it)
    FILE* f = _fsopen(log.c_str(), "w", _SH_DENYNO);
    if (!f) return;
    if (_fileno(stderr) < 0) {  // no console at all: give stderr a descriptor to replace
        FILE* nul = nullptr;
        freopen_s(&nul, "NUL", "w", stderr);
    }
    if (_dup2(_fileno(f), _fileno(stderr)) == 0) {
        SetStdHandle(STD_ERROR_HANDLE, (HANDLE)_get_osfhandle(_fileno(stderr)));
        setvbuf(stderr, nullptr, _IONBF, 0);  // unbuffered: a crash loses nothing
    }
    fclose(f);  // stderr keeps its own copy of the handle
}

// The system, for bug reports: port version, Windows, CPU, memory, graphics adapters and their drivers.
extern "C" void xg2_log_system_info(void) {
    std::fprintf(stderr, "[xg2] " XG2_NAME " %s (built %s)\n", XG2_VERSION, __DATE__);
    typedef LONG(WINAPI * RtlGetVersionFn)(OSVERSIONINFOW*);
    OSVERSIONINFOW ov = {sizeof(ov)};
    if (auto fn = (RtlGetVersionFn)GetProcAddress(GetModuleHandleA("ntdll.dll"), "RtlGetVersion")) fn(&ov);
    std::fprintf(stderr, "[xg2] Windows %lu.%lu build %lu\n", ov.dwMajorVersion, ov.dwMinorVersion, ov.dwBuildNumber);
    char cpu[128] = "?";
    DWORD len = sizeof(cpu);
    RegGetValueA(HKEY_LOCAL_MACHINE, "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", "ProcessorNameString",
                 RRF_RT_REG_SZ, nullptr, cpu, &len);
    for (size_t n = std::strlen(cpu); n > 0 && cpu[n - 1] == ' '; n--) cpu[n - 1] = 0;
    SYSTEM_INFO si;
    GetNativeSystemInfo(&si);
    MEMORYSTATUSEX ms = {sizeof(ms)};
    GlobalMemoryStatusEx(&ms);
    std::fprintf(stderr, "[xg2] CPU %s, %lu threads; %llu MB RAM\n", cpu, si.dwNumberOfProcessors,
                 (unsigned long long)(ms.ullTotalPhys >> 20));
    std::fputs(xg2_low_note(), stderr);  // the address ranges start-up couldn't have where planned (lowmem.cpp)
    IDXGIFactory1* fac = nullptr;
    if (SUCCEEDED(CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void**)&fac))) {
        IDXGIAdapter1* ad = nullptr;
        std::string seen;
        for (UINT i = 0; fac->EnumAdapters1(i, &ad) != DXGI_ERROR_NOT_FOUND; i++) {
            DXGI_ADAPTER_DESC1 d;
            ad->GetDesc1(&d);
            LARGE_INTEGER umd = {};
            ad->CheckInterfaceSupport(__uuidof(IDXGIDevice), &umd);
            char name[128], line[320];
            WideCharToMultiByte(CP_UTF8, 0, d.Description, -1, name, sizeof(name), nullptr, nullptr);
            std::snprintf(line, sizeof(line), "[xg2] GPU: %s (vendor %04X device %04X), driver %u.%u.%u.%u, %llu MB video "
                          "memory%s\n", name, d.VendorId, d.DeviceId, HIWORD(umd.HighPart), LOWORD(umd.HighPart),
                          HIWORD(umd.LowPart), LOWORD(umd.LowPart), (unsigned long long)(d.DedicatedVideoMemory >> 20),
                          (d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) ? " (software)" : "");
            if (seen.find(line) == std::string::npos) {  // the same card can be listed more than once
                std::fputs(line, stderr);
                seen += line;
            }
            ad->Release();
        }
        fac->Release();
    }
}

// (N64 RAM's own address range, 0x80000000-0x807FFFFF, is held empty by port/src/lowmem.cpp: a stray write
// through a raw N64 address crashes at once, and the report names the address)
