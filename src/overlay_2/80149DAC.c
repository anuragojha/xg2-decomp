/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { V3 pos; V3 dir; u8 pad18[0x24 - 0x18]; } FL;
typedef struct { f32 x, y, z, x2, y2, z2; u8 pad18[0xB0 - 0x18]; s32 fB0; u8 padB4[0xD0 - 0xB4]; s32 fD0; u8 padD4[0x1E0 - 0xD4]; s32 f1E0; } SRC;
typedef struct { u8 pad0[0x3C]; f32 f3C, f40, f44; u8 pad48[0x54 - 0x48]; FL fl[8]; s32 f174; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_8016C1B8;
extern u8 D_80093A98[], D_80160570[];
void func_800567DC(f32 *, f32 *, f32 *);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(MT *, void *, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE6000000; _g->w1 = 0; }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadTextureBlock(pkt, timg, fmt, siz, sizlb, incr, shft, bytes, lineb, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, sizlb, 1, timg); gDPSetTile(pkt, fmt, sizlb, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + incr) >> shft) - 1, CALC_DXT(width, bytes)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, siz, ((((width) * lineb) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define __gsSP1Triangle_w1(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define __gsSP1Triangle_w1f(v0, v1, v2, flag) (((flag) == 0) ? __gsSP1Triangle_w1(v0, v1, v2) : ((flag) == 1) ? __gsSP1Triangle_w1(v1, v2, v0) : __gsSP1Triangle_w1(v2, v0, v1))
#define gSP2Triangles(pkt, v00, v01, v02, flag0, v10, v11, v12, flag1) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0x06, 24, 8) | __gsSP1Triangle_w1f(v00, v01, v02, flag0)); _g->w1 = __gsSP1Triangle_w1f(v10, v11, v12, flag1); }
#define gSPVertex(pkt, v, n, v0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL((n), 12, 8) | _SHIFTL((v0) + (n), 1, 7); _g->w1 = (u32)(v); }
#define gDPLoadTLUTCmd(pkt, tile, count) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF0, 24, 8); _g->w1 = _SHIFTL((tile), 24, 3) | _SHIFTL((count), 14, 10); }
#define gDPTileSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE8000000; _g->w1 = 0; }
#define gDPLoadTLUT_pal256(pkt, dram) { gDPSetTextureImage(pkt, 0, 2, 1, dram); gDPTileSync(pkt); gDPSetTile(pkt, 0, 0, 0, 256, 7, 0, 0, 0, 0, 0, 0, 0); gDPLoadSync(pkt); gDPLoadTLUTCmd(pkt, 7, 255); gDPPipeSync(pkt); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }

void func_80149DAC(SRC * P32 p, OB * P32 b, s32 idx) {
    OB *q = b;
    V3 v, w, d;
    MT m1, m2, m3;
    f32 r, a;
    s32 i, started;
    FL *e;

    started = 0;
    r = p->fB0;
    if (p->fD0 == 0 || p->f1E0 != 0) {
        return;
    }
    d.x = p->x2 - p->x;
    d.y = p->y2 - p->y;
    d.z = p->z2 - p->z;
    for (i = 0; i < 8; i++) {
        e = &q->fl[i];
        v.x = e->pos.x - p->x;
        v.y = e->pos.y - p->y;
        v.z = e->pos.z - p->z;
        if (!(v.x * v.x + v.y * v.y + v.z * v.z < r * r)) {
            continue;
        }
        if (!(0.0f < v.x * d.x + v.y * d.y + v.z * d.z)) {
            continue;
        }
        if (!started) {
            gSPDisplayList(D_80173CC0++, D_80093A98);
            switch (q->f174) {
            case 0:
                { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = 0xC0C0C0FF; }
                break;
            case 1:
                { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = 0x6060FFFF; }
                break;
            case 2:
                { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = 0xC080C0FF; }
                break;
            }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFC50FE6A; g->w1 = 0xF0FFF238; }
            gDPLoadTLUT_pal256(D_80173CC0++, D_8016C1B8 + 1024);
            gDPLoadTextureBlock(D_80173CC0++, D_8016C1B8, 2, 1, 2, 1, 1, 1, 1, 32, 32, 0, 2, 2, 0, 0, 0, 0);
            started = 1;
        }
        w = e->dir;
        func_800567DC(&w.x, &w.y, &w.z);
        func_80056E5C(&m1, i * 0.0375f + 0.85f, i * 0.0375f + 0.85f, i * 0.0375f + 0.85f);
        func_80058294(&m2, w.x, w.y, w.z, q->f3C, q->f40, q->f44);
        func_80056EA8(&m1, &m2, &m3);
        func_80056C2C(&m3, D_8017C7F0 + D_8017C118 * 128 + idx * 64, v.x, v.y, v.z);
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
        func_800567DC(&v.x, &v.y, &v.z);
        a = fabsf(w.x * v.x + w.y * v.y + w.z * v.z);
        a *= 0.75f * a * a * a * a * a;
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (u32)(a * 255.0f) | 0xFFFFFF00; }
        gSPVertex(D_80173CC0++, D_80160570, 4, 0);
        gSP2Triangles(D_80173CC0++, 0, 1, 2, 0, 0, 2, 3, 0);
        gDPPipeSync(D_80173CC0++);
    }
}