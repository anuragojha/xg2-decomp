// The lens flares' depth test (src/overlay_0/800A85BC.c). The game decides whether each flare (a moon or sun, the
// lights' glows, the sky's lightning) is hidden by reading the N64 Z buffer in RAM (D_803DA400, 320 wide) at the
// flare's place on screen; a flare only fades in where nothing nearer was drawn. Here the picture is drawn by the
// graphics card, so that RAM was never written, and on PC it holds other data. After each frame is drawn, this works
// out the depth at those few places and writes it, in the N64's own format, into a buffer the game's test reads
// instead (port/drafts/8005566C.c passes it), so the test itself is unchanged.
// The depth comes from the frame's triangles on the CPU (Fast::Xg2DepthAt, libultraship's interpreter.cpp), at the
// N64 picture's own pixels: the same on every graphics card, API (DirectX, OpenGL) and anti-aliasing setting. Reading
// it back from the graphics card, as at first, gave slightly different answers on each, and the flares are part of
// the game's state (the replay tests compare it). (DirectX's read was also one row off: libultraship's
// GetPixelDepth takes whole rows, and a pixel centre, row + 0.5, read the row above. OpenGL's read the right one.)
// With smooth frame pacing (main.cpp) the frames shown are blends of two game frames; the depth still comes from the
// game frame itself, worked out when it is recorded (nothing drawn then), so the display's timing changes nothing
// (checked 12-09: tools/replay_test.py --smooth 60 and 240 give the same game as without; with the depth taken from
// the blended frames shown, as before, attract and menus differed).
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include <libultraship/bridge/gfxbridge.h>

#include "p32.h"

namespace Fast {
float Xg2DepthAt(float px, float py, FILE* explain);  // libultraship interpreter.cpp
extern bool gXg2DepthDiag;
extern float gXg2DepthSpots[128][2];  // the places the depth will be asked for (a recording keeps only what covers them)
extern int gXg2DepthSpotCount;        // (-1: not given)
}  // namespace Fast

extern "C" {
float xg2_wide_factor(void);  // port/src/ultra.cpp: picture width / 4:3 width (1 at 4:3)

struct Xg2FlareEntry {  // FE in 800A85BC.c: one per viewport
    float x, y, z;
    uint8_t padC[8];
    int8_t on;
    uint8_t vis;
    uint8_t pad16[0x12];
};
struct Xg2Flare {  // FL in 800A85BC.c
    uint8_t pad0[0x24];
    Xg2FlareEntry e[4];
    uint8_t padC4[0xF];
    uint8_t fD3;
};
struct Xg2View {
    int32_t x, y, w, h;
    float sx, sy, cx, cy;
};
struct Xg2ZDecode {
    int32_t shift, add;
};
extern int32_t D_8018D748, D_8017C950;  // flare count, view count
extern Xg2Flare* P32 D_8018D750[];
extern Xg2View D_8017C968[];
extern float D_8017869C, D_80178694;  // picture scale (1 at 320x240)
extern Xg2ZDecode D_800B3490[];        // the Z buffer word's decode table
}

// the game's view of the Z buffer at the flares (read by 800A85BC.c)
extern "C" uint16_t xg2_flare_zbuf[320 * 240];
uint16_t xg2_flare_zbuf[320 * 240];
static const bool sZbufCleared = [] {  // as the frame's clear leaves it: far everywhere
    for (auto& z : xg2_flare_zbuf) z = 0xFFFC;
    return true;
}();

