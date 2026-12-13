/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { MT m[2]; } MT2;
typedef struct { u8 pad0[4]; s32 f4; s32 f8; u8 padC[9]; u8 name[1]; } PR;
typedef struct {
    PR *P32 f0;
    s32 f4, f8, fC;
    f32 f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34;
    f32 f38, f3C, f40, f44, f48, f4C, f50, f54, f58, f5C;
    s32 f60, f64, f68, f6C, f70, f74;
} PN;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; s32 f14; u8 pad18[0x24 - 0x18]; } PAD;
typedef struct MN { s32 (*P32 cb)(PAD *, struct MN *, s32, s32, s32); s32 f4; u8 pad8[8]; s32 f10; s32 f14[4]; } MN;
typedef struct {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20;
    s32 f24;
    f32 f28;
    s32 f2C;
    f32 f30, f34;
    s32 f38, f3C;
    f32 f40, f44, f48, f4C;
} FP;
typedef struct { s32 v[6]; } S6;
typedef struct { u8 pad0[0xD8]; S6 fD8; u8 padF0[0x138 - 0xF0]; S6 f138; u8 pad150[0x1E0 - 0x150]; S6 f1E0; } SM;
typedef struct { u8 pad0[4]; f32 f4; u8 pad8[0x38 - 8]; } OBJ;
typedef struct {
    u8 pad0[0xB0C];
    s32 fB0C, fB10;
    u8 padB14[0xB24 - 0xB14];
    s32 fB24[3];
    u8 padB30[8];
    s32 fB38[13];
    u8 padB6C[0x1108 - 0xB6C];
    s32 f1108;
    u8 pad110C[0x16D8 - 0x110C];
    s32 f16D8;
    u8 pad16DC[0x16E8 - 0x16DC];
    s32 f16E8;
    u8 pad16EC[4];
    s32 f16F0;
    u8 pad16F4[4];
    PR *P32 f16F8[4];
} GS;
extern GS D_80182EA8;
extern PN D_800E4448[4];
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118, D_80091E70, D_80092CC4, D_80092CC8, D_80092B5C, D_80092B8C, D_80184580, D_80184594, D_80173D08;
extern MT2 *P32 D_8017C7F0;
extern s32 D_800E4694, D_80090CF8, D_800E4630, D_800E0084, D_800E4628, D_800E4634, D_800E462C, D_800E0088;
extern f32 D_800E008C, D_800E1F78, D_800E0090, D_800E0094, D_800E0098, D_800E009C;
extern f32 D_800E4638[4], D_800E4648[4], D_800E4658[5];
extern s32 D_800DFF80[]; /* bike stats 0-9, read with lw + cvt.s.w */
extern u16 D_800E466C, D_800E466E, D_800E4670, D_800E4672, D_800E4674, D_800E4676;
extern u16 D_800E4678[13];
extern s32 D_800E4698, D_800E469C, D_800E46A0, D_800E4A9C, D_800E4AC0;
extern s32 D_800E4AA0[4], D_800E4AB0[4];
extern s32 D_801822E0[26], D_80181FD0[26];
extern u8 D_80182280[13], D_80181F00[13];
extern u8 D_800E4AC8[], D_800E6480[];
extern u8 *P32 D_800E1F6C, *P32 D_800E1F48;
extern u8 D_800E3F10[], D_800E1840[], D_800E4064[];
extern OBJ D_800E1654[4];
extern OBJ D_800E1734;
extern u8 D_800B56CC[], D_800B56D4[], D_800B56E4[], D_800B56E8[], D_800B56F8[];
extern u8 D_80181EB0[];
f32 fabsf(f32);
u16 func_80063B0C(s32);
s32 func_800639B0(u16 i);
void func_80063878(u16);
void func_8007BD08(u8 *, s32, void (*)(), s32, u8 *, s32);
void func_8007D0E8(u8 *);
void func_800BA414();
void func_800B7564(s32, s32);
void func_800B7308(s32 idx, s32 all);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_800C3A10(OBJ *);
void func_800BA184(MN *);
void func_800C549C(f32 *spd, f32 *ang, f32 target, s32 dir);
void func_800C5700(s32 *a0, f32 *cur, f32 target, s32 wrap);
s32 func_800C5798(void *, void *, f32, s32);
void func_800C9138(u8 *, s32);
void func_800D8100(s32 a, s32 b);
void func_800DAC0C(s32, s32, s32, s32, s32, s32, s32, s32);
void func_800DAD08(void);
void func_800DF36C(s32, s32, s32, s32);
void func_8005FF44(s32);
void func_800AEDD4(void);
void func_800B7DD8(s32, s32);
void func_800B96B4(s32 idx, s32 alpha);
void func_800B83D4(s32, s32, s32, s32);
void func_800B91E8(s32 idx, s32 unused, s32 fade);
void func_800B766C(s32 a, s32 b, s32 idx);
void func_80065224(G *P32 *a0);
void func_80065274(G *P32 *a0);
void func_80065370(Gfx *P32 *, s32);
void func_8006541C(Gfx *P32 *);
s32 func_80061894(s32 a0);
s32 func_80066574(s32 arg0, u8 *fmt, ...);
void func_8007B820(MT *, f32, f32, f32);
void func_800B9024(s32 ch, f32 x, f32 y, s32 a);
void func_800B9C88(Gfx *, s32, s32, s32);
void func_80073368(Gfx *P32 *);
void func_800733A8(G *P32 *gfx);
void func_800733EC(Gfx *P32 *, s32);
void func_80074E6C(Gfx *P32 *, SM *, s32, s32, s32, s32);

