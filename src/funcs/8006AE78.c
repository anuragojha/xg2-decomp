/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { MT m[2]; } MT2;
typedef struct { u8 b[32]; } LA;
typedef struct { LA l[2]; } LA2;
typedef struct { u8 b[0x78]; } LT;
typedef struct {
    u32 f0, f4, f8, fC, f10, f14, f18;
    u8 pad1C[0x28 - 0x1C];
    u32 f28;
    u32 f2C;
} MD;
typedef struct {
    f32 x, y, z;
    f32 fC, f10, f14;
    f32 f18, f1C, f20;
    u8 pad24[0xCC - 0x24];
    f32 fCC;
} CAM;
typedef struct {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C;
    f32 f30, f34, f38, f3C, f40, f44;
    u8 pad48[0x60 - 0x48];
    f32 f60, f64, f68;
    MD *P32 f6C;
    f32 f70, f74, f78, f7C;
    u8 pad80[0xD4 - 0x80];
} SB;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118, D_8017C114, D_80091E70;
extern MT2 *P32 D_8017C7F0;
extern LA2 D_8017C1B0[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, MT *);
void func_80057B74(f32 *, f32 *, f32 *);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007A210(MT *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007ABD8(MT *, f32, f32, f32, f32 *, f32 *, f32 *);
#define DRAW(lod, md)                                                                               \
    switch (lod) {                                                                                  \
    case 0:                                                                                         \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f0; }                              \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 1].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f4; }                              \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 2].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f8; }                              \
        break;                                                                                      \
    case 1:                                                                                         \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f0; }                              \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 1].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f10; }                             \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 2].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f14; }                             \
        break;                                                                                      \
    case 2:                                                                                         \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->fC; }                              \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 1].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f10; }                             \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 2].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f14; }                             \
        break;                                                                                      \
    case 3:                                                                                         \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = s->f6C->f18; }                             \
        break;                                                                                      \
    }

