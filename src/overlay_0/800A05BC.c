/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[10]; u8 c[3]; u8 pad0D[7]; f32 f14; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017CA44, D_80173C18;

void func_800A05BC(OB * P32 o) {
    if (1.0f < o->f14) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x005049D8; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFDF6FB; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (o->c[0] << 24) | (o->c[1] << 16) | (o->c[2] << 8) | ((u32)((o->f14 - 1.0f) * 255.0f) & 0xFF); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000C00; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 0x80; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE4000000 | ((((D_8017CA44 - 1) << 2) & 0xFFF) << 12) | (((D_80173C18 - 1) << 2) & 0xFFF); g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE1000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF1000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000C00; g->w1 = 0x00080000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
    }
}