/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y; u8 pad8[4]; f32 fC; s32 f10; s8 f14; u8 pad15[0x28 - 0x15]; } FL;
typedef struct { u8 pad0[0x24]; FL e[4]; u8 padC4[0xD0 - 0xC4]; u8 fD0, fD1, fD2, fD3; } OB;
extern Gfx *P32 D_80173CC0;
extern u8 *P32 D_8018D740;
f32 func_800A78A8(f32, f32);
void func_800A78E8(f32, void *, f32, f32, s32, s32, s32, s32);
void func_80067D90(s32, s32, s32, s32);

#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void func_800A8030(OB * P32 o, s32 idx, s32 * P32 flag) {
    FL *e;
    u8 *tex;
    s32 a;

    e = &o->e[idx];
    tex = D_8018D740;
    if (e->f14 == 0) {
        return;
    }
    if (o->fD3 >= 2) {
        return;
    }
    if (e->f10 <= 0) {
        return;
    }
    if (*flag == 0) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000C00; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)(tex + 920); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504340; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xD9E0F9FF; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00200005; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x40004000; }
        *flag = 1;
    }
    a = MAX(0.0f, 255.0f - func_800A78A8(e->x, e->y) * 128.0f) * e->f10 * e->fC * 0.00390625f;
    func_800A78E8(-0.5f, tex + 64, e->x, e->y, a, 32, 20, idx);
    func_800A78E8(-0.2f, tex, e->x, e->y, a, 16, 8, idx);
    func_800A78E8(0.3f, tex + 384, e->x, e->y, a, 16, 17, idx);
    func_800A78E8(0.9f, tex + 520, e->x, e->y, a, 32, 25, idx);
    func_800A78E8(1.2f, tex + 64, e->x, e->y, a, 32, 20, idx);
    func_800A78E8(1.6f, tex, e->x, e->y, a, 16, 8, idx);
    if (o->fD3 == 1) {
        a = MAX(0.0f, 255.0f - func_800A78A8(e->x, e->y) * 512.0f) * e->f10 * e->fC * 0.00390625f;
        func_80067D90((o->fD0 >> 4) + 239, (o->fD1 >> 4) + 239, (o->fD2 >> 4) + 239, a);
    }
}
