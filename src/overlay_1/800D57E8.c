/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[0x14]; s32 f14; u8 pad18[0x24 - 0x18]; } PAD;
typedef struct { s32 f0; s32 f4; s32 f8; u8 padC[0x18 - 0xC]; f32 f18; u8 pad1C[0x34 - 0x1C]; f32 f34; s32 f38; u8 pad3C[0x50 - 0x3C]; s32 f50; } FP;
typedef struct { u8 pad[0x1100]; s32 f1100; } GS;
extern GS D_80182EA8;
extern Gfx *P32 D_80173CC0, *P32 D_800E6B9C, *P32 D_800E6B98;
extern s32 D_8017C118, D_80091E70, D_80092CC8, D_80183FA8, D_8017CA44, D_80173C18;
extern u8 *P32 D_8017C7F0;
extern s32 D_800E6DA8[4];
extern s32 D_800E6DB8, D_800E6DBC;
extern s32 D_800E6BA8[4][16], D_800E6CA8[4][16];
extern f32 D_800E6DC0, D_800E6DC4, D_800E1F78;
extern u16 D_800E6BA0[2];
extern void *P32 D_800E1F48;
extern u8 D_800E1794[], D_800E4010[];
extern f32 D_80178694, D_8017869C;
void func_800D5658(s32, s32, s32, s32);
void func_800D4F98(s32, s32, s32, s32);
void func_800D54D8(s32, s32, s32, s32);
void func_800D8100();
u16 func_80063730(s32);
void func_80063878(u16);
void *P32 func_800639B0(u16);
void func_8005CCE0(s32, f32, s32, s32, s32);
void func_800C9138(void *, s32);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void func_8007B820(void *, f32, f32, f32);
void func_8006114C(Gfx *P32 *);
void func_80065224(Gfx *P32 *);
void func_80065370(Gfx *P32 *, s32);
void func_80065274(Gfx *P32 *);

#define RAW(a, b) { Gfx *_g = D_80173CC0++; _g->w0 = (a); _g->w1 = (b); }
#define RAW2(a, b) { Gfx *_g = D_800E6B9C++; _g->w0 = (a); _g->w1 = (b); }
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define CLAMPSET(dst, x, hi) { s32 _v = (x); s32 _w; if (_v > (hi)) _v = (hi); _w = (x); if (_w > (hi)) _w = (hi); if (_w <= 0) _v = 0; dst = _v; }