namespace {
// an 18-bit depth (0 near .. 0x3FFFF far) as an N64 Z buffer word: the encoding the game's table decodes
uint16_t EncodeZ(uint32_t v) {
    for (int e = 7; e >= 0; e--) {
        const uint32_t add = (uint32_t)D_800B3490[e].add;
        if (v < add) continue;
        uint32_t m = (v - add) >> D_800B3490[e].shift;
        if (m > 0x7FF) m = 0x7FF;
        return (uint16_t)((e << 13) | (m << 2));
    }
    return 0;
}

// a depth 0..1 as the Z buffer word
uint16_t EncodeDepth(double d) {
    const uint32_t v = (uint32_t)(d * (double)0x3FFFF);
    return EncodeZ(v > 0x3FFFF ? 0x3FFFF : v);
}

// the game's own decision for one flare (as 800A85BC.c): does the Z buffer word count as nearer than the flare?
bool Nearer(uint16_t z, const Xg2Flare* f, const Xg2FlareEntry& p) {
    float lim;
    if (f->fD3 != 0) {
        lim = 261120.0f;
    } else {
        const float m = p.z <= 1.0f ? p.z : 1.0f;
        lim = m <= 0.0f ? 0.0f : m * 259521.578f;
    }
    const int e = z >> 13;
    return (float)((((z & 0x1FFC) >> 2) << D_800B3490[e].shift) + D_800B3490[e].add) < lim;
}

// developer check (XG2_FLARE_CHECK=1): also reads the graphics card's depth at each flare, as the port did at first,
// and counts how often the game's decision would differ, and how often the graphics card's answer is also found
// somewhere within that pixel (an edge passes through it: the two sample it at slightly different places), into
// flare_check.txt, with what covers the first places that differ otherwise. On the replay tests (12-09) all agree
// but 3 edges in 33,600 checks. Only where the game frame itself was drawn (not with smooth pacing).
struct Check {
    long spots = 0, gpuDiff = 0, edge = 0, frames = 0;
    FILE* f = nullptr;
};
Check sCheck;
}  // namespace

// Before a game frame is recorded (smooth frame pacing, main.cpp): the flares' places, noted now and told to the
// interpreter, so the recording keeps only the triangles that can cover one (it kept all of them: 37,000 in
// 4-player split screen, for a handful of points). xg2_flare_depth_update(0) then reads the depth at these same
// places.
static int sNoted[32 * 4];  // each place's index in xg2_flare_zbuf
static int sNotedCount = -1;
extern "C" void xg2_flare_spots_note(void) {
    sNotedCount = 0;
    const int n = D_8018D748, views = D_8017C950;
    if (!(n <= 0 || n > 32 || views <= 0 || views > 4)) {
        for (int i = 0; i < n; i++) {
            const Xg2Flare* f = D_8018D750[i];
            if (!f) continue;
            for (int j = 0; j < views; j++) {
                const Xg2FlareEntry& p = f->e[j];
                if (!p.on) continue;
                const Xg2View& v = D_8017C968[j];
                const int x = (int)(v.cx + p.x * v.sx), y = (int)(v.cy - p.y * v.sy);  // (as below)
                if (x < v.x || x >= v.x + v.w || y < v.y || y >= v.y + v.h) continue;
                const int zx = (int)(x * D_80178694), zy = (int)(y * D_8017869C);
                if (zx < 0 || zx >= 320 || zy < 0 || zy >= 240) continue;
                sNoted[sNotedCount] = zy * 320 + zx;
                Fast::gXg2DepthSpots[sNotedCount][0] = zx + 0.5f;
                Fast::gXg2DepthSpots[sNotedCount][1] = zy + 0.5f;
                sNotedCount++;
            }
        }
    }
    Fast::gXg2DepthSpotCount = sNotedCount;
}

