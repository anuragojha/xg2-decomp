/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z, ax, ay, az, ux, uy, uz; u8 pad24[0x1E4 - 0x24]; s32 f1E4; } CAM;
typedef struct { f32 x, y, z; u8 pad0C[0x340 - 0xC]; f32 f340, f344, f348; u8 pad34C[0x558 - 0x34C]; s32 f558; u8 pad55C[0x648 - 0x55C]; f32 f648; } PL;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093D58[], D_80093E60[];
f32 sqrtf(f32);
f32 fabsf(f32);
f32 func_8007B5A8(f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, void *);

void func_800693BC(PL * P32 p, CAM * P32 cam) {
    MT m1;
    MT m2;
    MT m3;
    s32 i, a;
    f32 ph, d, s, t;
    s32 mask;

    if (p->f648 == 0.0f) {
        return;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FEF9FF; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184DD8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFDF638; }
    for (i = 0; i < 2; i++) {
        ph = ((D_80091E74 + i * 64) & 127) * 0.0078740157f;
        d = ph - 0.5f;
        a = (0.5f - fabsf(d)) * (255 - p->f558) * 0.33333334f;
        if (ph < 0.5f) {
            ph = ph * 0.5f + sqrtf(ph + ph) * 0.25f;
        } else {
            ph = (0.5f - sqrtf(1.0f - (d + d)) * 0.25f) + ph * 0.5f;
        }
        ph *= 3.0f;
        t = ph * 8.0f;
        func_80056E5C(&m1, (p->f648 + p->f648) * ph, (p->f648 + p->f648) * ph, p->f648 * t);
        func_80058294(&m2, cam->ax - cam->x, cam->ay - cam->y, cam->az - cam->z, cam->ux, cam->uy, cam->uz);
        func_80056EA8(&m1, &m2, &m3);
        func_80056ADC(&m3, &m1, p->x - cam->x, p->y - cam->y, p->z - cam->z);
        func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xA0C0E000 | ((u32)(p->f648 * a) & 0xFF); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093D58; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C1849D8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFB9FF; g->w1 = 0xFFFDFE38; }
    func_80056E5C(&m1, 1.5f, 1.5f, 2.0f);
    func_80058294(&m2, p->f340, p->f344, p->f348, cam->ux, cam->uy, cam->uz);
    func_80056EA8(&m1, &m2, &m3);
    func_80056ADC(&m3, &m1, p->x - cam->x, p->y - cam->y, p->z - cam->z);
    func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xA0C0E000 | ((u32)(p->f648 * ((func_8007B5A8(D_80091E74 * 0.065449849f) + 1.0f) * 24.0f + 24.0f)) & (mask = 0xFF)); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093E60; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238; }
    if (cam->f1E4 != 0) {
        Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00010200;
    } else {
        Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00010400;
    }
}
