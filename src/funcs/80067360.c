/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_80173C18, D_8017CA44;

#define _SHIFTL(v, s, w) (((u32)(v) & ((0x01 << (w)) - 1)) << (s))

void func_80067360(void) {
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00300000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0F0A4000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF7000000; g->w1 = 0x00010001; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF6000000 | _SHIFTL(D_8017CA44 / 2, 14, 10) | _SHIFTL(D_80173C18 / 2, 2, 10); g->w1 = _SHIFTL(0, 14, 10) | _SHIFTL(D_80173C18 / 2 - 1, 2, 10); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF6000000 | _SHIFTL(D_8017CA44 / 2, 14, 10) | _SHIFTL(D_80173C18 / 2, 2, 10); g->w1 = _SHIFTL(D_8017CA44 / 2 - 1, 14, 10) | _SHIFTL(0, 2, 10); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF6000000 | _SHIFTL(D_8017CA44, 14, 10) | _SHIFTL(D_80173C18, 2, 10); g->w1 = _SHIFTL(D_8017CA44 / 2 - 1, 14, 10) | _SHIFTL(D_80173C18 / 2 - 1, 2, 10); }
}
