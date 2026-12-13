// High frame rate by drawing in-between frames (docs/PLAN.md, "60 fps (and higher)").
// The game logic keeps the N64's pace (30 frames a second in races). Every matrix the game writes through
// func_80056C2C / func_80056B80 is tagged with the code that wrote it (the caller's return address) and how
// many matrices that caller has written this frame. Once per game frame each matrix is paired with last
// frame's matrix of the same object (same caller; the same place in its order, or else the nearest; or, for code
// that names the object with xg2_mtx_id, that object's), and every in-between frame draws the frame's display list
// with those matrices blended by how much time has passed.
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <unordered_map>
#include <vector>
#include "interp.h"

namespace {
struct Rec {
    void* m;
    uint64_t key;
    const void* id;    // the object it belongs to (xg2_mtx_id), or nullptr; key's low half is then its count
    const void* view;  // ... the camera it is drawn for (split screen draws it once per player)
    float far;         // ... and the most it moves in a game frame (more: it started again or jumped)
};
// matrices of known objects: paired among the same object's matrices last frame for the same view, whatever order
// the objects come in. The object is named by the game code (xg2_mtx_id: particles, trail glows ...) or is the
// object's own stored matrix that func_80056C2C copies from (weapons, pickups ...; xg2_mtx_tag_src).
struct IdKey {
    const void* id;
    const void* view;
    uint32_t caller;
    bool operator==(const IdKey& o) const {
        return id == o.id && view == o.view && caller == o.caller;
    }
};
struct IdHash {
    size_t operator()(const IdKey& k) const {
        return std::hash<uintptr_t>()((uintptr_t)k.id * 31u + (uintptr_t)k.view * 17u + k.caller * 7u);
    }
};
std::unordered_map<IdKey, std::vector<Xg2Mtx>, IdHash> gPrevId, gCurId;  // in the order written (usually one)
const void* gNextId = nullptr;  // xg2_mtx_id: for the next tagged matrix
const void* gNextView = nullptr;
float gNextFar = 0;
std::unordered_map<IdKey, uint32_t, IdHash> gIdCount;  // per (id, view, caller), this frame
// a matrix copied from an object's stored one may move this far in a game frame relative to the camera (missiles)
constexpr float kFarObject = 1500.0f;
struct Pair {
    void* m;
    Xg2Mtx a, b;  // last frame, this frame
    bool keepTurn;  // spun too far to blend the rotation: blend the position only
};
// vertices the game writes itself (the sky's corners, the bikes' light trails): 16 bytes each, as the RSP reads
struct Vtx16 {
    int16_t x, y, z, flag, s, t;
    uint8_t c[4];
};
struct VRec {
    void* v;
    int n;
    uint64_t key;
    bool trail;  // a trail (a ribbon whose length changes): pairs the vertices both frames have, from its head
};
struct VPair {
    void* v;
    std::vector<Vtx16> a, b;
};
std::vector<VRec> gVBuilding, gVSubmitted;
std::unordered_map<void*, uint32_t> gVCount;
std::unordered_map<uint64_t, std::vector<Vtx16>> gVPrev, gVCur;
// one set per recording slot (the newest game frame and the one before; port/src/main.cpp)
int gUse = 0;
std::vector<VPair> gVPairsSlot[2];
#define gVPairs gVPairsSlot[gUse]
std::unordered_map<const void*, std::vector<Vtx16>> gVOut;  // this drawing's blended vertices, by address
// the bikes' reflection directions (guLookAtReflect: two 16-byte LookAt "lights", the direction at bytes 8..10):
// written each frame from the camera's direction, read by the RSP with G_MOVEMEM
struct LookAt32 {
    uint8_t b[32];
};
struct LRec {
    void* l;
    uint64_t key;
};
struct LPair {
    void* l;
    LookAt32 a, b;  // last frame (= b when there is none), this frame
};
std::vector<LRec> gLBuilding, gLSubmitted;
std::unordered_map<void*, uint32_t> gLCount;
std::unordered_map<uint64_t, LookAt32> gLPrev, gLCur;
std::vector<LPair> gLPairsSlot[2];
#define gLPairs gLPairsSlot[gUse]
std::unordered_map<const void*, LookAt32> gLOut;  // this drawing's blended copies, by address
std::mutex gM;
std::vector<Rec> gBuilding;                          // tags written since the last frame was submitted
std::unordered_map<void*, uint32_t> gCallerCount;     // per caller, this frame
std::vector<Rec> gSubmitted;                         // the tags of the frame handed to the renderer

// by caller: that caller's matrices in the order written, last frame and this frame
std::unordered_map<uint32_t, std::vector<Xg2Mtx>> gPrev, gCur;
int sDraws = 0;       // drawn frames since the last game frame (XG2_INTERP_LOG)
float sTLast = 0;     // ... and the last one's t
std::vector<Pair> gPairsSlot[2];
#define gPairs gPairsSlot[gUse]                            // this frame's matrices that have a partner last frame

void Decode(const int32_t* addr, float out[4][4]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j += 2) {
            int32_t ip = addr[i * 2 + j / 2];
            uint32_t fp = (uint32_t)addr[8 + i * 2 + j / 2];
            out[i][j] = (int32_t)((ip & 0xffff0000) | (fp >> 16)) / 65536.0f;
            out[i][j + 1] = (int32_t)((ip << 16) | (fp & 0xffff)) / 65536.0f;
        }
    }
}