#define MODE5 (D_80182EA8.f16D8 == 5 || (D_80182EA8.f16D8 == 11 && D_80182EA8.f1108 >= 3))
#define LERP(f, g) if (PNX.f8 != 0) { PNX.f = PNX.f * 0.85f + PNX.g * 0.15f; } else { PNX.f = PNX.f * 0.92f + PNX.g * 0.08f; }
#define UP(v, n) PNX.v = (255 - PNX.v >= (n)) ? PNX.v + (n) : 255;
#define DOWN(v, n) PNX.v = (PNX.v >= (n)) ? PNX.v - (n) : 0;
#define PNX D_800E4448[i]
#define MINF(a, b) ((a) <= (b) ? (a) : (b))
#define CLAMPF(x, hi) ((MINF(x, hi) <= 0.0f) ? 0 : (s32)MINF(x, hi))
#define CLAMP255(x) ((((x) < 256 ? (x) : 255) <= 0) ? 0 : ((x) < 256 ? (x) : 255))
#define EASE(f) (((f) < 0.5f) ? 2.0f * ((f) * (f)) : 1.0f - 2.0f * ((1.0f - (f)) * (1.0f - (f))))
#define SELMD(i) if ((D_80092B8C & 0x400) && !MODE5) { a2 = D_800E4698; } else { a2 = D_801822E0[D_800E4AA0[i] + (MODE5 ? 13 : 0)]; }