void func_8006AE78(SB * P32 s, CAM * P32 cam, s32 alpha, LT * P32 lt, s32 lod) {
    MT m1;
    MT m2;
    MT m4;
    f32 v[3];
    f32 w[3];
    f32 u[3];
    MT m5;
    f32 rx, ry, rz, sc;
    s32 t5, t6;

    rx = s->f60;
    ry = s->f64;
    rz = s->f68;
    func_80058294(&m2, s->f30 - s->f3C, s->f34 - s->f40, s->f38 - s->f44, rx, ry, rz);
    func_80056ADC(&m2, &m1, s->f3C - cam->x, s->f40 - cam->y, s->f44 - cam->z);
    func_80057884(&m1, &D_8017C7F0[D_8017C118].m[D_80091E70]);
    func_80058294(&m2, s->f0 - s->fC, s->f4 - s->f10, s->f8 - s->f14, rx, ry, rz);
    func_80056ADC(&m2, &m1, s->fC - cam->x, s->f10 - cam->y, s->f14 - cam->z);
    func_80057884(&m1, &D_8017C7F0[D_8017C118 + 1].m[D_80091E70]);
    func_80058294(&m2, s->f18 - s->f24, s->f1C - s->f28, s->f20 - s->f2C, rx, ry, rz);
    func_80056ADC(&m2, &m1, s->f24 - cam->x, s->f28 - cam->y, s->f2C - cam->z);
    func_80057884(&m1, &D_8017C7F0[D_8017C118 + 2].m[D_80091E70]);
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x20000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 0xA8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)lt + 0x8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)lt + 0x18; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080C0A; g->w1 = (u32)lt + 0x28; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080F0A; g->w1 = (u32)lt + 0x38; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08120A; g->w1 = (u32)lt + 0x48; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08150A; g->w1 = (u32)lt + 0x58; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08180A; g->w1 = (u32)lt + 0x68; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC081B0A; g->w1 = (u32)lt; }
    v[0] = s->f3C - cam->x;
    v[1] = s->f40 - cam->y;
    v[2] = s->f44 - cam->z;
    w[0] = cam->f18;
    w[1] = cam->f1C;
    w[2] = cam->f20;
    func_80057B74(v, w, u);
    func_8007A6D8(&m5, &D_8017C1B0[D_8017C114].l[D_80091E70], 0.0f, 0.0f, 0.0f, u[0], u[1], u[2], cam->f18, cam->f1C, cam->f20);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08000A; g->w1 = (u32)&D_8017C1B0[D_8017C114].l[D_80091E70]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08030A; g->w1 = (u32)&D_8017C1B0[D_8017C114].l[D_80091E70] + 0x10; }
    D_8017C114++;
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB060010; g->w1 = (u32)D_80178690; }
    { Gfx *g = D_80178690++; g->w0 = 0xD7000002; g->w1 = 0x10000800; }
    func_8007A210(&m4, 0.0f, 0.0f, 0.0f, cam->fC - cam->x, cam->f10 - cam->y, cam->f14 - cam->z, cam->f18, cam->f1C, cam->f20);
    func_8007ABD8(&m4, s->f3C - cam->x, s->f40 - cam->y, s->f44 - cam->z, &w[0], &w[1], &w[2]);
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (((u32)(-(w[2] + cam->fCC) * 0.0625f) & 0xFFF) << 12); g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
    if (s->f6C->f28 != 0) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB060018; g->w1 = (u32)D_80178690; }
        { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = s->f6C->f28; }
        { Gfx *g = D_80178690++; g->w0 = 0xE8000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5000110; g->w1 = 0x07000000; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
        t5 = 0;
        t6 = -1;
        sc = 1.0f;
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        if (s->f70 > 16.0f) {
            t5 = 0x100;
        }
        if (s->f70 > 31.0f) {
            t5 = 0x200;
            t6 = 0;
            sc = 2.0f;
        }
        if (s->f70 > 47.0f) {
            t5 = 0x300;
            t6 = 1;
            sc = 4.0f;
        }
        { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = s->f6C->f2C + t5; }
        { Gfx *g = D_80178690++; g->w0 = 0xF51000C0; g->w1 = (t6 & 0xF) | 0x07010050; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x0707F400; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF50004C0; g->w1 = (t6 & 0xF) | 0x01010050; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C03C; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (((u32)(s->f74 / sc) & 0xFFF) << 12); g->w1 = 0x01000000; }
        { Gfx *g = D_80178690++; g->w0 = 0xFC113280; g->w1 = 0xFFFFFFF8; }
        { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB060020; g->w1 = (u32)D_80178690; }
        { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = s->f6C->f28; }
        { Gfx *g = D_80178690++; g->w0 = 0xE8000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5000110; g->w1 = 0x07000000; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
        t5 = 0;
        t6 = -1;
        sc = 1.0f;
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        if (s->f78 > 16.0f) {
            t5 = 0x100;
        }
        if (s->f78 > 31.0f) {
            t5 = 0x200;
            t6 = 0;
            sc = 2.0f;
        }
        if (s->f78 > 47.0f) {
            t5 = 0x300;
            t6 = 1;
            sc = 4.0f;
        }
        { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = s->f6C->f2C + t5; }
        { Gfx *g = D_80178690++; g->w0 = 0xF51000C0; g->w1 = (t6 & 0xF) | 0x07010050; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x0707F400; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF50004C0; g->w1 = (t6 & 0xF) | 0x01010050; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C03C; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (((u32)(s->f7C / sc) & 0xFFF) << 12); g->w1 = 0x01000000; }
        { Gfx *g = D_80178690++; g->w0 = 0xFC113280; g->w1 = 0xFFFFFFF8; }
        { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
    } else {
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB060010; g->w1 = (u32)D_80178690; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB060020; g->w1 = (u32)D_80178690; }
        { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB06001C; g->w1 = (u32)D_80178690; }
    if (alpha == 255) {
        Gfx *g = D_80178690++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238;
    } else {
        Gfx *g = D_80178690++; g->w0 = 0xFC1217FF; g->w1 = 0xFFFFFE38;
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
    if (alpha != 0 && alpha != 255) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x1F1A3078; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFFF238; }
        DRAW(lod, s->f6C)
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184DD8; }
    } else {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
    }
    if (alpha != 255) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (255 - alpha) & 0xFF; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC1217FF; g->w1 = 0xFFFFFE38; }
        DRAW(lod, s->f6C)
    }
    D_8017C118 += 3;
}