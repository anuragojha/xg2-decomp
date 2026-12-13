// port/src/gfxconv.cpp: put N64 display lists (and what they point at) into PC byte order.
//
// Display lists, vertices and matrices sit in the game's static data (declared loosely in the C, so copied
// unconverted) and inside the files it loads. They are found by shape: a display list ends with
// G_ENDDL (DF000000 00000000) and every command before it, back to its start, is a valid F3DEX2 command
// with sane fields. Each command is swapped as two 32-bit words; the vertices (G_VTX), matrices (G_MTX)
// and viewports (G_MOVEMEM) it uses are converted once. Textures stay as bytes (the renderer reads them in
// N64 byte order). Addresses are left as they are: the renderer resolves segment and N64 RAM addresses
// itself (port/patches/libultraship.patch).
#include "romdata.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <set>
#include <utility>
#include <vector>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

extern "C" void xg2_tag_static(const void* p, unsigned len, int kind);

namespace {

u32 Be32(const u8* p) {
    return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
}
void Swap32(u8* b) {
    u8 t = b[0];
    b[0] = b[3];
    b[3] = t;
    t = b[1];
    b[1] = b[2];
    b[2] = t;
}
void Swap16(u8* b) {
    u8 t = b[0];
    b[0] = b[1];
    b[1] = t;
}

u32 gOffsetLimit = 0;  // while scanning a relocatable module: its size (addresses may be plain offsets)
u32 gOwnSegment = 0;   // if set: only this segment's addresses point into the file (others are set at run time)
u32 gProtectEnd = 0;   // segment addresses below this offset are not the file's data (e.g. a pack's index)

bool PlausibleAddr(u32 a) {
    u32 top = a >> 24;
    if (gOffsetLimit && a < gOffsetLimit) return true;
    return (top >= 0x01 && top <= 0x0F) || (a >= 0x80000000u && a < 0x80800000u);
}

// is the big-endian command (w0, w1) a believable F3DEX2 command?
bool ValidCmd(u32 w0, u32 w1) {
    u32 op = w0 >> 24;
    if (w0 == 0 && w1 == 0) return true;  // G_NOOP (swapping zeros changes nothing, so this is always safe)
    switch (op) {
        case 0x01: {  // G_VTX: 01 0n n0 (v0+n)*2
            u32 n = (w0 >> 12) & 0xFF, end = (w0 >> 1) & 0x7F;
            return n >= 1 && n <= 32 && end >= n && end <= 64 && !(w0 & 1) && PlausibleAddr(w1);
        }
        case 0x05:  // G_TRI1
        case 0x06:  // G_TRI2
        case 0x07: {  // G_QUAD
            for (int s = 0; s < 24; s += 8) {
                u32 i = (w0 >> s) & 0xFF;
                if ((i & 1) || i >= 128) return false;
            }
            if (op == 0x05) return w1 == 0;
            for (int s = 0; s < 24; s += 8) {
                u32 i = (w1 >> s) & 0xFF;
                if ((i & 1) || i >= 128) return false;
            }
            return (w1 >> 24) == 0;
        }
        case 0x02:  // G_MODIFYVTX
        case 0x03:  // G_CULLDL
        case 0x04:  // G_BRANCH_Z
        case 0xE0:  // G_SPNOOP
        case 0xEF:  // G_RDPSETOTHERMODE
        case 0xEA:
        case 0xEB:
        case 0xEC:  // G_SETKEYGB / SETKEYR / SETCONVERT
        case 0xE5:  // G_TEXRECTFLIP
            return true;
        case 0xD7:  // G_TEXTURE
        case 0xD9:  // G_GEOMETRYMODE
        case 0xE2:
        case 0xE3:  // G_SETOTHERMODE_L/H
        case 0xE4:  // G_TEXRECT
        case 0xE1:
        case 0xF1:  // G_RDPHALF_1/2
        case 0xED:  // G_SETSCISSOR
        case 0xF0:
        case 0xF2:
        case 0xF3:
        case 0xF4:
        case 0xF5:  // tile and load commands
        case 0xF6:  // G_FILLRECT
        case 0xF7:
        case 0xF8:
        case 0xF9:
        case 0xFA:
        case 0xFB:  // colours
        case 0xFC:  // G_SETCOMBINE
        case 0xEE:  // G_SETPRIMDEPTH
            return true;
        case 0xD8:  // G_POPMTX
            return w0 == 0xD8380002u;
        case 0xDA:  // G_MTX
            return (w0 & 0xFFFF0000u) == 0xDA380000u && PlausibleAddr(w1);
        case 0xDB:  // G_MOVEWORD
            return true;
        case 0xDC:  // G_MOVEMEM
            return PlausibleAddr(w1);
        case 0xDE:  // G_DL
            return (w0 == 0xDE000000u || w0 == 0xDE010000u) && PlausibleAddr(w1);
        case 0xDF:  // G_ENDDL
            return w0 == 0xDF000000u && w1 == 0;
        case 0xE6:
        case 0xE7:
        case 0xE8:
        case 0xE9:  // syncs
            return (w0 & 0x00FFFFFF) == 0 && w1 == 0;
        case 0xFD:
        case 0xFE:
        case 0xFF:  // G_SETTIMG / SETZIMG / SETCIMG
            return PlausibleAddr(w1);
        default:
            return false;
    }
}

struct Ctx {
    u8* segBase;  // where segment addresses of this file point (its own data), or nullptr
    u32 segLen;
    std::set<u8*>* done;  // pointed-at data already converted
    bool offsets;         // plain offsets into the file are addresses too (relocatable modules)
    std::set<u32>* words;  // if set: offsets of the 32-bit words converted (relative to segBase)
    std::vector<std::pair<u8*, u32>>* keep;  // if set: everything handled here (converted, or texture bytes)
};

// kind: the conversion map's kind for static data (romdata.cpp, XG2_AUDIT): 16 display list, 32 vertices,
// 64 matrix/viewport, 128 texture or palette bytes
void Keep(const Ctx& c, u8* p, u32 len, int kind) {
    if (c.keep && p) c.keep->push_back({ p, len });
    xg2_tag_static(p, len, kind);
}

// resolve an address in a display list to the bytes, if they still need converting
u8* Target(const Ctx& c, u32 a, u32 len) {
    u32 top = a >> 24;
    if (c.offsets && a + len <= c.segLen) return c.segBase + a;
    if (top >= 0x01 && top <= 0x0F) {
        if (gOwnSegment && top != gOwnSegment) return nullptr;
        u32 off = a & 0xFFFFFF;
        if (off < gProtectEnd) return nullptr;
        if (c.segBase && off + len <= c.segLen) return c.segBase + off;
        return nullptr;
    }
    if (a >= 0x80000000u && a < 0x80800000u && xg2_n64_is_raw(a)) return (u8*)xg2_n64_to_pc(a);
    return nullptr;
}

void ConvertTargets(const Ctx& c, u32 w0, u32 w1) {
    switch (w0 >> 24) {
        case 0x01: {  // vertices {s16 x, y, z; u16 flag; s16 s, t; u8 rgba[4]}
            u32 n = (w0 >> 12) & 0xFF;
            if (u8* v = Target(c, w1, n * 16)) {
                Keep(c, v, n * 16, 32);
                for (u32 i = 0; i < n; i++) {
                    u8* p = v + i * 16;
                    if (!c.done->insert(p).second) continue;
                    for (int k = 0; k < 12; k += 2) Swap16(p + k);
                }
            } else if (c.keep && w1 >= 0x80000000u && w1 < 0x80800000u && xg2_n64_is_typed(w1)) {
                // static vertices the C types as 32-bit words (filled as u32, which scrambles them): back to
                // the ROM's bytes, then converted as vertices (found by XG2_AUDIT, e.g. 800E0370, 8014D810)
                u8* v = (u8*)xg2_n64_to_pc(w1);
                const u8* img = xg2_image(w1, n * 16);
                if (v && img) {
                    Keep(c, v, n * 16, 32);
                    for (u32 i = 0; i < n; i++) {
                        u8* p = v + i * 16;
                        if (!c.done->insert(p).second) continue;
                        std::memcpy(p, img + i * 16, 16);
                        for (int k = 0; k < 12; k += 2) Swap16(p + k);
                    }
                }
            }
            break;
        }
        case 0xDA:  // matrix: 16 s32
            if (u8* m = Target(c, w1, 64)) {
                Keep(c, m, 64, 64);
                if (c.done->insert(m).second) {
                    for (int k = 0; k < 64; k += 4) Swap32(m + k);
                }
            }
            break;
        case 0xDC: {  // movemem: viewport (index 8) = 8 s16; lights are bytes
            if ((w0 & 0xFF) == 8) {
                if (u8* vp = Target(c, w1, 16)) {
                    Keep(c, vp, 16, 64);
                    if (c.done->insert(vp).second) {
                        for (int k = 0; k < 16; k += 2) Swap16(vp + k);
                    }
                }
            }
            break;
        }
    }
}

int ScanRange(const Ctx& c, u8* base, u32 len) {
    int lists = 0;
    // the first gProtectEnd bytes of the file are not display lists (a header, an index, a model's offset
    // list, which can look like a G_TRI1 command)
    u32 floor = (c.segBase == base && gProtectEnd) ? ((gProtectEnd + 7) & ~7u) : 0;
    for (u32 end = floor; end + 8 <= len; end += 8) {
        // a list ends with G_ENDDL, or with a jump to another list (G_DL without push)
        u32 e0 = Be32(base + end), e1 = Be32(base + end + 4);
        bool isEnd = e0 == 0xDF000000u && e1 == 0;
        bool isJump = e0 == 0xDE010000u && PlausibleAddr(e1);
        if (!isEnd && !isJump) continue;
        // walk back to the first command of this list
        u32 start = end;
        while (start >= floor + 8) {
            u32 w0 = Be32(base + start - 8), w1 = Be32(base + start - 4);
            if ((w0 >> 24) == 0xDF || w0 == 0xDE010000u || !ValidCmd(w0, w1)) break;
            start -= 8;
        }
        if (end - start < 8) continue;  // a lone end marker
        u32 timg = 0, tsiz = 0, twidth = 0;  // last G_SETTIMG: the texture the loads below read
        for (u32 at = start; at <= end; at += 8) {
            u32 w0 = Be32(base + at), w1 = Be32(base + at + 4);
            ConvertTargets(c, w0, w1);
            if (c.keep) {  // texture bytes the loads read stay as they are: remember them
                u32 op = w0 >> 24, bits = 4u << tsiz;
                if (op == 0xFD) {
                    timg = w1;
                    tsiz = (w0 >> 19) & 3;
                    twidth = (w0 & 0xFFF) + 1;
                } else if (op == 0xF3 && timg) {  // load block: lrs + 1 texels
                    u32 bytes = (((w1 >> 12) & 0xFFF) + 1) * bits / 8;
                    Keep(c, Target(c, timg, bytes), bytes, 128);
                } else if (op == 0xF0 && timg) {  // load TLUT: count + 1 16-bit colours
                    u32 bytes = (((w1 >> 14) & 0x3FF) + 1) * 2;
                    Keep(c, Target(c, timg, bytes), bytes, 128);
                } else if (op == 0xF4 && timg) {  // load tile: rows ult..lrt of a twidth-wide image
                    u32 ult = (w0 & 0xFFF) >> 2, lrt = (w1 & 0xFFF) >> 2, row = twidth * bits / 8;
                    u32 bytes = (lrt + 1) * row;
                    Keep(c, Target(c, timg, bytes), bytes, 128);
                    (void)ult;
                }
            }
            Swap32(base + at);
            Swap32(base + at + 4);
            if (c.words) {
                c.words->insert((u32)(base + at - c.segBase));
                c.words->insert((u32)(base + at + 4 - c.segBase));
            }
            Keep(c, base + at, 8, 16);
        }
        lists++;
    }
    return lists;
}

} // namespace