float Dist2(const Xg2Mtx& a, const Xg2Mtx& b) {
    float dx = b.m[3][0] - a.m[3][0], dy = b.m[3][1] - a.m[3][1], dz = b.m[3][2] - a.m[3][2];
    return dx * dx + dy * dy + dz * dz;
}

// rotation change between two matrices: the sum of the 3x3 differences, divided by the object's scale (a model
// drawn 12 times its size changed 12 times as much for the same turn). About 2 per radian for a turn about one
// axis; 4 for a flip.
float Turn(const Xg2Mtx& a, const Xg2Mtx& b) {
    float d = 0, s2 = 0;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            d += std::fabs(b.m[i][j] - a.m[i][j]);
            s2 += b.m[i][j] * b.m[i][j];
        }
    const float scale = std::sqrt(s2 / 3.0f);  // the rows' average length
    return scale > 1e-6f ? d / scale : 0.0f;
}
// more than this (about 65 degrees in one game frame: wheels, spinning pickups, random spins, flips) and the
// rotation is not blended (a straight-line blend of a big turn shrinks the model); the position still is
constexpr float kTurn = 3.0f;

// last frame's partner for b among prev (n: b's place in the order this frame), or nullptr. The same place in the
// order is usually the same object; when another is clearly nearer, the order changed (objects appearing or culled,
// drawn in another order): take that one. None nearer than limit2 (squared): a new object or a jump.
const Xg2Mtx* Pick(const std::vector<Xg2Mtx>& prev, uint32_t n, const Xg2Mtx& b, float limit2) {
    const Xg2Mtx* a = nullptr;
    float best = limit2;
    if (n < prev.size()) {
        float d = Dist2(prev[n], b);
        if (d < best) {
            best = d;
            a = &prev[n];
        }
    }
    const float sameSlot = best;
    for (const Xg2Mtx& x : prev) {
        float d = Dist2(x, b);
        if (d < best * 0.5f && d < sameSlot * 0.5f) {
            best = d;
            a = &x;
        }
    }
    return a;
}

bool OnStack(const void* p) {
    char here;
    return (uintptr_t)p - (uintptr_t)&here < (1u << 20);
}
}  // namespace

extern "C" int D_8017C934;  // the game: which player's view is being drawn (func_8006D1EC)

// game thread: a matrix was written at m by the code that returns to caller; src: the matrix it was made from
// (func_80056C2C), when that is an object's own stored matrix it names the object
extern "C" void xg2_mtx_tag_src(void* m, void* caller, const void* src) {
    // a matrix on the stack is the game's own working copy (look-at matrices it only reads back), never drawn
    if (OnStack(m)) return;
    std::lock_guard<std::mutex> lk(gM);
    const void* id = gNextId;
    const void* view = gNextView;
    float far = gNextFar;
    gNextId = nullptr;
    if (id == nullptr && src != nullptr && !OnStack(src)) {
        id = src;
        view = (const void*)(uintptr_t)(D_8017C934 + 1);
        far = kFarObject;
    }
    if (id != nullptr) {
        uint32_t n = gIdCount[IdKey{ id, view, (uint32_t)(uintptr_t)caller }]++;
        gBuilding.push_back({ m, ((uint64_t)(uintptr_t)caller << 32) | n, id, view, far });
        return;
    }
    uint32_t n = gCallerCount[caller]++;
    gBuilding.push_back({ m, ((uint64_t)(uintptr_t)caller << 32) | n, nullptr, nullptr, 0 });
}

