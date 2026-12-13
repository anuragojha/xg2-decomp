/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 pad[0x14]; s32 f14; } MN;
typedef struct { u8 pad0[0x14]; u32 btn; u8 pad18[0xC]; } PAD;
typedef struct { f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24; s32 f28; f32 f2C, f30, f34; u8 pad38[0x50 - 0x38]; s32 f50; } MP;
typedef struct { s32 f0; s32 score; u8 pad8[0x10]; u8 b18; u8 name[0x5C - 0x19]; } TE;
typedef struct { u8 pad0[0x1100]; s32 n; s32 cur; u8 pad1108[8]; TE e[1]; } GS;
extern GS D_80182EA8;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_80092CC8, D_80183FA8;
extern u8 *P32 D_8017C7F0;
extern s32 D_800E6DC8, D_800E6DCC, D_800E6DD0, D_800E6DD4, D_800E6DD8;
extern f32 D_800E1F78;
extern u8 D_800E4A94[4];
extern u32 D_800E40A0[];
extern char D_800B6E84[], D_800B6E88[], D_800B6E90[], D_800B6E98[], D_800B6E9C[], D_800B6EA0[], D_800B6EA4[];
void func_800D8100(s32 a, s32 b);
void func_800C549C(f32 *spd, f32 *ang, f32 target, s32 dir);
void func_800C5700(s32 *a0, f32 *cur, f32 target, s32 wrap);
s32 func_800C5798(void *, void *, f32, s32);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_800C0810(s32);
void func_8007B55C(void *, f32, f32, f32);
void func_80060960(Gfx *P32 *gp, s16 x, s16 y, s16 w, s16 h, s16 z, s16 s, s16 t, u32 c0, u32 c1, u32 c2, u32 c3);
void func_8006114C(Gfx *P32 *gp);
void func_8006541C(Gfx *P32 *);
s32 func_80066574(s32 arg0, u8 *fmt, ...);
s32 func_80061894(s32 a0);
s32 func_80061EA4(s32 a0, s32 a1, s32 a2);
void func_800D44E0(s32 n, s32 i, s32 *oA, s32 *cntA, s32 *listA, s32 *oB, s32 *cntB, s32 *listB, s32 *res);
void func_800D45C4(s32 *count, s32 *list, s32 thr);
#define MINF(a, b) ((a) <= (b) ? (a) : (b))

