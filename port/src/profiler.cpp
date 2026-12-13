// Developer aid: XG2_PROFILE=1 samples where the render thread is (its instruction pointer) about 1000 times a
// second and writes "ms address" lines to profile.txt in the working directory. Map the addresses to functions
// with port/build64/Release/xg2.map (the image loads at its preferred address).
#include <windows.h>
#include <psapi.h>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "psapi.lib")

void Xg2ProfilerStart() {
    if (std::getenv("XG2_PROFILE") == nullptr) {
        return;
    }
    HANDLE target = nullptr;
    if (!DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &target,
                         THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, 0)) {
        return;
    }
    std::thread([target] {
        FILE* f = std::fopen("profile.txt", "w");
        if (f == nullptr) {
            return;
        }
        int modulesAt = 0;  // the loaded DLLs (base, size, name) go to profile_modules.txt, a few seconds in
        timeBeginPeriod(1);
        // times: steady clock ms, the same clock as frame_log.txt's "# t0" line (XG2_INTERP_LOG)
        const std::chrono::steady_clock::time_point t0{};
        // our own code's range: each line also gives the first few return addresses on the stack that point into it
        // (a rough call stack, for time spent inside system and driver DLLs)
        MODULEINFO self = {};
        GetModuleInformation(GetCurrentProcess(), GetModuleHandleA(nullptr), &self, sizeof self);
        const uintptr_t lo = (uintptr_t)self.lpBaseOfDll, hi = lo + self.SizeOfImage;
        for (unsigned n = 0;; n++) {
            Sleep(1);
            if (SuspendThread(target) == (DWORD)-1) {
                break;
            }
            CONTEXT c = {};
            c.ContextFlags = CONTEXT_CONTROL;
            BOOL ok = GetThreadContext(target, &c);
            uint64_t stack[512];
            SIZE_T got = 0;
            if (ok && !ReadProcessMemory(GetCurrentProcess(), (LPCVOID)c.Rsp, stack, sizeof stack, &got)) {
                ReadProcessMemory(GetCurrentProcess(), (LPCVOID)c.Rsp, stack, 1024, &got);  // (near the stack's top)
            }
            ResumeThread(target);
            if (ok) {
                double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
                std::fprintf(f, "%.1f %016llX", ms, (unsigned long long)c.Rip);
                for (SIZE_T k = 0, found = 0; k < got / 8 && found < 4; k++) {
                    if (stack[k] > lo + 0x1000 && stack[k] < hi) {
                        std::fprintf(f, " %08llX", (unsigned long long)stack[k]);
                        found++;
                    }
                }
                std::fprintf(f, "\n");
            }
            if ((n & 255) == 0) {
                std::fflush(f);
            }
            if (++modulesAt == 20000) {
                if (FILE* mf = std::fopen("profile_modules.txt", "w")) {
                    HMODULE mods[1024];
                    DWORD need = 0;
                    if (EnumProcessModules(GetCurrentProcess(), mods, sizeof mods, &need)) {
                        for (DWORD k = 0; k < need / sizeof(HMODULE) && k < 1024; k++) {
                            MODULEINFO mi = {};
                            char name[MAX_PATH] = {};
                            GetModuleInformation(GetCurrentProcess(), mods[k], &mi, sizeof mi);
                            GetModuleFileNameA(mods[k], name, sizeof name);
                            std::fprintf(mf, "%016llX %08lX %s\n", (unsigned long long)(uintptr_t)mi.lpBaseOfDll,
                                         (unsigned long)mi.SizeOfImage, name);
                        }
                    }
                    std::fclose(mf);
                }
            }
        }
        std::fclose(f);
    }).detach();
}
