/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { MT m[2]; } MT2;
typedef struct { u8 b[32]; } LA;
typedef struct { LA l[2]; } LA2;
typedef struct { u8 b[0x78]; } LT;
typedef struct {
    u32 f0, f4, f8, fC, f10, f14, f18;
    u8 pad1C[0x2C - 0x1C];
    u32 f2C;
    u32 f30;
    f32 f34, f38, f3C, f40, f44, f48;
    u8 pad4C[0x78 - 0x4C];
    f32 f78;
    u8 pad7C[4];
    f32 f80;
} MD;
typedef struct {
    f32 x, y, z;
    f32 fC, f10, f14;
    f32 f18, f1C, f20;
    u8 pad24[0xCC - 0x24];
    f32 fCC;
} CAM;
typedef struct {
    f32 f0, f4, f8;
    MD *P32 fC;
    f32 x, y, z;
    f32 f1C, f20, f24;
    u8 pad28[0x34 - 0x28];
    f32 f34, f38, f3C;
    f32 f40, f44, f48;
    s32 f4C, f50, f54;
    u8 pad58[0x64C - 0x58];
    s32 f64C;
    u8 pad650[0x668 - 0x650];
} PL;
typedef struct { u8 pad0[8]; s32 f8; } TI;
typedef struct { u8 pad0[0x16F8]; TI *P32 f16F8[8]; } GS;
extern PL D_80170880[];
extern GS D_80182EA8;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118, D_8017C114, D_80091E70;
extern u32 *P32 D_80173C70;
extern MT2 *P32 D_8017C7F0;
extern LA2 D_8017C1B0[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, MT *);
void func_800576FC(MT *, f32 *, f32 *);
void func_80057B74(f32 *, f32 *, f32 *);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007A210(MT *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007ABD8(MT *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_8007BA28(MT *, f32, f32, f32, f32, f32, f32, f32);
void func_800AE674(s32, s32, s32, s32);

#define DRAW(lod, md)                                                                               \
    switch (lod) {                                                                                  \
    case 0:                                                                                         \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f0; }                              \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 1].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f4; }                              \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 2].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f8; }                              \
        break;                                                                                      \
    case 1:                                                                                         \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f0; }                              \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 1].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f10; }                             \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 2].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f14; }                             \
        break;                                                                                      \
    case 2:                                                                                         \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->fC; }                              \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 1].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f10; }                             \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 2].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f14; }                             \
        break;                                                                                      \
    case 3:                                                                                         \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; } \
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = p->fC->f18; }                             \
        break;                                                                                      \
    }