extern "C" void xg2_mtx_tag(void* m, void* caller) {
    xg2_mtx_tag_src(m, caller, nullptr);
}

// game thread: the next matrix tagged belongs to the object at id (a particle, a missile, a piece of animated
// scenery) drawn for the camera at view, and moves at most far units a game frame (relative to the camera)
extern "C" void xg2_mtx_id(void* id, void* view, int far) {
    std::lock_guard<std::mutex> lk(gM);
    gNextId = id;
    gNextView = view;
    gNextFar = (float)far;
}

// game thread: n vertices written at v by the code identified by id (one id per kind of thing drawn)
extern "C" void xg2_vtx_tag(void* v, int n, void* id) {
    std::lock_guard<std::mutex> lk(gM);
    uint32_t k = gVCount[id]++;
    gVBuilding.push_back({ v, n, ((uint64_t)(uintptr_t)id << 32) | k, false });
}

// game thread: a trail's n vertices were written at v; id is the trail itself (build/m2/80138620.c: the bikes'
// light trails), so each trail pairs with its own last frame however many are drawn
extern "C" void xg2_trail_tag(void* v, int n, void* id) {
    std::lock_guard<std::mutex> lk(gM);
    uint32_t k = gVCount[id]++;
    gVBuilding.push_back({ v, n, ((uint64_t)(uintptr_t)id << 32) | k, true });
}

// game thread: a reflection LookAt (32 bytes) was written at l by the code that returns to caller
extern "C" void xg2_lookat_tag(void* l, void* caller) {
    std::lock_guard<std::mutex> lk(gM);
    uint32_t k = gLCount[caller]++;
    gLBuilding.push_back({ l, ((uint64_t)(uintptr_t)caller << 32) | k });
}

// game thread: the frame's display list goes to the renderer; the tags written since belong to the next one
extern "C" void xg2_interp_submit(void) {
    std::lock_guard<std::mutex> lk(gM);
    gSubmitted.swap(gBuilding);
    gBuilding.clear();
    gCallerCount.clear();
    gIdCount.clear();
    gNextId = nullptr;
    gVSubmitted.swap(gVBuilding);
    gVBuilding.clear();
    gVCount.clear();
    gLSubmitted.swap(gLBuilding);
    gLBuilding.clear();
    gLCount.clear();
}

