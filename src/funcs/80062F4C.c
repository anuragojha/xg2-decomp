/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_80173C18, D_8017CA44;

#define _SHIFTL(v, s, w) (((u32)(v) & ((0x01 << (w)) - 1)) << (s))
#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xf800) | (((g) << 3) & 0x7c0) | (((b) >> 2) & 0x3e) | ((a) & 0x1))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void func_80062F4C(s32 a, s32 r, s32 g_, s32 b) {
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    if (a < 255) {
        Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x005041C8;
    } else {
        Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0F0A4000;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFDF6FB; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = _SHIFTL(r, 24, 8) | _SHIFTL(g_, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000C00; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 0x80; }
    { Gfx *g = D_80173CC0++; g->w0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL((D_8017CA44 - 1) << 2, 12, 12) | _SHIFTL((D_80173C18 - 1) << 2, 0, 12); g->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE1000000; g->w1 = _SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF1000000; g->w1 = _SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000C00; g->w1 = 0x00080000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 0; }
}