// after the game frame's display list has run (drawn: also drawn on the graphics card, else only recorded)
extern "C" void xg2_flare_depth_update(int drawn) {
    static const bool sCheckEnv = std::getenv("XG2_FLARE_CHECK") != nullptr;
    const bool sCheckOn = drawn && sCheckEnv;
    if (!drawn && sNotedCount >= 0) {  // a recording: at the places noted before it
        for (int k = 0; k < sNotedCount; k++) {
            const int idx = sNoted[k];
            xg2_flare_zbuf[idx] = EncodeDepth(Fast::Xg2DepthAt(idx % 320 + 0.5f, idx / 320 + 0.5f, nullptr));
        }
        sNotedCount = -1;
        Fast::gXg2DepthSpotCount = -1;
        return;
    }
    sNotedCount = -1;
    Fast::gXg2DepthSpotCount = -1;
    const int n = D_8018D748, views = D_8017C950;
    if (n <= 0 || n > 32 || views <= 0 || views > 4) return;
    struct Spot {
        float px, py;  // the graphics card's depth read (developer check)
        int idx;
        uint16_t cpu;
        const Xg2Flare* f;
        const Xg2FlareEntry* p;
    } spots[32 * 4];
    int count = 0;
    for (int i = 0; i < n; i++) {
        const Xg2Flare* f = D_8018D750[i];
        if (!f) continue;
        for (int j = 0; j < views; j++) {
            const Xg2FlareEntry& p = f->e[j];
            if (!p.on) continue;
            const Xg2View& v = D_8017C968[j];
            const int x = (int)(v.cx + p.x * v.sx), y = (int)(v.cy - p.y * v.sy);  // as 800A85BC.c works it out
            if (x < v.x || x >= v.x + v.w || y < v.y || y >= v.y + v.h) continue;
            const int zx = (int)(x * D_80178694), zy = (int)(y * D_8017869C);
            if (zx < 0 || zx >= 320 || zy < 0 || zy >= 240) continue;
            const int idx = zy * 320 + zx;
            const uint16_t z = EncodeDepth(Fast::Xg2DepthAt(zx + 0.5f, zy + 0.5f, nullptr));  // pixel centre
            xg2_flare_zbuf[idx] = z;
            if (sCheckOn) {
                // the graphics card's depth read takes the N64 picture's pixels over the whole window, as the 3D
                // picture is (widescreen too); it counts rows from the bottom, and DirectX's turns a row number
                // into its own (from the top) as height - 1 - row before rounding down, so the row is given whole
                // (with a pixel centre, 239.5 - y, DirectX read the row above; OpenGL the right one)
                Spot& s = spots[count++];
                s = { zx + 0.5f, 239.0f - zy, idx, z, f, &p };
                GfxGetPixelDepthPrepare(s.px, s.py);
            }
        }
    }
    if (!sCheckOn) return;
    Fast::gXg2DepthDiag = true;  // (from the next frame)
    if (!sCheck.f) {
        sCheck.f = std::fopen("flare_check.txt", "w");
        if (sCheck.f) std::fprintf(sCheck.f, "picture width / 4:3 width: %.3f\n", xg2_wide_factor());
    }
    sCheck.frames++;
    for (int k = 0; k < count; k++) {
        const Spot& s = spots[k];
        const uint16_t d = GfxGetPixelDepth(s.px, s.py);  // 0..65532 for 0..1
        const uint16_t gpu = EncodeZ((uint32_t)(d * (double)0x3FFFF / 65532.0));
        const bool c = Nearer(s.cpu, s.f, *s.p), g = Nearer(gpu, s.f, *s.p);
        sCheck.spots++;
        if (c == g) continue;
        sCheck.gpuDiff++;
        int within = 0;  // of 7 x 7 places spread over the pixel, how many give the graphics card's answer
        for (int oy = -3; oy <= 3; oy++) {
            for (int ox = -3; ox <= 3; ox++) {
                const float x = s.idx % 320 + 0.5f + ox / 7.0f, y = s.idx / 320 + 0.5f + oy / 7.0f;
                within += Nearer(EncodeDepth(Fast::Xg2DepthAt(x, y, nullptr)), s.f, *s.p) == g;
            }
        }
        if (within) sCheck.edge++;
        if (sCheck.f) {
            std::fprintf(sCheck.f, "frame %ld at %d,%d: cpu %04X%s gpu %04X%s, within the pixel %d of 49\n",
                         sCheck.frames, s.idx % 320, s.idx / 320, s.cpu, c ? "*" : "", gpu, g ? "*" : "", within);
            static int sExplained = 0;
            if (!within && sExplained++ < 40) {  // what covers that place
                Fast::Xg2DepthAt(s.idx % 320 + 0.5f, s.idx / 320 + 0.5f, sCheck.f);
            }
        }
    }
    if (sCheck.f && sCheck.frames % 300 == 0) {
        std::fprintf(sCheck.f, "== %ld frames, %ld flare checks: %ld decided differently by the graphics card, %ld of "
                     "them at an edge\n", sCheck.frames, sCheck.spots, sCheck.gpuDiff, sCheck.edge);
        std::fflush(sCheck.f);
    }
}