// main thread, once per new game frame: read this frame's tagged matrices (the game is not writing them now:
// the next frame goes to the other half of the double-buffered matrix memory) and pair them with last frame's
void Xg2InterpNewFrame(int slot) {
    gUse = slot & 1;
    std::vector<Rec> recs;
    std::vector<VRec> vrecs;
    std::vector<LRec> lrecs;
    {
        std::lock_guard<std::mutex> lk(gM);
        recs.swap(gSubmitted);
        vrecs.swap(gVSubmitted);
        lrecs.swap(gLSubmitted);
    }
    // reflection LookAts: kept as they are now (the game writes the frame after next into the same memory while
    // this one is still being drawn) and paired with last frame's from the same code, same place in its order
    gLPrev.swap(gLCur);
    gLCur.clear();
    gLPairs.clear();
    for (const LRec& r : lrecs) {
        LookAt32& b = gLCur[r.key];
        std::memcpy(b.b, r.l, sizeof b.b);
        auto pl = gLPrev.find(r.key);
        gLPairs.push_back({ r.l, pl != gLPrev.end() ? pl->second : b, b });
    }
    // game-written vertices: pair with last frame's of the same id and count; a big jump in the texture position
    // (the sky's angle wrapping round) or the position is not blended
    gVPrev.swap(gVCur);
    gVCur.clear();
    gVPairs.clear();
    for (const VRec& r : vrecs) {
        const Vtx16* src = (const Vtx16*)r.v;
        std::vector<Vtx16>& b = gVCur[r.key];
        b.assign(src, src + r.n);
        auto pv = gVPrev.find(r.key);
        if (r.trail) {
            // a trail: blend the vertices both frames have (from the head, at the bike); the texture position and
            // colour step with the segments' age, so a big step is taken as it is. A big jump: not blended.
            if (pv == gVPrev.end()) continue;
            std::vector<Vtx16> a = b;
            const size_t common = (std::min)(pv->second.size(), b.size());
            bool ok = true;
            for (size_t i = 0; i < common && ok; i++) {
                const Vtx16& x = pv->second[i];
                const Vtx16& y = b[i];
                ok = std::abs(y.x - x.x) < 2000 && std::abs(y.y - x.y) < 2000 && std::abs(y.z - x.z) < 2000;
                a[i].x = x.x;
                a[i].y = x.y;
                a[i].z = x.z;
                if (std::abs(y.s - x.s) < 1024 && std::abs(y.t - x.t) < 1024) {
                    a[i].s = x.s;
                    a[i].t = x.t;
                }
                for (int k = 0; k < 4; k++) a[i].c[k] = x.c[k];
            }
            if (ok) gVPairs.push_back({ r.v, a, b });
            continue;
        }
        if (pv == gVPrev.end() || pv->second.size() != b.size()) continue;
        bool ok = true;
        for (size_t i = 0; i < b.size() && ok; i++) {
            const Vtx16& x = pv->second[i];
            const Vtx16& y = b[i];
            ok = std::abs(y.s - x.s) < 1024 && std::abs(y.t - x.t) < 1024 && std::abs(y.x - x.x) < 2000 &&
                 std::abs(y.y - x.y) < 2000 && std::abs(y.z - x.z) < 2000;
        }
        if (ok) gVPairs.push_back({ r.v, pv->second, b });
    }
    gPrev.swap(gCur);
    for (auto& [c, v] : gCur) v.clear();
    gPrevId.swap(gCurId);
    gCurId.clear();
    gPairs.clear();
    // developer aid: XG2_INTERP_LOG=1 writes one line per game frame to interp_log.txt: time since the last one,
    // matrices, paired, and the ones left unpaired (caller: why)
    static FILE* sLog = std::getenv("XG2_INTERP_LOG") ? std::fopen("interp_log.txt", "w") : nullptr;
    static double sLast = 0;
    std::unordered_map<uint32_t, int> noPartner, tooFar, turned;
    // a move larger than this between two game frames is not the same object (the fastest bikes: about 300)
    constexpr float kFar = 450.0f;
    for (const Rec& r : recs) {
        uint32_t caller = (uint32_t)(r.key >> 32);
        uint32_t n = (uint32_t)r.key;
        Xg2Mtx b;
        Decode((const int32_t*)r.m, b.m);
        float far2 = b.m[3][0] * b.m[3][0] + b.m[3][1] * b.m[3][1] + b.m[3][2] * b.m[3][2];
        // last frame's matrices to choose from: a known object's own (usually one), or else all of this caller's
        const std::vector<Xg2Mtx>* prev = nullptr;
        float limit = kFar;
        if (r.id != nullptr) {
            const IdKey k{ r.id, r.view, caller };
            gCurId[k].push_back(b);
            auto pi = gPrevId.find(k);
            if (pi != gPrevId.end()) prev = &pi->second;
            limit = r.far;  // more: it jumped (a particle starting again, a weapon slot used again)
        } else {
            gCur[caller].push_back(b);
            auto pv = gPrev.find(caller);
            if (pv != gPrev.end()) prev = &pv->second;
        }
        if (prev == nullptr || prev->empty()) {
            noPartner[caller]++;
            continue;
        }
        // positions are relative to the camera: turning swings far objects a long way, so the limit grows with
        // the distance (a third of it: about 20 degrees of turn per game frame)
        const Xg2Mtx* a = Pick(*prev, n, b, (std::max)(limit * limit, far2 * (0.35f * 0.35f)));
        if (a == nullptr) {
            tooFar[caller]++;
            continue;
        }
        // spun a long way (wheels, spinning pickups): the position is still blended, the rotation is this frame's
        bool keep = Turn(*a, b) > kTurn;
        if (keep) turned[caller]++;
        gPairs.push_back({ r.m, *a, b, keep });
    }
    if (sLog) {
        double now = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
        std::fprintf(sLog, "%6.1f ms  draws %3d  last t %.2f  %4u mtx  %4u paired", now - sLast, sDraws, sTLast,
                     (unsigned)recs.size(), (unsigned)gPairs.size());
        sDraws = 0;
        sLast = now;
        // the camera's heading: the first perspective matrix this frame (m[3][3] = 0), and its turn since last frame
        bool cam = false;
        for (const Pair& p : gPairs) {
            if (p.b.m[3][3] == 0.0f && p.b.m[2][3] != 0.0f) {
                float h0 = std::atan2(p.a.m[0][2], p.a.m[0][0]), h1 = std::atan2(p.b.m[0][2], p.b.m[0][0]);
                std::fprintf(sLog, "  cam %.4f turn %+.4f%s", h1, h1 - h0, p.keepTurn ? " (rotation not blended)" : "");
                cam = true;
                break;
            }
        }
        if (!cam) std::fprintf(sLog, "  NO CAMERA PAIR");
        for (auto& [c, n] : tooFar) std::fprintf(sLog, "  far %08X x%d", c, n);
        for (auto& [c, n] : turned) std::fprintf(sLog, "  turn %08X x%d", c, n);
        for (auto& [c, n] : noPartner) std::fprintf(sLog, "  new %08X x%d", c, n);
        std::fprintf(sLog, "\n");
    }
}

