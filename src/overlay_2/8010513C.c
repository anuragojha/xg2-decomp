/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s32 x; s32 pad4; s32 y; } PT;
typedef struct { u8 pad0[0x3C]; s32 f3C; u8 pad40[0x28]; PT *P32 f68; u32 f6C; } HS;
typedef struct { u8 pad0[0x2E4]; s32 f2E4; s16 f2E8[(0x560 - 0x2E8) / 2]; s32 f560; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_8017C940;
extern u8 *P32 D_8017C7F0;
extern HS D_80168F18;
extern f32 D_80158A24[][3];
extern u8 D_801521F8[];
void func_800568E8(MT *, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, void *);

void func_8010513C(OB * P32 o) {
    MT m1;
    MT m2;
    s32 i;
    s32 a;
    s32 dx, dy;
    f32 s, x, y;
    f32 t, u;

    if (D_80168F18.f3C == 0) {
        return;
    }
    switch (D_80168F18.f6C) {
    case 0:
    default:
        dx = 0;
        dy = 24;
        s = 0.17f;
        y = D_80168F18.f68->y + 100;
        x = D_80168F18.f68->x + 12;
        break;
    case 2:
        dx = 12;
        dy = 0;
        s = 0.085f;
        y = D_80168F18.f68->y + 42;
        x = D_80168F18.f68->x + 8;
        break;
    case 1:
        dx = 0;
        dy = 12;
        s = 0.085f;
        y = D_80168F18.f68->y + 38;
        x = D_80168F18.f68->x + 4;
        break;
    }
    for (i = 0; i < o->f2E4; i++) {
        if (o->f2E8[i] == -1) {
            a = 255;
            D_80158A24[o->f560][i] = 180.0f;
        } else {
            t = (360 - o->f2E8[i]) * 0.0027777778f;
            if (D_8017C940 != 1) {
                u = t * 48.0f;
            } else {
                u = 0.0f;
            }
            D_80158A24[o->f560][i] += u;
            a = (1.0f - t) * 255.0f;
        }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = a | 0xFFFFFF00; }
        func_800568E8(&m1, D_80158A24[o->f560][i]);
        func_80056E5C(&m2, s, s, s);
        func_80056EA8(&m2, &m1, &m1);
        func_80056ADC(&m1, &m1, x, y, 0.0f);
        func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
        y += dy;
        x += dx;
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64); }
        D_8017C118++;
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_801521F8; }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF00; }
}
