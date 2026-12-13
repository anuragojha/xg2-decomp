/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 u, v, w, h; } CH;
extern Gfx *P32 D_80173CC0;
extern f32 D_80178694, D_8017869C;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (u32)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) {     Gfx *_g = (Gfx *)(pkt);     _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12));     _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12));     gImmp1(pkt, 0xE1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16)));     gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

void func_801029D4(s32 x, s32 y, CH * P32 c) {
    s32 u;
    s32 v;
    f32 s;
    s32 xl;
    s32 yl;
    s32 xh;
    s32 yh;

    s = 1024.0f / D_80178694;
    xl = x * D_80178694;
    yl = y * D_8017869C;
    xh = (x + c->w) * D_80178694;
    yh = (y + c->h) * D_8017869C;
    u = c->u << 5;
    v = c->v << 5;
    xl <<= 2;
    yl <<= 2;
    xh <<= 2;
    yh <<= 2;
    gSPTextureRectangle(D_80173CC0++, xl, yl, xh, yh, 0, u, v, (u32)s, (u32)(1024.0f / D_8017869C));
}