// main thread: the replacements for an in-between frame, t of the way from last frame to this one
void Xg2InterpBlend(int slot, float t, std::unordered_map<void*, Xg2Mtx>& out) {
    gUse = slot & 1;
    sDraws++;
    sTLast = t;
    out.clear();
    for (const Pair& p : gPairs) {
        Xg2Mtx r;
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++) r.m[i][j] = p.a.m[i][j] + (p.b.m[i][j] - p.a.m[i][j]) * t;
        if (p.keepTurn) {
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 4; j++) r.m[i][j] = p.b.m[i][j];
        }
        out[p.m] = r;
    }
    gVOut.clear();
    auto mix = [t](int a, int b) { return (int16_t)std::lround(a + (b - a) * t); };
    for (const VPair& p : gVPairs) {
        std::vector<Vtx16>& o = gVOut[p.v];
        o = p.b;
        for (size_t i = 0; i < o.size(); i++) {
            const Vtx16& a = p.a[i];
            const Vtx16& b = p.b[i];
            o[i].x = mix(a.x, b.x);
            o[i].y = mix(a.y, b.y);
            o[i].z = mix(a.z, b.z);
            o[i].s = mix(a.s, b.s);
            o[i].t = mix(a.t, b.t);
            for (int k = 0; k < 4; k++) o[i].c[k] = (uint8_t)mix(a.c[k], b.c[k]);
        }
    }
    // reflection directions: blended unless they swung round (more than 90 degrees: another bike's, or a cut)
    gLOut.clear();
    for (const LPair& p : gLPairs) {
        LookAt32& o = gLOut[p.l];
        o = p.b;
        for (int half = 0; half < 32; half += 16) {
            const int8_t* da = (const int8_t*)&p.a.b[half + 8];
            const int8_t* db = (const int8_t*)&p.b.b[half + 8];
            if (da[0] * db[0] + da[1] * db[1] + da[2] * db[2] <= 0) continue;
            for (int i = 0; i < 3; i++) o.b[half + 8 + i] = (uint8_t)(int8_t)mix(da[i], db[i]);
        }
    }
}

// renderer: the blended copy of n bytes of G_MOVEMEM data at addr for this drawing, or nullptr
const void* Xg2InterpMem(const void* addr, size_t n) {
    if (gLOut.empty() || n > 16) return nullptr;
    auto it = gLOut.find(addr);
    if (it != gLOut.end()) return it->second.b;
    it = gLOut.find((const uint8_t*)addr - 16);
    if (it != gLOut.end()) return it->second.b + 16;
    return nullptr;
}

// renderer: the blended copy of n game-written vertices at v for this drawing, or nullptr
const void* Xg2InterpVtx(const void* v, size_t n) {
    auto it = gVOut.find(v);
    return it != gVOut.end() && it->second.size() == n ? it->second.data() : nullptr;
}
