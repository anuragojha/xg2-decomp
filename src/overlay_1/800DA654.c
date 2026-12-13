/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } Vtx;
typedef struct { u8 pad[1316]; u16 tex; } SC;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091E70;
Vtx *P32 func_800639B0(u16);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define __gsSP1Triangle_w1(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define __gsSP1Triangle_w1f(v0, v1, v2, flag) (((flag) == 0) ? __gsSP1Triangle_w1(v0, v1, v2) : ((flag) == 1) ? __gsSP1Triangle_w1(v1, v2, v0) : __gsSP1Triangle_w1(v2, v0, v1))
#define TRI1(pkt, v0, v1, v2) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x05, 24, 8) | __gsSP1Triangle_w1f(v0, v1, v2, 0); _g->w1 = 0; }

void func_800DA654(SC * P32 a, s32 hi) {
    Vtx *vb = func_800639B0(a->tex);
    s32 i, j;

    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x005049D8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFDF6FB; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0xFFFF0000; }
    vb += D_80091E70 * 40;
    if (hi != 0) {
        Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 128;
    } else {
        Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 64;
    }
    for (i = 0; i < 4; i++) {
        { Gfx *g = D_80173CC0++; g->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL(16, 12, 8) | _SHIFTL(16, 1, 7); g->w1 = (u32)(vb + i * 8); }
        for (j = 0; j < 7; j++) {
            TRI1(D_80173CC0++, j, j + 9, j + 1);
            TRI1(D_80173CC0++, j, j + 8, j + 9);
        }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
}