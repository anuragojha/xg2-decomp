/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 c[4]; } Vtx;
extern Gfx *P32 D_80178690, *P32 D_80173CC0;
extern s32 D_80173D08, D_80178750, D_80174C20, D_80174C38, D_8017C118, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern u8 D_80181E70[], D_80182038[], D_801820B8[], D_80181E50[], D_80182188[], D_80182290[], D_80182168[];
f32 func_80079DB8(f32);
f32 func_8007B5A8(f32);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void func_80065224(Gfx *P32 *);
void func_80063F18(s32);
void func_80066574(Gfx *P32 *, char *, s32, s32, ...);
void func_80065274(Gfx *P32 *);
f32 fabsf(f32);

#define FMIN(v, hi) ((v) <= (hi) ? (v) : (hi))
#define FCLAMP(v, hi) (FMIN(v, hi) <= 0.0f ? 0.0f : FMIN(v, hi))
#define IMIN(v) ((v) < 256 ? (v) : 255)
#define ICLAMP(v) (IMIN(v) <= 0 ? 0 : IMIN(v))
#define PP(v) ((v) - 255 >= 0 ? 510 - (v) : (v))
#define COL(c) (((c) / 3 + 169) | (((c) / 3 + 169) << 8) | ((170 - (c) * 2 / 3) << 16) | 0xFF000000)
#define GFX2(p, a, b) { Gfx *g = (p)++; g->w0 = (a); g->w1 = (u32)(b); }

#define _SHIFTL(v, s, w) ((unsigned int)(((unsigned int)(v) & ((0x01 << (w)) - 1)) << (s)))
#define TRI1(a, b, c) (_SHIFTL((a) * 2, 16, 8) | _SHIFTL((b) * 2, 8, 8) | _SHIFTL((c) * 2, 0, 8))
extern char D_800E7B4C[];
void func_80108D40(void) {
    Vtx *vb;
    s32 i;
    s32 i_122;
    f32 ang, r, f, g;
    s32 c1, c2, a, c3;
    u32 col1, col2;

    vb = (Vtx *)D_80178690;
    D_80178690 = (Gfx *)(vb + 29);
    for (c1 = 0; c1 < 24; c1++) {
        ang = c1 * 3.1415927f * 2.0f / 24.0f;
        vb[c1].x = func_80079DB8(ang) * 64.0f;
        vb[c1].y = func_8007B5A8(ang) * 64.0f;
        vb[c1].z = 0;
        vb[c1].c[0] = 0;
        vb[c1].c[1] = 64;
        vb[c1].c[2] = 96;
        vb[c1].c[3] = 255;
    }
    r = (D_80173D08 & 0x1FF) / 511.0f;
    vb[24].x = func_80079DB8(D_80173D08 / 16.0f) * r * 56.0f;
    vb[24].y = func_8007B5A8(D_80173D08 / 16.0f) * r * 56.0f;
    vb[24].z = 0;
    r = FCLAMP((0.5f - fabsf(r - 0.5f)) * 4.0f, 1.0f);
    vb[24].c[0] = r * 128.0f;
    vb[24].c[1] = r * 96.0f + 64.0f;
    vb[24].c[2] = r * 64.0f + 96.0f;
    vb[24].c[3] = 255;
    vb[25].x = -56;
    vb[25].y = -15;
    vb[25].z = 0;
    vb[25].c[0] = 32;
    vb[25].c[1] = 32;
    vb[25].c[2] = 64;
    vb[25].c[3] = 0;
    vb[26].x = 0;
    vb[26].y = -10;
    vb[26].z = 0;
    vb[26].c[0] = 32;
    vb[26].c[1] = 32;
    vb[26].c[2] = 64;
    vb[26].c[3] = 0;
    vb[27].x = 0;
    vb[27].y = -15;
    vb[27].z = 0;
    vb[27].c[0] = 32;
    vb[27].c[1] = 32;
    vb[27].c[2] = 64;
    vb[27].c[3] = 192;
    vb[28].x = 56;
    vb[28].y = -15;
    vb[28].z = 0;
    vb[28].c[0] = 32;
    vb[28].c[1] = 32;
    vb[28].c[2] = 64;
    vb[28].c[3] = 0;
    r = (255 - D_80178750) / 255.0f;
    r = r * r;
    GFX2(D_80173CC0, 0xE7000000, 0);
    GFX2(D_80173CC0, 0xE3000A01, 0);
    GFX2(D_80173CC0, 0xD9FCF9FF, 0);
    GFX2(D_80173CC0, 0xDA380007, D_80181E70);
    func_8007BA28(D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64, -r * 60.0f, 0.0f, 0.0f, 1.0f, 160.0f, 120.0f, -r * 384.0f);
    GFX2(D_80173CC0, 0xDA380003, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64);
    GFX2(D_80173CC0, 0xE200001C, 0x005041C8);
    GFX2(D_80173CC0, 0xFCFFC7FF, 0xFF8E7F3F);
    GFX2(D_80173CC0, 0xFA000000, (D_80178750 * 3 / 4) & 0xFF);
    GFX2(D_80173CC0, 0x01019032, vb);
    for (c1 = 0; c1 < 24; c1 += 2) {
        GFX2(D_80173CC0, _SHIFTL(6, 24, 8) | TRI1(24, c1, c1 + 1), TRI1(24, c1 + 1, (c1 + 2) % 24));
    }
    GFX2(D_80173CC0, 0x01004008, &vb[25]);
    GFX2(D_80173CC0, 0x06000204, 0x00020406);
    GFX2(D_80173CC0, 0xE7000000, 0);
    r = -406.0f / (r * 384.0f + -406.0f);
    a = D_80178750 * 2 - 255;
    if (a < 0) {
        a = 0;
    }
    if (a >= 9) {
        func_80065224(&D_80173CC0);
        func_80063F18(0);
        c1 = ICLAMP(255 - D_80174C38);
        c1 = COL(c1);
        c2 = ICLAMP(PP(D_80174C38));
        c2 = COL(c2);
        i = ICLAMP(D_80174C38 - 255);
        if (D_80174C20 < 255) {
            func_80066574(&D_80173CC0, D_800E7B4C, 0, (s32)(r * 16.0f + 0.5f), 0xC0C0C0, a * (255 - D_80174C20) / 255,
                          159, (s32)(r * -24.0f + 120.0f + 0.5f), 2, 2, D_80182038, c1, D_80178750 * (255 - D_80174C20) / 255,
                          159, (s32)(r * 10.0f + 120.0f + 0.5f), 2, 2, D_801820B8, c2, D_80178750 * (255 - D_80174C20) / 255,
                          159, (s32)(r * 34.0f + 120.0f + 0.5f), 2, 2, D_80181E50);
        }
        if (D_80174C20 > 0) {
            i_122 = D_80174C20;
            func_80066574(&D_80173CC0, D_800E7B4C, 0, (s32)(r * 16.0f + 0.5f), 0xC0C0C0, a * i_122 / 255,
                          159, (s32)(r * -24.0f + 120.0f + 0.5f), 2, 2, D_80182188, c1, D_80178750 * i_122 / 255,
                          159, (s32)(r * 10.0f + 120.0f + 0.5f), 2, 2, D_80182290, c2, D_80178750 * i_122 / 255,
                          159, (s32)(r * 34.0f + 120.0f + 0.5f), 2, 2, D_80182168);
        }
        func_80065274(&D_80173CC0);
    }
}
