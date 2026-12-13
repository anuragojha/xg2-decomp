/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 x, y, w, h; } VP;
extern Gfx *P32 D_80173CC0;
extern f32 D_80178694, D_8017869C;
extern void *P32 D_8017C930, *P32 D_80170870;
extern VP D_8017C9E8;

#define _SHIFTL(v, s, w) (((u32)(v) & ((0x01 << (w)) - 1)) << (s))
#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xf800) | (((g) << 3) & 0x7c0) | (((b) >> 2) & 0x3e) | ((a) & 0x1))
#define gDPFillRectangle(pkt, ulx, uly, lrx, lry) { Gfx *_g = (pkt); _g->w0 = (_SHIFTL(0xF6, 24, 8) | _SHIFTL((lrx), 14, 10) | _SHIFTL((lry), 2, 10)); _g->w1 = (_SHIFTL((ulx), 14, 10) | _SHIFTL((uly), 2, 10)); }
#define gDPSetColorImage(pkt, f, s, w, i) { Gfx *_g = (pkt); _g->w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }

void func_800A9EE8(VP * P32 vp, s32 r, s32 g_, s32 b, s32 flag) {
    s32 w;
    u32 c;

    c = (GPACK_RGBA5551(r, g_, b, 1) << 16) | GPACK_RGBA5551(r, g_, b, 1);
    if (flag == 0) {
        return;
    }
    if (vp == &D_8017C9E8) {
        w = vp->w;
    } else {
        w = 320;
    }
    w = w * D_80178694;
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00300000; }
    gDPSetColorImage(D_80173CC0++, 0, 2, w, D_8017C930);
    { Gfx *g = D_80173CC0++; g->w0 = 0xF7000000; g->w1 = 0xFFFCFFFC; }
    gDPFillRectangle(D_80173CC0++, vp->x * D_80178694, vp->y * D_8017869C, vp->x * D_80178694 + vp->w * D_80178694 - 1.0f, vp->y * D_8017869C + vp->h * D_8017869C - 1.0f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    gDPSetColorImage(D_80173CC0++, 0, 2, w, D_80170870);
    { Gfx *g = D_80173CC0++; g->w0 = 0xF7000000; g->w1 = c; }
    gDPFillRectangle(D_80173CC0++, vp->x * D_80178694, vp->y * D_8017869C, vp->x * D_80178694 + vp->w * D_80178694 - 1.0f, vp->y * D_8017869C + vp->h * D_8017869C - 1.0f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
}
