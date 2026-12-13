// port/src/posix.h (Linux build only): what port/src/posix.cpp provides in place of Windows' own calls.
#pragma once
#include <cstddef>
#include <cstdint>

// Pausing a game thread where it is (ultra.cpp's preemption and test timer; Windows: SuspendThread). Each game thread
// calls xg2_host_self once, on itself; the others pause it, read where it stopped, and let it go on.
void* xg2_host_self(void);
bool xg2_host_suspend(void* host);  // returns once the thread is held
uintptr_t xg2_host_ip(void* host);  // where it stopped (held)
void xg2_host_resume(void* host);

// a stack of its own for the crash report on this thread (a stack overflow leaves none to run it on)
void xg2_crash_stack_for_thread(void);

// whether n bytes at p can be read (diagnostics; Windows: VirtualQuery)
bool xg2_readable(const void* p, size_t n);

extern "C" const char* xg2_symbol(void* addr);