s32 func_800D57E8(PAD * P32 pads, void * P32 m, u32 msg, FP * P32 p) {
    s32 i;
    s32 r;
    PAD *pd;
    f32 t;
    u8 *m0, *m1;
    s32 nr;

    switch (msg) {
    case 0:
        D_800E6DB8 = 0;
        D_800E6DBC = 0;
        D_800E6DA8[3] = 0;
        D_800E6DA8[2] = 0;
        D_800E6DA8[1] = 0;
        D_800E6DA8[0] = 0;
        func_800D5658(0, 0, D_80183FA8, D_80183FA8 - 2);
        D_800E6DC0 = D_800E6BA8[D_800E6DB8][D_800E6DBC];
        D_800E6DC4 = D_800E6CA8[D_800E6DB8][D_800E6DBC];
        func_800D8100(143, m);
        for (i = 0; i < 2; i++) {
            D_800E6BA0[i] = func_80063730(0x4000);
        }
        return 0;
    case 1:
        for (i = 0; i < 2; i++) {
            func_80063878(D_800E6BA0[i]);
        }
        return 0;
    case 18:
        p->f8 = 0;
        p->f0 = 0;
        break;
    case 19:
        if (D_800E1F78 < 0.5f) {
            t = 2.0f * (D_800E1F78 * D_800E1F78);
        } else {
            t = 1.0f - 2.0f * ((1.0f - D_800E1F78) * (1.0f - D_800E1F78));
        }
        p->f38 = 0x7FF0;
        p->f50 = 0;
        p->f18 = t * 1.8f + 1.0f;
        p->f34 = 1.0f - D_800E1F78 * 0.15f;
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        func_800C9138(D_800E1794, 0);
        return 0;
    case 14:
        if (D_800E1F48 == D_800E4010) {
            func_800C9138(D_800E1F48, 1);
        }
        return 0;
    case 2:
        D_800E6DC0 = D_800E6DC0 * 0.875f + D_800E6BA8[D_800E6DB8][D_800E6DBC] * 0.125f;
        D_800E6DC4 = D_800E6DC4 * 0.875f + D_800E6CA8[D_800E6DB8][D_800E6DBC] * 0.125f;
        break;
    case 12:
        pd = pads + D_80092CC8;
        if (pd->f14 & 0x20200) {
            r = D_800E6DB8;
            if (r > 0) {
                D_800E6DB8 = r - 1;
                if (D_800E6DB8 == 0) {
                    CLAMPSET(D_800E6DBC, D_800E6DBC * 2 - (D_800E6DA8[r] * 2 - D_800E6DA8[D_800E6DB8]), D_800E6DA8[D_800E6DB8] - 1);
                } else {
                    { s32 *p = &D_800E6DBC; s32 h = D_800E6DA8[D_800E6DB8] - 1; s32 _v = *p * 2; s32 _w; if (_v > h) _v = h; _w = *p * 2; if (_w > h) _w = h; if (_w <= 0) _v = 0; *p = _v; }
                }
                func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
            }
        }
        pd = pads + D_80092CC8;
        if (pd->f14 & 0x10100) {
            r = D_800E6DB8;
            nr = r;
            if (r < 3 && D_800E6DA8[r + 1] > 0) {
                D_800E6DB8 = nr + 1;
                if (D_800E6DB8 == 1) {
                    CLAMPSET(D_800E6DBC, (D_800E6DBC + ((D_800E6DA8[D_800E6DB8] << D_800E6DB8) - D_800E6DA8[nr])) / 2, D_800E6DA8[D_800E6DB8] - 1);
                } else {
                    CLAMPSET(D_800E6DBC, D_800E6DBC / 2, D_800E6DA8[D_800E6DB8] - 1);
                }
                func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
            }
        }
        pd = pads + D_80092CC8;
        if (pd->f14 & 0x80800) {
            if (D_800E6DBC > 0) {
                D_800E6DBC--;
                func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
            }
        }
        pd = pads + D_80092CC8;
        if (pd->f14 & 0x40400) {
            if (D_800E6DBC < D_800E6DA8[D_800E6DB8] - 1) {
                D_800E6DBC++;
                func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
            }
        }
        pd = pads + D_80092CC8;
        if (pd->f14 & 0xF0F00) {
            return 1;
        }
        break;
    case 4:
        m0 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
        m1 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
        t = 1.0f - D_800E1F78;
        t = 1.0f - t * t;
        func_8007BA28(m0, 0.0f, 0.0f, 0.0f, t, 140.0f, 120.0f, 0.0f);
        func_8007B820(m1, D_800E6DC0 - 26.0f, D_800E6DC4 - 13.0f, 0.0f);
        RAW(0xDA380003, (u32)m0);
        RAW(0xDA380001, (u32)m1);
        RAW(0xE3000A01, 0);
        RAW(0xFB000000, (u32)(D_800E1F78 * 128.0f) & 0xFF);
        RAW(0xE7000000, 0);
        RAW(0xE200001C, 0x005041C8);
        RAW(0xFCFFCBFF, 0xFF967F3F);
        func_800D4F98(0, 0, D_80182EA8.f1100, D_80182EA8.f1100 - 2);
        func_8006114C(&D_80173CC0);
        D_800E6B98 = D_800E6B9C = func_800639B0(D_800E6BA0[D_80091E70]);
        func_80065224(&D_800E6B9C);
        func_80065370(&D_800E6B9C, 0);
        RAW2(0xE3000A01, 0x100000);
        RAW2(0xDE000000, 0x09000000);
        RAW2(0xFC1219FF, 0xFF17FE3F);
        func_800D54D8(0, 0, D_80182EA8.f1100, D_80182EA8.f1100 - 2);
        func_80065274(&D_800E6B9C);
        RAW2(0xE3000A01, 0);
        RAW2(0xDF000000, 0);
        RAW(0xDB060024, (u32)D_800E6B9C);
        RAW2(0xE200001C, 0x0C184240);
        RAW2(0xDF000000, 0);
        RAW(0xDE000000, (u32)D_800E6B98);
        RAW(0xE7000000, 0);
        RAW(0xE3000A01, 0x100000);
        break;
    case 5:
        m0 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
        m1 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
        t = 1.0f - D_800E1F78;
        t = 1.0f - t * t;
        func_8007BA28(m0, 0.0f, 0.0f, 0.0f, t * 1.5f, 140.0f, 120.0f, 0.0f);
        func_8007B820(m1, D_800E6DC0 - 26.0f, D_800E6DC4 - 13.0f, 0.0f);
        RAW(0xDA380003, (u32)m0);
        RAW(0xDA380001, (u32)m1);
        RAW(0xE3000A01, 0);
        RAW(0xFB000000, (u32)(D_800E1F78 * 255.0f) & 0xFF);
        RAW(0xDB060024, (u32)D_800E6B9C);
        RAW2(0xE200001C, 0x0C184E50);
        RAW2(0xDF000000, 0);
        RAW(0xED000000 | (((s32)(D_80178694 * 320.0f) & 0xFFF) << 12) | ((s32)(D_8017869C * 240.0f) & 0xFFF), (((s32)(D_80178694 * 800.0f) & 0xFFF) << 12) | ((s32)(D_8017869C * 720.0f) & 0xFFF));
        RAW(0xDE000000, (u32)D_800E6B98);
        RAW(0xE7000000, 0);
        RAW(0xE3000A01, 0x100000);
        RAW(0xED000000, (((s32)(D_8017CA44 * 4.0f) & 0xFFF) << 12) | ((s32)(D_80173C18 * 4.0f) & 0xFFF));
        break;
    }
    return 0;
}