s32 func_800D64CC(PAD * P32 pad, MN * P32 m, u32 msg, MP * P32 p) {
    u32 *gp127;
    GS *g167_9;
    u16 buf[256];
    u16 name[20];
    s32 l1[8];
    s32 l2[8];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 i;
    s32 j;
    s32 k;
    s32 cur;
    s32 opp;
    s32 y;
    s32 n;
    u8 *mtx;
    f32 f;

    MP * q;
    switch (msg) {
    case 0:
        m->f14 = 0;
        for (opp = 0; opp < D_80182EA8.n; opp++) {
            if (D_80182EA8.cur < D_80182EA8.e[opp].score) {
                D_800E6DC8 = opp;
                D_800E6DCC = opp;
                break;
            }
        }
        i = 8;
        D_800E6DD4 = 0;
        D_800E6DD8 = 4;
        D_800E6DD0 = D_80183FA8;
        while (i >= D_800E6DD0) {
            i /= 2;
            D_800E6DD8--;
        }
        func_800D8100(144, m);
        return 0;
    case 15:
        p->f28 = 30;
        break;
    case 18:
        p->f8 = 0;
        p->f0 = 0;
        break;
    case 19: {
        q = p;
        f = D_800E1F78;
        if (f < 0.5f) {
            f = f * f * 2.0f;
        } else {
            f = 1.0f - (1.0f - f) * (1.0f - f) * 2.0f;
        }
        q->f50 = 0;
        q->f18 = f * 1.8f + 1.0f;
        q->f34 = f * 0.9f + 1.0f;
        break; }
    case 16:
        func_800C549C(&p->fC, &p->f0, 0.0f, 1);
        func_800C549C(&p->f10, &p->f4, 0.0f, 1);
        func_800C549C(&p->f14, &p->f8, 0.0f, 1);
        func_800C5700(&p->f28, &p->f1C, 0.0f, 1);
        func_800C5700(&p->f30, &p->f24, 0.0f, 1);
        if (D_800E6DC8 == D_800E6DCC) {
            func_800C549C(&p->f2C, &p->f20, 0.0f, -1);
            return 1;
        }
        if (func_800C5798(&p->f2C, &p->f20, (D_800E6DD4 > 0) ? 270.0f : 90.0f, -D_800E6DD4) == 0) {
            return 1;
        }
        if (p->f20 < 180.0f) {
            p->f20 += 180.0f;
        } else {
            p->f20 -= 180.0f;
        }
        do {
            D_800E6DCC = D_800E6DC8;
        } while (0);
        return 1;
    case 12:
        if (pad[D_80092CC8].btn & 0x50500) {
            if (++D_800E6DC8 >= D_800E6DD0) {
                D_800E6DC8 = 0;
            }
            D_800E6DD4 = 1;
            func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
            return 1;
        } else if (pad[D_80092CC8].btn & 0xA0A00) {
            if (--D_800E6DC8 < 0) {
                D_800E6DC8 = D_800E6DD0 - 1;
            }
            D_800E6DD4 = -1;
            func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
            return 1;
        }
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
    case 14:
        func_800C0810(7);
        return 0;
    case 6:
        mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
        func_8007B55C(mtx, 0.45f, 0.45f, 1.0f);
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)mtx; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC42FECC; g->w1 = 0xF0FFF838; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184DD8; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 0x80; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001A01; g->w1 = 0x30; }
        func_80060960(&D_80173CC0, -60, -D_800E6DD8 * 6 - 57, 60, 2, 0, 0, 0, 0xFFFFFF, 0xC0FFFFFF, 0xC0FFFFFF, 0xFFFFFF);
        func_80060960(&D_80173CC0, 0, -D_800E6DD8 * 6 - 57, 60, 2, 0, 0, 0, 0xC0FFFFFF, 0xFFFFFF, 0xFFFFFF, 0xC0FFFFFF);
        func_80060960(&D_80173CC0, -64, -D_800E6DD8 * 6 - 31, 64, 3, 0, 0, 0, 0xFFFFFF, 0xC0FFFFFF, 0xC0FFFFFF, 0xFFFFFF);
        func_80060960(&D_80173CC0, 0, -D_800E6DD8 * 6 - 31, 64, 3, 0, 0, 0, 0xC0FFFFFF, 0xFFFFFF, 0xFFFFFF, 0xC0FFFFFF);
        for (i = 0; i < D_800E6DD8; i++) {
            y = i * 24 - D_800E6DD8 * 10 + 1;
            if (i & 1) {
                func_80060960(&D_80173CC0, -128, y, 256, 24, 0, 0, 0, 0x20FFFFFF, 0x60000000, 0x60000000, 0x20FFFFFF);
            } else {
                func_80060960(&D_80173CC0, -128, y, 256, 24, 0, 0, 0, 0x60000000, 0x20FFFFFF, 0x20FFFFFF, 0x60000000);
            }
        }
        func_8006114C(&D_80173CC0);
        { Gfx *g = D_80173CC0++; g->w0 = 0xD8380002; g->w1 = 0x40; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001A01; g->w1 = 0x20; }
        break;
    case 8:
        mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
        func_8007B55C(mtx, 0.45f, 0.45f, 1.0f);
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)mtx; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = ((u32)MINF(D_800E4A94[3] * 1.75f, 255.0f) << 24) | (((u32)MINF(D_800E4A94[2] * 1.75f, 255.0f) & 0xFF) << 16) | (((u32)MINF(D_800E4A94[1] * 1.75f, 255.0f) & 0xFF) << 8) | D_800E4A94[0]; }
        do {
            func_80066574(&D_80173CC0, D_800B6E84, 16);
            g167_9 = &D_80182EA8;
        } while (0);
        for (n = 0; (*g167_9).e[D_800E6DCC].name[n] != 0; n++) {
            name[n] = (*g167_9).e[D_800E6DCC].name[n];
        }
        name[n] = 0;
        func_80066574(&D_80173CC0, D_800B6E88, 0, 0, -D_800E6DD8 * 6 - 40, 1, 1, 0xFFFFFF,
                      func_80061EA4(buf, func_80061894((D_80182EA8.cur < D_80182EA8.e[D_800E6DCC].score) ? 235 : 223), name));
        for (i = 0; i < D_800E6DD8; i++) {
            do {
                y = i * 24 - D_800E6DD8 * 10 + 16;
                func_80066574(&D_80173CC0, D_800B6E90, 2, -88, y, 1, 1, 0x808080, i + 1, 58);
                cur = D_800E6DCC;
                k = D_80182EA8.n - 2;
                func_800D44E0(D_80182EA8.n, k, &a, &b, l1, &c, &d, l2, &e);
                while (i < e) {
                    if (k < 0) {
                        break;
                    }
                    k = c;
                    for (j = 0; j < b; j++) {
                        if (l1[j] == cur) {
                            k = a;
                            break;
                        }
                    }
                    func_800D44E0(D_80182EA8.n, k, &a, &b, l1, &c, &d, l2, &e);
                }
                func_80066574(&D_80173CC0, D_800B6E98, 4, 88, y, 1, 1);
                if (k >= 0) {
                    do {
                        func_800D45C4(&b, l1, k);
                        func_800D45C4(&d, l2, k);
                        if (l1[0] == cur || l2[0] == cur) {
                            opp = (l1[0] == cur) ? l2[0] : l1[0];
                            for (n = 0; D_80182EA8.e[opp].name[n] != 0; n++) {
                                name[n] = D_80182EA8.e[opp].name[n];
                            }
                            name[n] = 0;
                            if (D_80182EA8.e[opp].score < D_80182EA8.e[cur].score) {
                                j = D_80182EA8.e[opp].b18;
                                n = j + 210;
                            } else {
                                j = D_80182EA8.e[cur].b18;
                                n = j + 214;
                            }
                            gp127 = D_800E40A0;
                            func_80066574(&D_80173CC0, D_800B6E9C, gp127[j - 1], func_80061EA4(buf, func_80061894(n), name));
                        } else {
                            func_80066574(&D_80173CC0, D_800B6EA0, 0x808080, D_800B6EA4);
                        }
                    } while (0);
                } else {
                    func_80066574(&D_80173CC0, D_800B6EA0, 0xFFFFFF, D_800B6EA4);
                }
            } while (0);
        }
        func_8006541C(&D_80173CC0);
        { Gfx *g = D_80173CC0++; g->w0 = 0xD8380002; g->w1 = 0x40; }
        break;
    }
    return 0;
}
