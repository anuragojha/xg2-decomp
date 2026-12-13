/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 l[2][16]; } LA;
typedef struct { void *P32 dl[3]; void *P32 alt[3]; u8 pad18[0x34 - 0x18]; f32 a[3]; f32 b[3]; f32 f4C, f50; } MD;
typedef struct { u8 pad[0x1108]; s32 f1108; u8 pad110C[0x16D8 - 0x110C]; s32 f16D8; } GS;
extern GS D_80182EA8;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118, D_8017C114, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern LA D_8017C1B0[][2];
void func_8007B820(void *, f32, f32, f32);
void func_8007B4B4(MT *, f32, f32, f32);
void func_8007B55C(MT *, f32, f32, f32);
void func_8007AC38(MT *, MT *, void *);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gSPSegment(pkt, s, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDB060000 | ((s) * 4); _g->w1 = (u32)(b); }
#define gSPEndDisplayList(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDF000000; _g->w1 = 0; }
#define gSPLookAtX(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08000A; _g->w1 = (u32)(l); }
#define gSPLookAtY(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08030A; _g->w1 = (u32)(l); }
#define gSPLookAt(pkt, la) { gSPLookAtX(pkt, la); gSPLookAtY(pkt, (u8 *)(la) + 16); }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_800B7DD8(MD * P32 o, s32 alpha) {
    MT mL;
    MT mA, mB, mC, mD, mE;
    u8 *m0, *m1, *m2;

    m0 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m1 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m2 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    func_8007B820(&mA, -(o->a[0] + o->b[0]) * 0.5f, (o->f4C + o->f50 - o->a[1] - o->b[1]) * 0.5f - 6.0f, -(o->a[2] + o->b[2]) * 0.5f);
    func_8007B4B4(&mB, -90.0f, 0.0f, 0.0f);
    func_8007B55C(&mC, 0.5f, 0.5f, -0.3333f);
    if (D_80182EA8.f16D8 == 5 || (D_80182EA8.f16D8 == 11 && D_80182EA8.f1108 >= 3)) {
        func_8007B820(&mD, -12.0f, 0.0f, 0.0f);
    } else {
        func_8007B820(&mD, -8.0f, 0.0f, 0.0f);
    }
    func_8007AC38(&mA, &mB, &mE);
    func_8007AC38(&mE, &mC, &mA);
    func_8007AC38(&mA, &mD, m2);
    func_8007B820(m0, o->a[0], o->a[1], o->a[2]);
    func_8007B820(m1, o->b[0], o->b[1], o->b[2]);
    func_8007A6D8(&mL, &D_8017C1B0[D_8017C114][D_80091E70], 160.0f, 120.0f, -406.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    gSPLookAt(D_80173CC0++, &D_8017C1B0[D_8017C114][D_80091E70]);
    D_8017C114++;
    gSPSegment(D_80173CC0++, 4, D_80178690);
    gSPSegment(D_80173CC0++, 6, D_80178690);
    gSPSegment(D_80173CC0++, 7, D_80178690);
    gSPSegment(D_80173CC0++, 8, D_80178690);
    gSPEndDisplayList(D_80178690++);
    gDPPipeSync(D_80173CC0++);
    RAW(0xD9FFFFFF, 512);
    RAW(0xD9FFFBFF, 0);
    RAW(0xD7000002, 0x80008000);
    RAW(0xE3001001, 0x8000);
    RAW(0xE3000A01, 0x00100000);
    RAW(0xE3001801, 128);
    RAW(0xE200001C, 0x0C184DD8);
    RAW(0xFC1197FF, 0xFFFFFE38);
    gDPSetPrimColor(D_80173CC0++, 0, 0, 0x60, 0x80, 0xA0, alpha / 5);
    RAW(0xDA380000, (u32)m2);
    RAW(0xDE000000, (u32)(o->alt[0] ? o->alt[0] : o->dl[0]));
    RAW(0xDA380000, (u32)m0);
    RAW(0xDE000000, (u32)(o->alt[1] ? o->alt[1] : o->dl[1]));
    RAW(0xD8380002, 64);
    RAW(0xDA380000, (u32)m1);
    RAW(0xDE000000, (u32)(o->alt[2] ? o->alt[2] : o->dl[2]));
    RAW(0xD8380002, 64);
    RAW(0xD8380002, 64);
    gDPPipeSync(D_80173CC0++);
    RAW(0xD7000002, 0xFFFFFFFF);
    RAW(0xD9FCFDFF, 0);
    RAW(0xD9FFFFFF, 1024);
    RAW(0xE3001801, 0);
}
