/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gwords;
typedef union { Gwords words; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 pad[4]; s8 b4, b5; u8 pad6[2]; } IT;
typedef struct MN { s32 (*P32 fn)(s32, struct MN *, s32, s32, s32); u8 pad4[8]; IT *P32 items; s32 n; u8 pad14[0x10]; u16 h24, h26; u8 pad28[0x10]; s32 x38; } MN;
typedef struct { u16 w, h; u8 pad[4]; u8 data[1]; } TX;
typedef struct { u8 pad[16]; s32 off; u8 pad14[4]; } TE;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_800E498C, D_800E4990, D_800E1F88, D_800E1F70;
extern u32 D_800E1F80;
extern s32 D_800E4878[];
extern u8 *P32 D_8017C7F0;
extern f32 D_800E1F78, D_800E1F7C;
extern MN *P32 D_800E1F68;
extern MN D_800E1794, D_800E1EF0, D_800E3F10, D_800E40B8;
u8 *P32 func_800639B0(u16);
void func_800D422C(void);
void func_800C195C(s32);
void func_800C249C(s32);
void func_80062F4C(s32, s32, s32, s32);
void func_8007B118(MT *, u16 *, f32, f32, f32, f32, f32);
void func_8007A210(MT *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007AC38(MT *, MT *, void *);
void func_800C6EB8(s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, void *);

#define _SHIFTL(v, s, w) ((unsigned int)(((unsigned int)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS(txls, b) (MAX(1, ((txls) * (b) / 8)))
#define CALC_DXT(width, b) (((1 << 11) + TXL2WORDS(width, b) - 1) / TXL2WORDS(width, b))
#define gDPLoadTextureBlock8(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(0, 0, 12); _g->words.w1 = (unsigned int)(timg); } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(0, 9, 9) | _SHIFTL(0, 0, 9); _g->words.w1 = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xE6, 24, 8); _g->words.w1 = 0; } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xF3, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12)); _g->words.w1 = (_SHIFTL(7, 24, 3) | _SHIFTL((MIN((((width) * (height) + 1) >> 1) - 1, 2047)), 12, 12) | _SHIFTL(CALC_DXT(width, 1), 0, 12)); } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xE7, 24, 8); _g->words.w1 = 0; } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(1, 19, 2) | _SHIFTL((((width) * 1) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); _g->words.w1 = _SHIFTL(0, 24, 3) | _SHIFTL(pal, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xF2, 24, 8) | _SHIFTL((0), 12, 12) | _SHIFTL((0), 0, 12)); _g->words.w1 = (_SHIFTL(0, 24, 3) | _SHIFTL((((width) - 1) << 2), 12, 12) | _SHIFTL((((height) - 1) << 2), 0, 12)); } }

void func_800C8790(s32 a) {
    MT look;
    MT persp;
    u16 norm;
    f32 p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11;
    f32 t, u, v, w;
    u8 *m;
    s32 i;
    s32 flag;
    u8 *base;
    TX *tx;
    Gfx *g;

    m = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    if (D_800E498C != 0 && PC_FN(D_800E1F68->fn)(a, D_800E1F68, 26, 0, -1) == 0) {
        func_800D422C();
    }
    PC_FN(D_800E1F68->fn)(a, D_800E1F68, 4, 0, 0);
    if (D_800E1F68 != &D_800E1794) {
        for (i = 0; i < D_800E1F68->n; i++) {
            if (D_800E1F68->items[i].b4 != D_800E1F68->items[i].b5) {
                base = func_800639B0(D_800E1F68->h24);
                tx = (TX *)(base + ((TE *)base)[D_800E1F68->items[i].b4].off);
                g = (Gfx *)func_800639B0(D_800E1F68->h26) + (((D_800E1F68->n - i) % D_800E1F68->n) * ((D_800E1F68->x38 / D_800E1F68->n) * 5 + 9) + 1);
                gDPLoadTextureBlock8(g++, tx->data, 2, tx->w, tx->h, 0, 2, 2, 0, 0, 0, 0);
                D_800E1F68->items[i].b5 = D_800E1F68->items[i].b4;
            }
        }
    }
    p3 = 0.0f;
    p2 = p3;
    p1 = p2;
    p0 = p2;
    p7 = p0;
    p6 = p0;
    p8 = p0;
    p5 = p0;
    t = 1.0f - D_800E1F78;
    p9 = 1.0f;
    p4 = p9;
    t = t * t;
    if (D_800E4990 != 0) {
        p2 = t * 180.0f;
        p5 = p6 = t * 90.0f;
        p4 = t * 2.4f + p9;
        p9 -= t;
    } else {
        switch (D_800E1F80) {
        case 0:
            p1 = -t * 90.0f;
            p5 = t * 90.0f;
            p7 = t * 180.0f;
            break;
        case 1:
            p0 = t * 90.0f;
            p2 = t * 180.0f;
            p6 = -t * 90.0f;
            p7 = -t * 180.0f;
            break;
        case 2:
            p0 = t * 90.0f;
            if (D_800E1F88 != 0) {
                p1 = -t * 180.0f;
            } else {
                p1 = t * 180.0f;
            }
            p6 = -t * 90.0f;
            break;
        case 3:
            p1 = -t * 90.0f;
            p2 = p5 = t * 90.0f;
            if (D_800E1F88 != 0) {
                p6 = t * 180.0f;
            } else {
                p6 = -t * 180.0f;
            }
            p7 = -t * 180.0f;
            break;
        case 4:
            break;
        }
        if (D_800E1F88 != 0) {
            p0 = -p0;
            p1 = -p1;
            p2 = -p2;
            p6 = -p6;
            p7 = -p7;
            p5 = -p5;
        }
    }
    if (D_800E1F7C != 0.0f) {
        t = D_800E1F7C * (1.0f / 255.0f);
        p3 -= t * 240.0f;
        p8 -= t * 320.0f;
        if (D_800E1F68 == &D_800E1EF0) {
            p2 += t * 60.0f;
            p7 -= t * 180.0f;
        } else {
            p2 += t * 180.0f;
            p7 -= t * 360.0f;
        }
    }
    p4 *= 0.975f;
    p9 *= 0.975f;
    v = D_800E1F7C;
    w = 255.0f - v;
    p10 = (w * 140.0f + v * 160.0f) * (1.0f / 255.0f);
    p11 = (w * 122.0f + v * 120.0f) * (1.0f / 255.0f);
    if (D_800E1F68 == &D_800E3F10 || D_800E1F68 == &D_800E40B8) {
        flag = 1;
    } else {
        flag = 0;
        func_800C195C(flag);
    }
    func_8007B118(&persp, &norm, 33.0f, 1.3333334f, MAX(256.0f - D_800E1F7C, 1.0f), 1024.0f, 1.0f);
    func_8007A210(&look, 160.0f, 120.0f, -406.0f, 160.0f, 120.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    func_8007AC38(&look, &persp, m);
    { Gfx *gg = D_80173CC0++; gg->words.w0 = 0xDA380007; gg->words.w1 = (u32)m; }
    func_800C249C(a);
    if (PC_FN(D_800E1F68->fn)(a, D_800E1F68, 22, 0, -1) != 0) {
        for (i = 0; i < 4; i++) {
            if (PC_FN(D_800E1F68->fn)(a, D_800E1F68, 22, 0, i) != 0) {
                func_800C6EB8(a, i, 1, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, m);
                { Gfx *gg = D_80173CC0++; gg->words.w0 = 0xDA380007; gg->words.w1 = (u32)m; }
            }
        }
    } else {
        func_800C6EB8(a, 0, 0, p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, m);
    }
    if (flag != 0) {
        func_800C195C(flag);
    }
    if (D_800E1F7C > 128.0f && D_800E1F68 == &D_800E1794) {
        func_80062F4C((D_800E1F7C - 128.0f) * 2.0f, 0, 0, 0);
    }
    for (i = 0; i < D_800E1F70; i++) {
        D_800E4878[i]++;
    }
}
