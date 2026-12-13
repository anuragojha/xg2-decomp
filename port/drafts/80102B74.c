/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 u, v, w, h; } CH;
extern Gfx *P32 D_80173CC0;
extern f32 D_80178694, D_8017869C;

#define _SHIFTL(v_, s_, w_) ((u32)(((u32)(v_) & ((0x01 << (w_)) - 1)) << (s_)))
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (unsigned int)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s0, t0, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt);  _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12));  _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12));  gImmp1(pkt, 0xE1, (_SHIFTL(s0, 16, 16) | _SHIFTL(t0, 0, 16)));  gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

void func_80102B74(s32 x_A, s32 y, CH * P32 c, f32 sc) { s32 x = x_A;
    s32 xh;
    s32 yh;
    s32 ds;

    xh = x + (s32)(c->w * sc);
    yh = y + (s32)(c->h * sc);
    ds = 1024.0f / sc;
    {
        s32 s0 = c->u << 5, t0 = c->v << 5;  /* read before writing the commands, as the N64 code does */

        gSPTextureRectangle(D_80173CC0++, (x << 2) * D_80178694, (y << 2) * D_8017869C, (xh << 2) * D_80178694, (yh << 2) * D_8017869C, 0, s0, t0, ds / D_80178694, ds / D_8017869C);
    }
}