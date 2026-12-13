/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 l[2][16]; } LA;
typedef struct { u8 col[3]; u8 pad1; u8 colc[3]; u8 pad2; } AL;
typedef struct { u8 col[3]; u8 pad1; u8 colc[3]; u8 pad2; s8 dir[3]; u8 pad3; u8 pad4[4]; } DL;
typedef struct { AL a; DL l[2]; } L2;
typedef struct { void *P32 dl[3]; u8 padC[0x2C - 0xC]; void *P32 tex0; void *P32 tex1; f32 a[3]; f32 b[3]; f32 f4C, f50; } MD;
typedef struct { u8 pad[0x1108]; s32 f1108; u8 pad110C[0x16D8 - 0x110C]; s32 f16D8; } GS;
extern GS D_80182EA8;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118, D_8017C114, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern LA D_8017C1B0[][2];
extern f32 D_800E0090, D_800E0094, D_800E0098;
void func_8007B820(void *, f32, f32, f32);
void func_8007BA28(MT *, f32, f32, f32, f32, f32, f32, f32);
void func_8007AC38(MT *, MT *, void *);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gSPSegment(pkt, s, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDB060000 | ((s) * 4); _g->w1 = (u32)(b); }
#define gSPEndDisplayList(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDF000000; _g->w1 = 0; }
#define gSPLookAtX(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08000A; _g->w1 = (u32)(l); }
#define gSPLookAtY(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08030A; _g->w1 = (u32)(l); }
#define gSPLookAt(pkt, la) { gSPLookAtX(pkt, la); gSPLookAtY(pkt, (u8 *)(la) + 16); }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define RAWL(w0_, w1_) { Gfx *_g = D_80178690++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_800B83D4(MD * P32 o, s32 alpha, s32 env) {
    MT mL;
    MT mA, mB;
    L2 *L;
    u8 *m0, *m1, *m2;

    m0 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m1 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m2 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    L = (L2 *)D_80178690;
    D_80178690 = (Gfx *)((u8 *)L + sizeof(L2));
    L->a.col[0] = L->a.colc[0] = D_800E0090 * 10.0f;
    L->a.col[1] = L->a.colc[1] = D_800E0094 * 10.0f;
    L->a.col[2] = L->a.colc[2] = D_800E0098 * 60.0f;
    L->l[0].col[0] = L->l[0].colc[0] = D_800E0090 * 255.0f;
    L->l[0].col[1] = L->l[0].colc[1] = D_800E0094 * 255.0f;
    L->l[0].col[2] = L->l[0].colc[2] = D_800E0098 * 255.0f;
    L->l[0].dir[0] = -90;
    L->l[0].dir[2] = 90;
    L->l[0].dir[1] = 0;
    L->l[1].col[0] = L->l[1].colc[0] = D_800E0090 * 32.0f;
    L->l[1].col[1] = L->l[1].colc[1] = D_800E0094 * 32.0f;
    L->l[1].col[2] = L->l[1].colc[2] = D_800E0098 * 32.0f;
    L->l[1].dir[0] = 90;
    L->l[1].dir[1] = 90;
    L->l[1].dir[2] = 0;
    func_8007B820(&mA, -(o->a[0] + o->b[0]) * 0.5f, (o->f4C - o->a[1] >= o->f50 - o->b[1]) ? o->f4C - o->a[1] : o->f50 - o->b[1], -(o->a[2] + o->b[2]) * 0.5f);
    if (D_80182EA8.f16D8 == 5 || (D_80182EA8.f16D8 == 11 && D_80182EA8.f1108 >= 3)) {
        func_8007BA28(&mB, -90.0f, 0.0f, 0.0f, 0.5f, -12.0f, 0.0f, 0.0f);
    } else {
        func_8007BA28(&mB, -90.0f, 0.0f, 0.0f, 0.5f, -8.0f, 0.0f, 0.0f);
    }
    func_8007AC38(&mA, &mB, m0);
    func_8007B820(m1, o->a[0], o->a[1], o->a[2]);
    func_8007B820(m2, o->b[0], o->b[1], o->b[2]);
    func_8007A6D8(&mL, &D_8017C1B0[D_8017C114][D_80091E70], 160.0f, 120.0f, -406.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    gSPLookAt(D_80173CC0++, &D_8017C1B0[D_8017C114][D_80091E70]);
    D_8017C114++;
    gSPSegment(D_80173CC0++, 4, D_80178690);
    gSPSegment(D_80173CC0++, 6, D_80178690);
    gSPSegment(D_80173CC0++, 7, D_80178690);
    gSPSegment(D_80173CC0++, 8, D_80178690);
    gSPEndDisplayList(D_80178690++);
    gDPPipeSync(D_80173CC0++);
    RAW(0xD9FFFFFF, 0x30400);
    RAW(0xD7000002, 0x80008000);
    RAW(0xE3001001, 0x8000);
    RAW(0xF8000000, 0xFF);
    RAW(0xDB080000, 0x058EFB8F);
    RAW(0xE3000A01, 0x00100000);
    RAW(0xFB000000, (_SHIFTL(env, 24, 8) | _SHIFTL(env, 16, 8) | _SHIFTL(env, 8, 8) | _SHIFTL(alpha, 0, 8)));
    RAW(0xDB020000, 0x30);
    RAW(0xDC08060A, (u32)&L->l[0]);
    RAW(0xDC08090A, (u32)&L->l[1]);
    RAW(0xDC080C0A, (u32)&L->a);
    RAW(0xDA380000, (u32)m0);
    if (alpha < 255) {
        RAW(0xE200001C, 0x1F1A3078);
        RAW(0xFCFFFFFF, 0xFFFFF238);
        RAW(0xDE000000, (u32)o->dl[0]);
        RAW(0xDA380000, (u32)m1);
        RAW(0xDE000000, (u32)o->dl[1]);
        RAW(0xD8380002, 64);
        RAW(0xDA380000, (u32)m2);
        RAW(0xDE000000, (u32)o->dl[2]);
        RAW(0xD8380002, 64);
    }
    gSPSegment(D_80173CC0++, 6, D_80178690);
    gSPSegment(D_80173CC0++, 8, D_80178690);
    if (o->tex0 != 0) {
        RAWL(0xFD100000, (u32)o->tex0);
        RAWL(0xE8000000, 0);
        RAWL(0xF5000110, 0x07000000);
        RAWL(0xE6000000, 0);
        RAWL(0xF0000000, 0x0703C000);
        RAWL(0xE7000000, 0);
        RAWL(0xFD100000, (u32)o->tex1);
        RAWL(0xF51000C0, 0x0701005F);
        RAWL(0xE6000000, 0);
        RAWL(0xF3000000, 0x0707F400);
        RAWL(0xE7000000, 0);
        RAWL(0xF50004C0, 0x0101005F);
        RAWL(0xF2000000, 0x0107C03C);
        RAWL(0xFC111A04, 0xFFFFFFF8);
    }
    gSPEndDisplayList(D_80178690++);
    gSPSegment(D_80173CC0++, 7, D_80178690);
    RAWL(0xFC121AC5, 0xF0FFFE38);
    gSPEndDisplayList(D_80178690++);
    if (alpha < 255) {
        RAW(0xE200001C, 0xC8104DD8);
    } else {
        RAW(0xE200001C, 0xC8113078);
    }
    RAW(0xFC121AC5, 0xF0FFFE38);
    RAW(0xDE000000, (u32)o->dl[0]);
    RAW(0xDA380000, (u32)m1);
    RAW(0xDE000000, (u32)o->dl[1]);
    RAW(0xD8380002, 64);
    RAW(0xDA380000, (u32)m2);
    RAW(0xDE000000, (u32)o->dl[2]);
    RAW(0xD8380002, 64);
    RAW(0xD8380002, 64);
    gDPPipeSync(D_80173CC0++);
    RAW(0xD7000002, 0xFFFFFFFF);
    RAW(0xD9FCFFFF, 0);
}
