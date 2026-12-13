// port/src/lowmem.cpp: the port's address-space plan. The game keeps addresses as 32-bit values (docs/PORT_64BIT.md),
// so every byte it can point at must lie below 4 GB; and the replay tests need the memory the game points into at
// the same address on every run. So the ranges are claimed here, before anything else in the program runs (library
// initialisation, ahead of the port's own and libultraship's), at fixed addresses:
//   0x80000000  N64 RAM's own range, kept empty: a stray write through a raw N64 address crashes at once
//               (port/src/crash.cpp names it) instead of corrupting something placed there
//   0x90000000  (the program itself: port/CMakeLists.txt)
//   0xA0000000  the game threads' stacks (RunOnFixedStack, ultra.cpp)
//   0xB0000000  the big per-frame buffers (display lists, matrices: xg2_big_buffer, testmode.cpp)
// All above 2 GB: Windows places the system's DLLs at random addresses below that, a new draw at every boot (a
// range at 0x60000000 once found dbghelp.dll inside it), and nothing of its own between 2 and 4 GB. Linux places
// its libraries far above 4 GB (the program itself is linked at a fixed address, not position-independent).
// Only reserved here (no memory used); a user commits its part. If a range is taken anyway, xg2_low_reserve finds
// another free one below 4 GB: the game still runs right, only replay tests may then differ (the log says so).
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#include <fstream>
#include <string>
#endif
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef _WIN32
#pragma warning(disable : 4073)  // "initializers put in library initialization area": that is the point
#pragma init_seg(lib)
#endif

namespace {

struct Region {
    uintptr_t at;
    size_t size;
    const char* what;
    bool needed;  // used by the game: if the planned address is taken, another range below 4 GB will do
    void* got;
};
Region sRegions[] = {
    {0xB0000000u, 18u << 20, "frame buffers", true, nullptr},
    {0x80000000u, 8u << 20, "N64 RAM range (kept empty)", false, nullptr},
    {0xA0000000u, 16u * 0x110000u, "game thread stacks", true, nullptr},
};

// reserve size bytes at exactly `at` (no access yet), or nothing
void* ReserveAt(uintptr_t at, size_t size) {
#ifdef _WIN32
    return VirtualAlloc((void*)at, size, MEM_RESERVE, PAGE_NOACCESS);
#else
    void* p = mmap((void*)at, size, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    if (p == MAP_FAILED) return nullptr;
    if ((uintptr_t)p != at) {  // (a kernel older than 4.17 takes the address as a hint only)
        munmap(p, size);
        return nullptr;
    }
    return p;
#endif
}

void* ReserveBelow4G(size_t size) {  // the lowest free range of that size above 256 MB, below 4 GB
    for (uintptr_t a = 0x10000000u; a + size <= 0x100000000ull; a += 0x1000000u) {
        if (void* p = ReserveAt(a, size)) return p;
    }
    return nullptr;
}

// what start-up found (logging starts later: crash.cpp's system report prints it)
char sNote[1024];

void Note(const char* fmt, ...) {
    size_t n = std::strlen(sNote);
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(sNote + n, sizeof sNote - n, fmt, ap);
    va_end(ap);
}

// what holds the range at r.at, for the note
#ifdef _WIN32
void Blocker(const Region& r, char* out, size_t n) {
    MEMORY_BASIC_INFORMATION mi = {};
    VirtualQuery((void*)r.at, &mi, sizeof mi);
    if (mi.State == MEM_FREE) VirtualQuery((const char*)r.at + mi.RegionSize, &mi, sizeof mi);  // the blocker
    char owner[MAX_PATH] = "?";
    if (mi.Type == MEM_IMAGE) GetModuleFileNameA((HMODULE)mi.AllocationBase, owner, sizeof owner);
    std::snprintf(out, n, "base %p, %s, %s", mi.AllocationBase,
                  mi.Type == MEM_IMAGE ? "a module" : mi.Type == MEM_MAPPED ? "a mapping" : "memory", owner);
}
#else
void Blocker(const Region& r, char* out, size_t n) {
    std::snprintf(out, n, "?");  // the first mapping inside the range (/proc/self/maps: "lo-hi perms offset dev inode path")
    std::ifstream maps("/proc/self/maps");
    for (std::string line; std::getline(maps, line);) {
        unsigned long long lo = 0, hi = 0;
        if (std::sscanf(line.c_str(), "%llx-%llx", &lo, &hi) == 2 && lo < r.at + r.size && hi > r.at) {
            std::snprintf(out, n, "%s", line.c_str());
            break;
        }
    }
}
#endif

// all at start-up, before any thread: afterwards the table is only read
void ReserveAll() {
    for (Region& r : sRegions) r.got = ReserveAt(r.at, r.size);
    for (Region& r : sRegions) {
        if (r.got) continue;
        char blocker[400];
        Blocker(r, blocker, sizeof blocker);
        if (r.needed) r.got = ReserveBelow4G(r.size);
        Note("[xg2] %s: %p was taken (%s), %s %p; replay tests may differ\n", r.what, (void*)r.at, blocker,
             r.needed ? "using" : "not held:", r.got);
        if (r.needed && !r.got) {
            std::fprintf(stderr, "[xg2] no memory left below 4 GB for the %s\n", r.what);
            std::abort();
        }
    }
}

#ifdef _WIN32
const bool sReserved = [] {
    ReserveAll();
    return true;
}();
#else
// (priority 101: before every other initialiser in the program, the libraries' included)
__attribute__((constructor(101))) void ReserveEarly() {
    ReserveAll();
}
#endif

}  // namespace

// start-up's note (empty when every range was where planned), for the log
extern "C" const char* xg2_low_note(void) {
    return sNote;
}

// region `which` (0 frame buffers, 2 stacks): its reserved base, at the planned address if that was free, else
// another range below 4 GB (reported at start-up). Never null: without memory below 4 GB the game can't run.
extern "C" void* xg2_low_reserve(int which) {
    return sRegions[which].got;
}