void func_80069A60(PL * P32 p, CAM * P32 cam, s32 alpha, LT * P32 lt, f32 a4, f32 a5, s32 lod, s32 idx) {
    MT m1;
    MT m2;
    MT m3;
    MT m4;
    f32 v[3];
    f32 w[3];
    f32 u[3];
    MT m5;
    f32 rx, ry, rz, k, x, y, z, sc;
    MD *md;
    s32 t5, t6;
    u32 rm;

    rx = p->f40;
    ry = p->f44;
    rz = p->f48;
    func_80058294(&m2, p->x - p->f34, p->y - p->f38, p->z - p->f3C, rx, ry, rz);
    func_80056ADC(&m2, &m1, p->f34 - cam->x, p->f38 - cam->y, p->f3C - cam->z);
    func_80057884(&m1, &D_8017C7F0[D_8017C118].m[D_80091E70]);
    v[0] = p->fC->f78;
    v[1] = 0.0f;
    v[2] = p->fC->f80;
    func_800576FC(&m2, v, w);
    func_80058294(&m3, w[0] + p->f34 - p->f1C, w[1] + p->f38 - p->f20, w[2] + p->f3C - p->f24, rx, ry, rz);
    func_80058294(&m2, p->x - p->f1C, p->y - p->f20, p->z - p->f24, rx, ry, rz);
    func_80056ADC(&m2, &m1, p->x - cam->x, p->y - cam->y, p->z - cam->z);
    func_80057884(&m1, &D_8017C7F0[D_8017C118 + 1].m[D_80091E70]);
    func_80056ADC(&m3, &m1, p->f1C - cam->x, p->f20 - cam->y, p->f24 - cam->z);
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
    v[0] = p->f1C - cam->x;
    v[1] = p->f20 - cam->y;
    v[2] = p->f24 - cam->z;
    w[0] = cam->f18;
    w[1] = cam->f1C;
    w[2] = cam->f20;
    func_80057B74(v, w, u);
    func_8007A6D8(&m5, &D_8017C1B0[D_8017C114].l[D_80091E70], 0.0f, 0.0f, 0.0f, u[0], u[1], u[2], cam->f18, cam->f1C, cam->f20);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08000A; g->w1 = (u32)&D_8017C1B0[D_8017C114].l[D_80091E70]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08030A; g->w1 = (u32)&D_8017C1B0[D_8017C114].l[D_80091E70] + 0x10; }
    D_8017C114++;
    md = p->fC;
    if (p->fC->f0 == 0) {
        k = 0.5f;
        x = (p->fC->f34 - p->fC->f40) * k;
        y = (p->fC->f38 - p->fC->f44) * k;
        z = (p->fC->f3C - p->fC->f48) * k;
        switch (D_80170880[idx].f64C) {
        case 0:
            y -= 16.0f;
            break;
        case 1:
            y -= 16.0f;
            z += 64.0f;
            break;
        }
        func_8007BA28(&D_8017C7F0[D_8017C118 + 1].m[D_80091E70], 180.0f, 180.0f, 0.0f, 0.2f, x, y, z);
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)&D_8017C7F0[D_8017C118 + 1].m[D_80091E70]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        if (alpha != 0) {
            if (alpha < 255) {
                { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC81049D8; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xFC121BFF; g->w1 = 0xFFFFFE38; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = ~alpha & 0xFF; }
                { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
                func_800AE674(D_80182EA8.f16F8[idx]->f8 % 13, p->f4C, p->f50, idx);
            }
        } else {
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
            func_800AE674(D_80182EA8.f16F8[idx]->f8 % 13, p->f4C, p->f50, idx);
        }
    } else {
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB060010; g->w1 = (u32)D_80178690; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        if (p->f54 >= 13) {
            Gfx *g = D_80173CC0++; g->w0 = 0xDB060020; g->w1 = D_80173C70[p->f54 - 13];
        }
        { Gfx *g = D_80178690++; g->w0 = 0xD7000002; g->w1 = 0x10000800; }
        func_8007A210(&m4, 0.0f, 0.0f, 0.0f, cam->fC - cam->x, cam->f10 - cam->y, cam->f14 - cam->z, cam->f18, cam->f1C, cam->f20);
        func_8007ABD8(&m4, p->f0 - cam->x, p->f4 - cam->y, p->f8 - cam->z, &w[0], &w[1], &w[2]);
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (((u32)(-(w[2] + cam->fCC) * 0.0625f) & 0xFFF) << 12); g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB060018; g->w1 = (u32)D_80178690; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        if (p->fC->f2C != 0) {
            { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = p->fC->f2C; }
            { Gfx *g = D_80178690++; g->w0 = 0xE8000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5000110; g->w1 = 0x07000000; }
            { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
            t5 = 0;
            t6 = -1;
            sc = 1.0f;
            { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
            if (a5 > 16.0f) {
                t5 = 0x100;
            }
            if (a5 > 31.0f) {
                t5 = 0x200;
                t6 = 0;
                sc = 2.0f;
            }
            if (a5 > 47.0f) {
                t5 = 0x300;
                t6 = 1;
                sc = 4.0f;
            }
            { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = p->fC->f30 + t5; }
            { Gfx *g = D_80178690++; g->w0 = 0xF51000C0; g->w1 = (t6 & 0xF) | 0x07010050; }
            { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x0707F400; }
            { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF50004C0; g->w1 = (t6 & 0xF) | 0x01010050; }
            { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C03C; }
            { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (((u32)(a4 / sc) & 0xFFF) << 12); g->w1 = 0x01000000; }
            { Gfx *g = D_80178690++; g->w0 = 0xFC113280; g->w1 = 0xFFFFFFF8; }
        }
        { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB06001C; g->w1 = (u32)D_80178690; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        if (alpha == 255) {
            Gfx *g = D_80178690++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238;
        } else {
            Gfx *g = D_80178690++; g->w0 = 0xFC1217FF; g->w1 = 0xFFFFFE38;
        }
        { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
        switch (lod) {
        case 3:
            lod = 2;
        case 2:
            if (p->fC->fC == 0) {
                lod = 1;
            }
        case 1:
            if (p->fC->f10 == 0) {
                lod = 0;
            }
            break;
        case 0:
            break;
        }
        if (alpha != 0 && alpha != 255) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x1F1A3078; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFFF238; }
            DRAW(lod, p->fC)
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
            DRAW(lod, p->fC)
        }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    D_8017C118 += 3;
}
