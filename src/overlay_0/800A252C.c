/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad[328]; f32 f148; } CM;
typedef struct { u8 pad0[10]; u8 c[4]; u8 pad0E[6]; f32 f14; } OB;
extern Gfx *P32 D_80173CC0;
extern CM *P32 D_8018D610;
extern s32 D_8018D61C, D_8018D620, D_8018D624;
extern u32 D_8018D614, D_8018D618;
extern u8 D_8017C968[];
void func_800AAEFC(s32, s32, s32, s32, f32, s32, s32, s32, s32, s32);
void func_800AAFD0(s32, s32, CM *, f32, s32, s32, s32, s32, s32);

void func_800A252C(OB * P32 o) {
    if (0.01f < o->f14) {
        if (o->c[1] < 255) {
            func_800AAEFC(o->c[0], (255 - o->c[1]) * o->f14, (s32)D_8017C968, (s32)D_8018D610, D_8018D610->f148, D_8018D61C, D_8018D620, D_8018D624, 0, 0);
        }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = D_8018D618; }
        if (o->c[3] < 255) {
            func_800AAFD0(o->c[2], (255 - o->c[3]) * o->f14, D_8018D610, D_8018D610->f148, D_8018D61C, D_8018D620, D_8018D624, 0, 0);
        }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00100000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00210405; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = D_8018D614; }
    }
}