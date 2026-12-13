/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017CA44, D_80173C18;
extern void *P32 D_8017C930, *P32 D_80170870;

void func_800BE498(s32 c) {
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00300000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFF100000 | ((D_8017CA44 - 1) & 0xFFF); g->w1 = (u32)D_8017C930; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF7000000; g->w1 = ((c << 2) << 16) | (c << 2); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF6000000 | (((D_8017CA44 - 1) & 0x3FF) << 14) | (((D_80173C18 - 1) & 0x3FF) << 2); g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFF100000 | ((D_8017CA44 - 1) & 0xFFF); g->w1 = (u32)D_80170870; }
}