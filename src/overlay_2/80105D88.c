/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 x, y, z, w; } P4;
typedef struct { u8 pad0[0x24]; s32 f24; u8 pad28[0x18]; s32 f40, f44; u8 pad48[0x20]; P4 *P32 f68; } HS;
typedef struct { u8 pad0[0x110]; f32 f110; u8 pad114[0x30C - 0x114]; f32 f30C; u8 pad310[8]; f32 f318; } PL;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091E74, D_80158A58;
extern HS D_80168F18;
extern u16 *P32 D_80168FB4, *P32 D_80168FB8;
extern u8 D_80158740[], D_801587D0[], D_80158690[], D_80156640[], D_80155260[];
u8 *P32 func_80061A9C(void *, s32, u32);
void func_80105D5C(u16 *, void *, s32);
void func_801035D4(void *, s32, s32, s32, s32);

void func_80105D88(PL * P32 p) {
    u16 *pal;
    f32 f;
    s32 i;
    u16 col;

    if (D_80168F18.f40 == 1) {
        pal = D_80168FB8 + D_80158A58 * 256;
        func_80061A9C(pal + 128, 0, 144);
        f = p->f110 * 0.71999997f;
        if (72.0f < f) {
            f = 72.0f;
        }
        if (D_80168F18.f24 != 0) {
            col = (D_80091E74 & 8) ? 0xF801 : 0xFFFF;
            for (i = 0; i < f; i++) {
                pal[128 + i] = col;
            }
        } else {
            func_80105D5C(pal + 128, D_80158740, f);
        }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)pal; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x073FC000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        func_801035D4(D_80156640, D_80168F18.f68->y - 101, D_80168F18.f68->w - 48, 104, 44);
    }
    if (D_80168F18.f44 == 1) {
        pal = D_80168FB4 + D_80158A58 * 256;
        func_80061A9C(pal + 96, 0, 306);
        f = p->f30C * 0.71999997f;
        if (17.0f < f) {
            if (72.0f < f) {
                f = 72.0f;
            }
            func_80105D5C(pal + 96, D_801587D0, f);
        } else {
            col = (D_80091E74 & 8) ? 0xF801 : 0xFFFF;
            for (i = 0; i < f; i++) {
                pal[96 + i] = col;
            }
        }
        f = p->f318 * 0.81f;
        if (81.0f < f) {
            f = 81.0f;
        }
        func_80105D5C(pal + 168, D_80158690, f);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)pal; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x073FC000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        func_801035D4(D_80155260, D_80168F18.f68->x, D_80168F18.f68->w - 48, 104, 44);
    }
    if (D_80168F18.f40 == 1 || D_80168F18.f44 == 1) {
        D_80158A58 = (D_80158A58 + 1) & 3;
    }
}
