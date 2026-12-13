// High frame rate by drawing in-between frames (port/src/interp.cpp)
#pragma once
#include <unordered_map>

struct Xg2Mtx {
    float m[4][4];
};

extern "C" void xg2_interp_submit(void);
void Xg2InterpNewFrame(int slot);  // slot: which of the two recordings (0/1)
void Xg2InterpBlend(int slot, float t, std::unordered_map<void*, Xg2Mtx>& out);
const void* Xg2InterpVtx(const void* v, size_t n);
const void* Xg2InterpMem(const void* addr, size_t n);  // G_MOVEMEM data (the bikes' reflection directions)
extern "C" void xg2_vtx_tag(void* v, int n, void* id);