int Xg2ConvertStaticDls(unsigned lo, unsigned hi, std::vector<std::pair<u8*, u32>>* keep);

extern "C" {

// a loaded file: convert its display lists; segment addresses in them refer to the file itself
int xg2_convert_dls(void* file, unsigned size) {
    std::set<u8*> done;
    Ctx c{ (u8*)file, size, &done, false, nullptr, nullptr };
    return ScanRange(c, (u8*)file, size & ~7u);
}

// the same for a file whose display lists reach their own data through one segment only (skinned models:
// segment 5 = the file, segment 8 = vertices the game builds each frame)
int xg2_convert_dls_seg(void* file, unsigned size, unsigned seg) {
    gOwnSegment = seg;
    int n = xg2_convert_dls(file, size);
    gOwnSegment = 0;
    return n;
}

// the same, leaving the first `skip` bytes (a header or index the caller has converted) alone
int xg2_convert_dls_skip(void* file, unsigned size, unsigned skip) {
    gProtectEnd = skip;
    int n = xg2_convert_dls(file, size);
    gProtectEnd = 0;
    return n;
}

// display lists in bytes [start, start + len) of a file only; segment addresses still refer to the whole file,
// and its first `skip` bytes are never data
int xg2_convert_dls_range(void* file, unsigned size, unsigned skip, unsigned start, unsigned len) {
    if (start >= size) return 0;
    if (len > size - start) len = size - start;
    std::set<u8*> done;
    Ctx c{ (u8*)file, size, &done, false, nullptr, nullptr };
    gProtectEnd = skip;
    int n = ScanRange(c, (u8*)file + start, len & ~7u);
    gProtectEnd = 0;
    return n;
}

// static data just filled from the ROM (N64 range [lo, hi)): convert the display lists in the parts that
// were copied unconverted
int xg2_convert_static_dls(unsigned lo, unsigned hi) {
    return Xg2ConvertStaticDls(lo, hi, nullptr);
}

} // extern "C"

