/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 pad0[0x1108]; s32 f1108; u8 pad110C[0x16D8 - 0x110C]; s32 f16D8; } GS;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_80092B5C;
extern u8 *P32 D_8017C7F0;
extern s32 D_800E4AA0[];
extern f32 D_800E1598[], D_800E4638[];
extern u16 D_800E4678[];
extern GS D_80182EA8;
void func_8007B820(MT *, f32, f32, f32);
void func_8007B55C(MT *, f32, f32, f32);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void func_8007AC38(void *, void *, void *);
void *P32 func_800639B0(s32);
s32 func_800AE614(void *);
void func_800AE674(s32, void *, s32, s32);

void func_800B96B4(s32 idx, s32 alpha) {
    MT m1;
    MT m2;
    MT m3;
    MT m4;
    u8 *mtx;
    f32 r;
    s32 ang, k;
    void *s;

    mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    if (D_800E4AA0[idx] < 13) {
        ang = 270.0f - D_800E4638[idx];
        while (ang > 180) {
            ang -= 360;
        }
        while (ang < -180) {
            ang += 360;
        }
        ang = ((ang < 0) ? -ang : ang) * 4 - 105;
        if (ang <= 0) {
            return;
        }
        k = ang;
        if (k > 256) {
            k = 256;
        }
        alpha = alpha * k / 256;
    }
    func_8007B820(&m1, 0.0f, -6.0f, 0.0f);
    func_8007B55C(&m2, 1.0f, -0.5f, 1.0f);
    r = D_800E1598[D_800E4AA0[idx] % 13];
    if (D_800E4AA0[idx] >= 13) {
        func_8007BA28(&m3, 90.0f, 0.0f, 180.0f, r * 0.095f, 0.0f, 0.0f, 0.0f);
    } else if (D_80182EA8.f16D8 == 5 || (D_80182EA8.f16D8 == 11 && D_80182EA8.f1108 >= 3)) {
        func_8007BA28(&m3, 90.0f, 0.0f, 180.0f, r * 0.05f, 28.0f, 0.0f, 0.0f);
    } else {
        func_8007BA28(&m3, 90.0f, 0.0f, 180.0f, r * 0.065f, 24.0f, 0.0f, 0.0f);
    }
    func_8007AC38(&m1, &m2, &m4);
    func_8007AC38(&m4, &m3, mtx);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)mtx; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 128; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFBFF; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 512; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504DD8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0x6080A000 | ((alpha / 3) & 0xFF); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    s = func_800639B0(D_800E4678[D_800E4AA0[idx] % 13]);
    func_800AE674(D_800E4AA0[idx] % 13, s, ((D_80092B5C / 2) % func_800AE614(func_800639B0(D_800E4678[D_800E4AA0[idx] % 13]))) << 8, idx);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00100000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD8380002; g->w1 = 64; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0xFFFFFFFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFDFF; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 1024; }
}