s32 func_800BA608(PAD * P32 pads, MN * P32 m, u32 msg, FP * P32 p, s32 idx) {
    s32 i, n, a0, a1, a2, a3, v;
    u32 k;
    f32 t, u, f, g, d, x, y, q, r;
    PN *pn;
    SM *sm;
    MT *mt;
    Gfx *gp;
    PAD *pd;

    switch (msg) {
    case 0:
        if (MODE5) {
            m->f4 = 125;
        } else {
            m->f4 = 107;
        }
        D_800E4694 = D_80090CF8;
        if (D_80092CC4 < 0) {
            for (i = 0; i < 4; i++) {
                D_800E4448[i].f0 = 0;
                D_800E4448[i].f4 = 0;
                D_800E4448[i].f8 = 0;
                D_800E4448[i].fC = 0;
                D_800E4448[i].f60 = 0;
                D_800E4448[i].f64 = 0;
                D_800E4448[i].f68 = 0;
                D_800E4448[i].f6C = 0;
                D_800E4448[i].f70 = 0;
                D_800E4448[i].f74 = 0;
            }
            for (i = 4; i >= 0; i--) {
                D_800E4658[i] = 0.0f;
            }
            D_800E4630 = 0;
            if (D_800E0084 != 0) {
                for (i = 0; i < D_80182EA8.f16E8; i++) {
                    func_800B7564(D_80182EA8.f16F8[i]->f4, 1);
                }
            } else {
                for (i = 0; i < D_80182EA8.f16E8; i++) {
                    func_800B7564(i, 1);
                }
            }
            D_800E4628 = -1;
            D_800E4634 = D_800E4630;
            D_800E462C = D_800E4630 != 1;
        } else {
            D_80092CC4 = -1;
        }
        D_800E0088 = -0x10000;
        D_800E008C = 0.0f;
        for (i = 0; i < 4; i++) {
            D_800E4638[i] = i * 250;
            D_800E4648[i] = 0.0f;
        }
        if (D_800E0084 != 0) {
            for (i = 0; i < 4; i++) {
                if (D_800E4448[i].f0 != 0) {
                    m->f14[i] = D_800E4448[i].f0->f8;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (PC_FN(m->cb)(pads, m, 24, D_80182EA8.f16F8[i]->f8, i) != 0) {
                    D_80182EA8.f16F8[i]->f8 %= 13;
                    if (PC_FN(m->cb)(pads, m, 24, D_80182EA8.f16F8[i]->f8, i) != 0) {
                        D_80182EA8.f16F8[i]->f8 = 0;
                    }
                }
                m->f14[i] = D_80182EA8.f16F8[i]->f8;
            }
        }
        m->f10 = 5;
        D_800E466C = func_80063B0C(103);
        D_800E466E = func_80063B0C(104);
        D_800E4670 = func_80063B0C(139);
        D_800E4672 = func_80063B0C(100);
        D_800E4674 = func_80063B0C(MODE5 ? 140 : 102);
        D_800E4676 = func_80063B0C(132);
        sm = PC_ADDR(func_800639B0(D_800E4674));
        if (MODE5) {
            sm->fD8 = sm->f138;
        } else {
            sm->fD8 = sm->f1E0;
        }
        sm = PC_ADDR(func_800639B0(D_800E4676));
        sm->fD8 = sm->f138;
        for (i = 12; i >= 0; i--) {
            D_800E4678[i] = 0;
        }
        D_800E4698 = 0;
        D_800E469C = 0;
        D_800E46A0 = 0;
        func_8007BD08(D_800E4AC8, 5, func_800BA414, 0, D_800E6480, 6);
        func_8007D0E8(D_800E4AC8);
        return 0;
    case 1:
        for (i = 0; i < 13; i++) {
            if (D_800E4678[i] != 0) {
                func_80063878(D_800E4678[i]);
                D_800E4678[i] = 0;
            }
        }
        for (i = 0; i < 26; i++) {
            D_801822E0[i] = D_80181FD0[i];
        }
        for (i = 0; i < 13; i++) {
            D_80182280[i] = D_80181F00[i];
        }
        D_800E4698 = 0;
        func_80063878(D_800E466C);
        func_80063878(D_800E466E);
        func_80063878(D_800E4670);
        func_80063878(D_800E4672);
        do {
            func_80063878(D_800E4674);
            func_80063878(D_800E4676);
        } while (0);
        D_80090CF8 = D_800E4694;
        return 0;
    case 15:
        p->f24 = 50;
        *(s32 *)&p->f28 = 5;
        p->f2C = 1;
        p->f0 = p->f4 = 0.95f;
        do {
            p->f10 = 64.0f;
        } while (0);
        return 0;
    case 18:
        p->f0 = 0.0f;
        return 0;
    case 22:
        if (idx >= 0) {
            return D_800E4448[idx].f0 != 0;
        }
        return 1;
    case 19:
        if (D_800E4628 < 0 || D_800E4628 == idx) {
            t = EASE(D_800E1F78);
        } else {
            t = 1.0f;
        }
        p->f0 = (&D_800E4448[idx])->f10 * t;
        p->f4 = (&D_800E4448[idx])->f14 * t;
        p->fC = (&D_800E4448[idx])->f18 * t;
        p->f14 = D_800E4648[idx] * t;
        p->f1C = (&D_800E4448[idx])->f20 * t;
        p->f20 = ((&D_800E4448[idx])->f24 + (&D_800E4448[idx])->f34) * t;
        p->f28 = (&D_800E4448[idx])->f28 * t;
        p->f30 = D_800E4638[idx] * t;
        if (D_800E4628 < 0 || D_800E4628 == idx) {
            f32 u_b;
            u_b = 1.0f - t;
            p->f18 = (&D_800E4448[idx])->f1C * t + u_b;
            p->f34 = (&D_800E4448[idx])->f2C * t + u_b;
        } else if (D_800E4A9C == 1) {
            t = EASE(D_800E1F78);
            p->f18 = D_800E4448[idx].f1C * t;
            p->f34 = D_800E4448[idx].f2C * t;
        } else {
            {
                f32 q_270 = D_800E1F78;
                p->f18 = (&D_800E4448[idx])->f1C * q_270 * q_270 * q_270;
                p->f34 = (&D_800E4448[idx])->f2C * q_270 * q_270 * q_270;
            }
        }
        p->f38 = 0x7FF0;
        p->f3C = 0;
        f = 255 - D_800E4448[idx].f64;
        f = f * f * 1.53787023e-05f;
        g = ((f * 0.95f + 0.05f) * t + 1.0f) - t;
        q = ((f * 0.85f + 0.15f) * t + 1.0f) - t;
        D_800E0090 = q;
        p->f40 = q;
        r = ((f * 0.65f + 0.35f) * t + 1.0f) - t;
        D_800E0094 = g;
        p->f44 = g;
        p->f4C = g;
        D_800E0098 = r;
        p->f48 = r;
        D_800E009C = g;
        for (i = 0; i < 4; i++) {
            func_800C3A10(&D_800E1654[i]);
        }
        if (!(D_800E4A9C == 5 && !(-150.0f < D_800E1734.f4))) {
            v = (D_80173D08 * 2) % 400 - 200;
            do {
                D_800E0088 = v;
                if (D_800E462C == 0) {
                    D_800E1734.f4 = v;
                    func_800C3A10(&D_800E1734);
                }
            } while (0);
        } else {
            D_800E0088 = -0x10000;
        }
        if (idx == 0) {
            func_800BA184(m);
        }
        return 0;
    case 16:
        func_800C549C(&p->fC, &p->f0, 0.0f, 1);
        func_800C549C(&p->f10, &p->f4, 0.0f, 1);
        f = D_800E008C;
        D_800E008C = 0.0f;
        p->f14 = 0.0f;
        p->f18 = p->f8;
        p->f28 += f;
        if (m->f14[idx] == D_800E4AA0[idx]) {
            func_800C549C(&p->f28, &p->f1C, 0.0f, -1);
            func_800C549C(&p->f2C, &p->f20, 0.0f, -1);
        } else {
            func_800C5700(&p->f28, &p->f1C, 0.0f, 1);
            if (func_800C5798(&p->f2C, &p->f20, (D_800E4AB0[idx] > 0) ? 270.0f : 90.0f, -D_800E4AB0[idx]) != 0) {
                if (p->f20 < 180.0f) {
                    p->f20 += 180.0f;
                } else {
                    p->f20 -= 180.0f;
                }
                D_800E4AA0[idx] = m->f14[idx];
            }
        }
        func_800C5700(&p->f30, &p->f24, 0.0f, 1);
        return 1;
    case 20:
        return (D_800E462C != 0) ? -1 : 1;
    case 24:
        i = (s32)p;
        if (MODE5 && i >= 10) {
            if (i < 13) {
                return 1;
            }
        } else if (i < 13) {
            goto chain;
        }
        return D_80182EA8.fB38[i % 13] == 0;
    chain:
        if (i == 12) {
            return D_80182EA8.fB24[2] == 0;
        }
        if (i == 11) {
            return D_80182EA8.fB24[1] == 0;
        }
        if (i == 10) {
            return D_80182EA8.fB24[0] == 0;
        }
        return 0;
    case 2:
        m->f10 = 26;
        for (i = 0; i < 4; i++) {
            if (D_800E4448[i].fC != 0) {
                D_800E4638[i] *= 0.9f;
            } else {
                D_800E4638[i] += 1.0f;
            }
            if (D_800E4A9C != 5) {
                D_800E4648[i] -= 0.3333f;
            }
            if (1.0f <= D_800E1F78) {
                if (180.0f <= D_800E4638[i]) {
                    D_800E4638[i] -= 360.0f;
                }
                if (D_800E4648[i] < -180.0f) {
                    D_800E4648[i] += 360.0f;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (D_800E4448[i].f0 != 0) {
                D_800E4448[i].f0->f8 = m->f14[i];
            }
        }
        for (i = 0; i < 5; i++) {
            f32 f_b;
            t = D_800DFF80[(m->f14[0] % 13) * 5 + i] * 0.11111111f;
            f_b = D_800E4658[i] * 0.9f + t * 0.1f;
            D_800E4658[i] = f_b;
            if (f_b < t) {
                do {
                    d = t - f_b;
                    D_800E4658[i] = f_b + ((0.01f <= d) ? 0.01f : d);
                } while (0);
            } else {
                do {
                    d = f_b - t;
                    D_800E4658[i] = f_b - ((0.01f <= d) ? 0.01f : d);
                } while (0);
            }
        }
        if (p != 0 && D_800E1F6C != D_800E3F10) {
            for (i = 0; i < 4; i++) {
                if (D_800E4448[i].f0 != 0) {
                    LERP(f20, f48)
                    LERP(f24, f4C)
                    LERP(f28, f50)
                    LERP(f2C, f54)
                    LERP(f34, f5C)
                    LERP(f18, f40)
                    if (D_800E4448[i].f44 <= 0.0f) {
                        if (1.0f < D_800E4448[i].f1C) {
                            D_800E4448[i].f1C *= 1.05f;
                            if (6.0f < D_800E4448[i].f1C) {
                                D_800E4448[i].f1C = 0.0f;
                                D_800E4448[i].f10 = D_800E4448[i].f38;
                                D_800E4448[i].f14 = D_800E4448[i].f3C;
                            }
                        } else {
                            LERP(f1C, f44)
                            if (D_800E4448[i].f1C < 0.01f) {
                                D_800E4448[i].f1C = 0.0f;
                                D_800E4448[i].f10 = D_800E4448[i].f38;
                                D_800E4448[i].f14 = D_800E4448[i].f3C;
                            }
                        }
                    } else {
                        LERP(f10, f38)
                        LERP(f14, f3C)
                        LERP(f1C, f44)
                    }
                    if (D_800E4448[i].f8 != 0 && D_800E4448[i].f2C < 0.01f && D_800E4448[i].f1C < 0.01f) {
                        D_800E4448[i].f0 = 0;
                    }
                    if (D_800E4448[i].f4 != 0) {
                        UP(f64, 12)
                        UP(f68, 12)
                    } else {
                        DOWN(f64, 12)
                        DOWN(f68, 12)
                    }
                    if (D_800E4448[i].fC != 0) {
                        UP(f6C, 16)
                    } else {
                        DOWN(f6C, 16)
                    }
                    if (D_800E4448[i].f70 != m->f14[i]) {
                        DOWN(f74, 32)
                        if (D_800E4448[i].f74 <= 0) {
                            D_800E4448[i].f70 = m->f14[i];
                        }
                    } else {
                        UP(f74, 32)
                    }
                } else if (D_800E0084 == 0 && D_800E4A9C < 2) {
                    if ((pads[i].f10 & 0x9000) && D_800E4630 < D_80182EA8.f16F0 && ((u32)(D_80182EA8.f16D8 - 6) >= 4 || i == 1)) {
                        func_800B7564(i, 0);
                        func_8005CCE0(14, 1.75f, 50000, 64, 0);
                    } else if ((pads[i].f10 & 0x6000) && D_800E4630 <= 0 && D_800E4A9C == 0 && D_800E469C != 0) {
                        D_800E46A0 = 1;
                        func_800DAD08();
                        func_800C9138(D_800E1F48, 1);
                    }
                }
            }
            if (D_800E4630 <= 0) {
                func_800DAC0C(102, 0, 255, 255, 255, 64, 0, 96);
            }
            {
            s32 sn;
            sn = 128;
            if (D_80184580 != 11) {
                switch (D_800E4630) {
                case 0:
                    sn = 132;
                    break;
                case 1:
                    sn = 134;
                    if (D_800E0084 == 0) {
                        sn = 130;
                        if ((u32)(D_80182EA8.f16D8 - 6) >= 4) {
                            sn = 133;
                            if (D_80182EA8.f16F0 < 2) {
                                sn = 134;
                            }
                        }
                    }
                    break;
                case 2:
                    sn = 131;
                    if (D_800E0084 == 0) {
                        sn = 129;
                        if ((u32)(D_80184580 - 6) >= 4) {
                            sn = 135;
                        }
                    }
                    break;
                case 3:
                    sn = 131;
                    if (D_800E0084 == 0) {
                        sn = 135;
                    }
                    break;
                case 4:
                    sn = 134;
                    break;
                default:
                    return 0;
                }
            }
            func_800D8100(sn, m);
            }
            return 0;
        }
        for (pn = D_800E4448; pn < &D_800E4448[4]; pn++) {
            if (pn->f4 != 0) {
                pn->f64 = (255 - pn->f64 >= 12) ? pn->f64 + 12 : 255;
                pn->f68 = (pn->f68 >= 12) ? pn->f68 - 12 : 0;
            }
        }
        return 0;
    case 12:
        if (D_800E4448[idx].f8 != 0) {
            pd = pads + D_80092CC8;
            if (pd->fC != 0) {
                return 1;
            }
        }
        if (D_800E4448[idx].f4 != 0) {
            pd = pads + D_80092CC8;
            if (pd->fC & ~0x6000) {
                return 1;
            }
        }
        if (D_800E4448[idx].fC == 0) {
            pd = pads + D_80092CC8;
            if (pd->fC & 2) {
                D_800E008C += 0.25f;
            }
            if (pd->fC & 1) {
                D_800E008C -= 0.25f;
            }
        }
        if (D_800E4A9C == 0) {
            u32 k_b;
            pd = pads + D_80092CC8;
            k_b = pd->f10;
            if (k_b & 0x10) {
                D_800E46A0 = 1;
                D_800E4628 = idx;
                D_80092CC4 = idx;
                func_800C9138(D_800E1840, 0);
                do {
                    func_8005CCE0(25, 1.0f, 0x10000, 64, 0);
                    return 1;
                } while (0);
            }
            if (k_b & 0x20) {
                if (D_800E4630 == 2) {
                    D_80182EA8.fB0C = D_80182EA8.fB0C == 0;
                    func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
                } else if (D_800E4630 == 3) {
                    if (D_80182EA8.fB10 == 0) {
                        D_80182EA8.fB10 = 1;
                        D_80182EA8.fB0C = 1;
                    } else if (D_80182EA8.fB0C != 0) {
                        D_80182EA8.fB0C = 0;
                    } else {
                        D_80182EA8.fB10 = 0;
                    }
                    func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
                }
                func_800B7308(-1, 0);
                return 1;
            }
            if ((k_b & 8) && D_800E4448[idx].fC == 0) {
                D_800E4448[idx].fC = 1;
                func_800B7308(-1, 0);
                func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
                return 1;
            }
            pd = pads + D_80092CC8;
            if ((pd->f10 & 4) && D_800E4448[idx].fC != 0) {
                D_800E4448[idx].fC = 0;
                D_800E4448[idx].f60 = D_80092B5C;
                func_800B7308(-1, 0);
                func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
                return 1;
            }
        }
        pd = pads + D_80092CC8;
        if (pd->fC & 0xF0F00) {
            D_800E4448[idx].f60 = D_80092B5C;
        }
        return 0;
    case 13:
        if ((&D_800E4448[idx])->f4 == 0) {
            func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        }
        (&D_800E4448[idx])->f4 = 1;
        n = 0;
        for (i = 0; i < 4; i++) {
            if (D_800E4448[i].f0 != 0 && D_800E4448[i].f4 != 0) {
                n++;
            }
        }
        if (n == D_800E4630 && n >= D_80184594) {
            if (D_800E0084 != 0) {
                D_800E46A0 = 1;
                func_800C9138(D_800E3F10, 0);
                D_800E0084 = 0;
                return 0;
            }
            D_800E46A0 = 1;
            a0 = 0;
            if (D_800E4448[0].f0 != 0) {
                a0 = D_800E4448[0].f4 > 0;
            }
            a1 = 0;
            if (D_800E4448[1].f0 != 0) {
                a1 = D_800E4448[1].f4 > 0;
            }
            a2 = 0;
            if (D_800E4448[2].f0 != 0) {
                a2 = D_800E4448[2].f4 > 0;
            }
            a3 = 0;
            if (D_800E4448[3].f0 != 0) {
                a3 = D_800E4448[3].f4 > 0;
            }
            func_800DF36C(a0, a1, a2, a3);
            func_8005FF44(0);
            return 0;
        }
        if ((&D_800E4448[idx])->fC != 0) {
            (&D_800E4448[idx])->fC = 0;
            func_800B7308(-1, 0);
        }
        (&D_800E4448[idx])->f60 = D_80092B5C;
        return 0;
    case 14:
        if ((&D_800E4448[idx])->f4 != 0) {
            (&D_800E4448[idx])->f4 = 0;
            (&D_800E4448[idx])->f60 = D_80092B5C;
            func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
            return 0;
        }
        if (D_800E0084 != 0) {
            D_800E46A0 = 1;
            D_800E4628 = idx;
            func_800C9138(D_800E3F10, 1);
            D_800E0084 = 0;
            return 0;
        }
        if (D_80184580 == 11) {
            D_800E4628 = idx;
            D_800E46A0 = 1;
            func_800C9138(D_800E4064, 1);
            return 0;
        }
        if ((&D_800E4448[idx])->f8 != 0) {
            return 0;
        }
        n = D_800E4634;
        if (n <= 0) {
            n = 1;
        }
        if (n < D_800E4630 && ((u32)(D_80184580 - 6) >= 4 || idx > 0)) {
            (&D_800E4448[idx])->f8 = 1;
            (&D_800E4448[idx])->f54 = 0.0f;
            (&D_800E4448[idx])->f44 = 0.0f;
            D_800E4630--;
            func_800B7308(-1, 0);
            func_8005CCE0(15, 1.75f, 50000, 64, 0);
            return 0;
        }
        D_800E46A0 = 1;
        D_800E4628 = idx;
        func_800C9138(D_800E1F48, 1);
        return 0;
    case 5:
        func_800AEDD4();
        f = D_800E1F78 * (255 - (&D_800E4448[idx])->f6C) * (255 - (&D_800E4448[idx])->f64 / 2) * 0.003921569f;
        if (12.0f < f) {
            if (D_800E4AA0[idx] < 13) {
                SELMD(idx)
                if (a2 != 0) {
                    func_800B7DD8(a2, CLAMPF(f, 255.0f));
                }
            }
            k = D_800E4AA0[idx] % 13;
            if (D_80182280[k] != 0 && D_800E4678[k] != 0) {
                func_800B96B4(idx, CLAMPF(f, 255.0f));
                return 0;
            }
        }
        return 0;
    case 6:
        if (D_800E4448[idx].f6C < 255) {
            if (D_800E0088 >= -255) {
                v = D_800E0088;
                if (v < 0) {
                    v = -v;
                }
                d = D_800E009C * 48.0f - v * 2 / 3;
                if (!(MINF(d, 255.0f) <= 0.0f)) {
                    g = MINF(d, 255.0f);
                } else {
                    g = 0.0f;
                }
            } else {
                g = 0.0f;
            }
            if (D_800E4AA0[idx] < 13) {
                SELMD(idx)
                if (a2 != 0) {
                    func_800B83D4(a2, CLAMPF(D_800E1F78 * (255 - D_800E4448[idx].f6C), 255.0f), g, D_800E4448[idx].f64);
                }
            }
            k = D_800E4AA0[idx] % 13;
            if (D_80182280[k] != 0 && D_800E4678[k] != 0) {
                func_800B91E8(idx, CLAMPF(D_800E1F78 * (255 - D_800E4448[idx].f6C), 255.0f), D_800E4448[idx].f64);
            }
        }
        func_800AEDD4();
        return 0;
    case 10:
        pn = &D_800E4448[idx];
        if (pn->f6C < 255) {
            func_800B766C(CLAMPF(D_800E1F78 * (255 - pn->f6C), 255.0f), D_800E0088 - (pn->f20 - 20.0f), idx);
        }
        func_80065224(&D_80173CC0);
        g = (&D_800E4448[idx])->f68 * (D_800E1F78 * 3.0f - 2.0f);
        x = (&D_800E4448[idx])->f20 + 160.0f - 20.0f;
        y = (&D_800E4448[idx])->f24 + 120.0f;
        if (12.0f < g) {
            v = g;
            func_80066574(&D_80173CC0, D_800B56CC, 0, 5, 0xFF703080, CLAMP255(v), (s32)x, (s32)y - 12, 1, 240, func_80061894(7));
        }
        pn = &D_800E4448[idx];
        q = D_800E1F78 * 3.0f - 2.0f;
        if (!(q >= 0.0f)) {
            q = 0.0f;
        }
        r = pn->f2C * 1.5f - 0.35f;
        if (!(r >= 0.0f)) {
            r = 0.0f;
        }
        d = fabsf(pn->f1C - 1.5f) * 0.6666667f;
        if (MINF(d, 1.0f) <= 0.0f) {
            f = 0.0f;
        } else {
            f = (255 - pn->f64 * 2) * q * r * MINF(d, 1.0f);
        }
        if (12.0f < f) {
            mt = &D_8017C7F0[D_8017C118].m[D_80091E70];
            D_8017C118++;
            func_8007B820(mt, x, y, 0.0f);
            { Gfx *_g = D_80173CC0++; _g->w0 = 0xDA380003; _g->w1 = (u32)mt; }
            func_80065370(&D_80173CC0, 0);
            pn = &D_800E4448[idx];
            {
                s32 q_756 = f;
                func_80066574(&D_80173CC0, D_800B56D4, 2, 11, -1, 0xFFA0A080, 0xFF804020, CLAMP255(q_756), -68, -44, 1, 240, pn->f0->name, CLAMP255(q_756 * pn->f74 / 255), func_80061894(pn->f70 + 8));
            }
            func_8006541C(&D_80173CC0);
        }
        func_80065274(&D_80173CC0);
        f = MINF(f, 255.0f);
        g = f * 0.003921569f * (&D_800E4448[idx])->f6C * 0.003921569f * (&D_800E4448[idx])->f74;
        if (12.0f < g) {
            func_800B9024((&D_800E4448[idx])->f70, (&D_800E4448[idx])->f20, (&D_800E4448[idx])->f24, g);
            return 0;
        }
        return 0;
    case 4:
        if ((&D_800E4448[0])->f0 != 0) {
            f32 g_b;
            q = D_800E1F78 * 3.0f - 2.0f;
            if (!(q >= 0.0f)) {
                q = 0.0f;
            }
            r = 1.0f - fabsf((&D_800E4448[0])->f1C - 1.5f) * 0.6666667f;
            do {
                if (!(r >= 0.0f)) {
                    r = 0.0f;
                }
                f = (255 - D_800E4448[idx].f64 * 2) * q * r;
                if (12.0f < f) {
                    { Gfx *_g = D_80173CC0++; _g->w0 = 0xDA380003; _g->w1 = (u32)D_80181EB0; }
                    func_80065224(&D_80173CC0);
                    func_80065370(&D_80173CC0, 0);
                    {
                        s32 q_777 = f;
                        func_80066574(&D_80173CC0, D_800B56E8, 4, 14, 0xFFA0A080, 0xFF804020, 288, 30, 1, 240, CLAMP255(q_777 * (&D_800E4448[0])->f74 / 255), D_800B56E4, func_80061894((&D_800E4448[0])->f70 + 8), CLAMP255(q_777), D_800B56F8, D_800E4448[0].f0->name);
                    }
                    func_80065274(&D_80173CC0);
                }
                f = MINF(f, 255.0f);
                f *= 0.003921569f * D_800E4448[0].f6C * 0.003921569f * D_800E4448[0].f74;
                g_b = f;
                if (12.0f < g_b) {
                    func_800B9024(D_800E4448[0].f70, 178.0f, -61.0f, g_b);
                    return 0;
                }
            } while (0);
        }
        return 0;
    case 11:
        if ((&D_800E4448[idx])->f6C > 0 && D_800E4AC0 != 0) {
            for (i = 0; i < 5; i++) {
                gp = D_80178690;
                D_80178690 += 64;
                func_800B9C88(gp, i, D_800E4AA0[idx], (&D_800E4448[idx])->f6C);
                { Gfx *_g = D_80173CC0++; _g->w0 = 0xDB060000 | (((i + 10) * 4) & 0xFFFF); _g->w1 = (u32)D_80178690; }
                { Gfx *_g = D_80178690++; _g->w0 = 0xE7000000; _g->w1 = 0; }
                if (i == 0) {
                    sm = PC_ADDR(func_800639B0(D_800E4670));
                    { Gfx *_g = D_80178690++; _g->w0 = 0xE3001001; _g->w1 = 0x8000; }
                    { Gfx *_g = D_80178690++; _g->w0 = 0xFC127ECB; _g->w1 = 0xF0FFFC3E; }
                    { Gfx *_g = D_80178690++; _g->w0 = 0xFD500000; _g->w1 = (u32)sm; }
                    { Gfx *_g = D_80178690++; _g->w0 = 0xF5500000; _g->w1 = 0x07080200; }
                    { Gfx *_g = D_80178690++; _g->w0 = 0xE6000000; _g->w1 = 0; }
                    { Gfx *_g = D_80178690++; _g->w0 = 0xF3000000; _g->w1 = 0x070FF100; }
                    { Gfx *_g = D_80178690++; _g->w0 = 0xE7000000; _g->w1 = 0; }
                    { Gfx *_g = D_80178690++; _g->w0 = 0xF5481000; _g->w1 = 0x80200; }
                    { Gfx *_g = D_80178690++; _g->w0 = 0xF2000000; _g->w1 = 0xFC01C; }
                }
                { Gfx *_g = D_80178690++; _g->w0 = 0xFD100000; _g->w1 = (u32)gp; }
                { Gfx *_g = D_80178690++; _g->w0 = 0xE8000000; _g->w1 = 0; }
                { Gfx *_g = D_80178690++; _g->w0 = 0xF5000100; _g->w1 = 0x07000000; }
                { Gfx *_g = D_80178690++; _g->w0 = 0xE6000000; _g->w1 = 0; }
                { Gfx *_g = D_80178690++; _g->w0 = 0xF0000000; _g->w1 = 0x073FC000; }
                { Gfx *_g = D_80178690++; _g->w0 = 0xE7000000; _g->w1 = 0; }
                { Gfx *_g = D_80178690++; _g->w0 = 0xDF000000; _g->w1 = 0; }
            }
            k = D_800E4448[idx].f6C;
            { Gfx *_g = D_80173CC0++; _g->w0 = 0xDB06003C; _g->w1 = (u32)D_80178690; }
            { Gfx *_g = D_80178690++; _g->w0 = 0xE7000000; _g->w1 = 0; }
            { Gfx *_g = D_80178690++; _g->w0 = 0xFC327ECB; _g->w1 = 0xF0FFFC3E; }
            { Gfx *_g = D_80178690++; _g->w0 = 0xFA000000;
              _g->w1 = (((k * 64 + (255 - k) * 128) / 255) << 24) | ((((k * 64 + (255 - k) * 160) / 255) & 0xFF) << 16) | ((((k * 64 + (255 - k) * 255) / 255) & 0xFF) << 8) | 0xFF; }
            { Gfx *_g = D_80178690++; _g->w0 = 0xDF000000; _g->w1 = 0; }
        } else {
            for (i = 0; i < 6; i++) {
                Gfx *_g = D_80173CC0++; _g->w0 = 0xDB060000 | (((i + 10) * 4) & 0xFFFF); _g->w1 = (u32)D_80178690;
            }
            k = D_800E4448[idx].f6C;
            if (k > 0) {
                Gfx *_g = D_80178690++; _g->w0 = 0xFA000000;
                _g->w1 = (((k * 64 + (255 - k) * 128) / 255) << 24) | ((((k * 64 + (255 - k) * 160) / 255) & 0xFF) << 16) | ((((k * 64 + (255 - k) * 255) / 255) & 0xFF) << 8) | 0xFF;
            }
            { Gfx *_g = D_80178690++; _g->w0 = 0xDF000000; _g->w1 = 0; }
        }
        return 0;
    case 9:
        pn = &D_800E4448[idx];
        if (pn->f6C > 0) {
            func_80073368(&D_80173CC0);
            func_800733EC(&D_80173CC0, 0);
            { Gfx *_g = D_80173CC0++; _g->w0 = 0xE3000A01; _g->w1 = 0x100000; }
            { Gfx *_g = D_80173CC0++; _g->w0 = 0xE200001C; _g->w1 = 0x0C184DD8; }
            { Gfx *_g = D_80173CC0++; _g->w0 = 0xFC1296CC; _g->w1 = 0xF0FFFE38; }
            { Gfx *_g = D_80173CC0++; _g->w0 = 0xFA000000; _g->w1 = (pn->f6C & 0xFF) | 0xFFFFFF00; }
            func_80074E6C(&D_80173CC0, PC_ADDR(func_800639B0(D_800E4672)), 2, 0, -128, 0x10000);
            func_80074E6C(&D_80173CC0, PC_ADDR(func_800639B0(D_800E4672)), 3, -110, -32, 0x10000);
            func_80074E6C(&D_80173CC0, PC_ADDR(func_800639B0(D_800E4672)), 4, 110, -32, 0x10000);
            func_80074E6C(&D_80173CC0, PC_ADDR(func_800639B0(D_800E4672)), 1, -70, 100, 0x10000);
            func_80074E6C(&D_80173CC0, PC_ADDR(func_800639B0(D_800E4672)), 0, 70, 100, 0x10000);
            func_800733A8(&D_80173CC0);
        }
        return 0;
    }
    return 0;
}
