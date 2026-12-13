/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { N64_ALIGN4_FIELD u8 col[3]; u8 pad3; u8 colc[3]; u8 pad7; s8 dir[3]; u8 padB; u8 padC[4]; } LT;
typedef struct { N64_ALIGN4_FIELD u8 col[3]; u8 pad3; u8 colc[3]; u8 pad7; } AM;
typedef struct { AM a; LT l[2]; } L2;
extern Gfx *P32 D_80173CC0;
extern f32 D_800E1F7C, D_800E1F78;
extern s32 D_8017C118, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern L2 *P32 D_80178690;
extern s32 D_800E6548;
extern L2 D_800E3EC0, D_800E3EE8;
extern s32 D_800E3F20;
extern f32 D_800E64E8;
extern s32 D_80092B5C, D_800E64EC, D_800E6554, D_800E654C, D_800E6550;
void func_8007B118(MT *, u16 *, f32, f32, f32, f32, f32);
void func_8007A210(MT *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007AC38(MT *, MT *, void *);
void func_8007B55C(MT *, f32, f32, f32);
void func_8007BA28(MT *, f32, f32, f32, f32, f32, f32, f32);
f32 func_800C541C(f32, s32);
f32 fabsf(f32);
void func_800AEDD4(void);
s32 func_800AE614(s32);
void func_800AE674(s32, s32, s32, s32);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void func_800D2638(void) {
    MT ml;
    MT mp;
    MT ms;
    MT mr;
    u16 pn;
    L2 *l;
    u8 *m0, *m1;
    s32 a, k, s;
    f32 f, t, c;

    a = (255.0f - D_800E1F7C) * (255.0f - D_800E1F7C) * 0.003921569f;
    a = a * (1.0f - (1.0f - D_800E1F78) * (1.0f - D_800E1F78));
    a = a * 2 - 255;
    m0 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m1 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    if (a <= 0) {
        return;
    }
    func_8007B118(&mp, &pn, 33.0f, 1.3333334f, 300.0f, 800.0f, 1.0f);
    func_8007A210(&ml, 160.0f, 120.0f, -406.0f, 160.0f, 120.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    func_8007AC38(&ml, &mp, m0);
    func_8007B55C(&ms, -1.0f, 1.0f, 1.0f);
    func_8007BA28(&mr, 0.0f, 0.0f, 0.0f, 0.3f, 256.0f, 288.0f, 0.0f);
    func_8007AC38(&ms, &mr, m1);
    gSPMatrix(D_80173CC0++, m0, 7);
    gSPMatrix(D_80173CC0++, m1, 3);
    RAW(0xD7000002, 0x80008000);
    RAW(0xD9FFFFFF, 0x00020200);
    RAW(0xD9FFFBFF, 0);
    RAW(0xE3000A01, 0);
    RAW(0xE3001001, 0x8000);
    l = D_80178690;
    D_80178690 = (L2 *)((u8 *)D_80178690 + 40);
    if (D_800E6548 < 0) {
        *l = D_800E3EE8;
    } else {
        *l = D_800E3EC0;
    }
    k = 180 / D_800E3F20;
    f = func_800C541C(((D_800E64E8 - 60.0f) + k) * D_800E3F20, 360);
    t = fabsf(180.0f - f) * 0.0055555557f;
    l->l[1].dir[0] = -100;
    l->l[1].dir[2] = 0;
    l->l[1].dir[1] = 90.0f - f;
    f = 1.0f - t;
    f = (MIN(f, 1.0f) <= 0.0f) ? 0.0f : MIN(f, 1.0f);
    l->l[1].col[0] = l->l[1].colc[0] = f * 255.0f;
    l->l[1].col[1] = l->l[1].colc[1] = f * 128.0f;
    l->l[1].col[2] = l->l[1].colc[2] = f * 64.0f;
    RAW(0xDB020000, 48);
    RAW(0xDC08060A, (u32)&l->l[0]);
    RAW(0xDC08090A, (u32)&l->l[1]);
    RAW(0xDC080C0A, (u32)l);
    func_800AEDD4();
    s = (D_80092B5C - D_800E64EC) * D_800E6554;
    s = s % (func_800AE614(D_800E6550) << 8);
    if (a >= 255) {
        RAW(0xE200001C, 0x00552078);
        RAW(0xFC127E24, 0xFFFFF3F9);
        func_800AE674(D_800E654C, D_800E6550, s, 0);
    } else {
        RAW(0xE200001C, 0x5F5A3078);
        RAW(0xFCFFFFFF, 0xFFFFFDFE);
        func_800AE674(D_800E654C, D_800E6550, s, 0);
        RAW(0xE7000000, 0);
        RAW(0xE200001C, 0x00504DD8);
        RAW(0xFC121A24, 0xFF37FFFF);
        RAW(0xFB000000, a & 0xFF);
        func_800AE674(D_800E654C, D_800E6550, s, 0);
    }
    func_800AEDD4();
    RAW(0xE7000000, 0);
    RAW(0xD7000002, 0xFFFFFFFF);
    RAW(0xD9FFFFFF, 1024);
    RAW(0xD9FDFDFF, 0);
}