int Xg2ConvertStaticDls(unsigned lo, unsigned hi, std::vector<std::pair<u8*, u32>>* keep) {
    std::set<u8*> done;
    Ctx c{ nullptr, 0, &done, false, nullptr, keep };
    int n = 0;
    for (unsigned i = 0; i < xg2_data_op_count; i++) {
        const XG2DataOp& op = xg2_data_ops[i];
        if ((op.kind != XG2_KIND_RAW && op.kind != 1) || op.count < 16 || op.n64 < lo || op.n64 >= hi) continue;
        // keep 8-byte alignment relative to N64 addresses
        u32 skip = (8 - (op.n64 & 7)) & 7;
        if (op.count <= skip) continue;
        n += ScanRange(c, op.pc + skip, (op.count - skip) & ~7u);
    }
    return n;
}

// relocatable module (before the game relocates it): display lists whose addresses are offsets into the
// module; reports the offsets of the words it converted so the relocation step does not swap them again
int Xg2ConvertModuleDls(u8* file, u32 size, std::set<u32>* words, std::vector<std::pair<u8*, u32>>* keep) {
    std::set<u8*> done;
    Ctx c{ file, size, &done, true, words, keep };
    gOffsetLimit = size;
    int n = ScanRange(c, file, size & ~7u);
    gOffsetLimit = 0;
    return n;
}
