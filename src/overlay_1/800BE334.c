/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern u8 D_800E1AE8[];

void func_800BE334(s32 r, s32 g_, s32 b) {
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFF9FF; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0xFFFF0000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00552220; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFEFB7D; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (r << 24) | ((g_ & 0xFF) << 16) | ((b & 0xFF) << 8) | 0xFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_800E1AE8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
}