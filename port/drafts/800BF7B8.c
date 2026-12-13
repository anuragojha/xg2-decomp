/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad[0x39]; u8 b39; } EX;
typedef struct { s32 f0; s16 type; u8 pad6[0x58 - 6]; EX *P32 p58; u8 pad5C[0x68 - 0x5C]; } EN;
typedef struct { u8 pad0[4]; s32 f4; u8 pad8[4]; u32 fC; u8 pad10[4]; EN e[24]; } ST;
typedef struct SE { s32 f0; s32 f4; f32 f8; f32 fC; struct SE *P32 f10; u32 f14; } SE;
typedef struct { f32 f0, f4; u8 pad8[0x10]; f32 f18; u8 pad1C[8]; s32 f24; u8 pad28[0xC]; f32 f34; u8 pad38[0x18]; s32 f50; } MP;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091E74, D_80092B5C, D_800E46D0, D_80090CF8, D_800E46EC, D_800E46F0, D_800E46F4, D_800E46F8, D_800E46FC;
extern s32 D_800E46D8[2];
extern u16 D_800E46E0, D_800E46E2, D_800E46BC;
extern u16 D_800E46A8[2];
extern ST *P32 D_800E46B0[2];
extern u32 D_800E46C4;
extern f32 D_800E46CC, D_800E46C8;
extern s32 D_800E46B8, D_800E46E4, D_800E46E8;
extern SE *P32 D_800E46C0;
extern u8 D_800E4AC8[], D_800E6480[], D_800B5BAC[], D_803DA400[];
void func_800BE068();
extern s32 D_801822E0[], D_80181FD0[];
extern u8 D_80182280[], D_80181F00[];
extern s32 D_80091E54, D_80092CC4, D_80092B60, D_80092B64, D_800E6DF0, D_8017CC58, D_800E4A9C, D_800E1F74, D_800E1F6C, D_8017C8A4;
extern f32 D_800E1F78, D_800E1F7C;
extern void (*P32 D_800B3324)(s32, s32, s32);
void func_800D8100(void *, s32);
void func_8005E5A4(s32);
void func_8009F528(s32 a);
u16 func_80063B0C(s32);
u16 func_80063730(s32);
s32 func_800639B0(u16 i);
void func_8009DC54(s32);
void func_800BE098(void);
void func_8007BD08(void *, s32, void *, s32, void *, s32);
void func_8007D0E8(void *);
void func_8005F528(void);
void func_800A1194(void);
void func_8005CE14(s32 a0);
void func_8009EEFC(s32);
void func_80063878(u16);
void func_8009E3E4(ST *, f32);
void func_800DE4B0(s32 mode);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_8005C8EC(s32 a, s32 b);
void func_8005C88C(s32 a0);
void func_800BF794(void);
void func_800BE498(s32 c);
void func_800BE334(s32 r, s32 g_, s32 b);
void func_80052C88(s32 r, s32 g_, s32 b);
void func_800BE8DC(void);
void func_800AEDD4(void);
void func_8009EDA8(ST *);
void func_800BE5A0(void);
void func_800A84D4(s32 a);
void func_800BE170(s32 a, s32 r, s32 g_, s32 b);
void func_80062F4C(s32 a, s32 r, s32 g_, s32 b);
void func_800BEBCC(ST *, s32);
void func_8009E318(ST *, u32, s32);

#define IDLE (D_800E4A9C == 0 && (D_800E1F7C == 0.0f || D_800E1F74 == 0) && D_800E1F78 == 1.0f && D_800E46C4 < 4)

s32 func_800BF7B8(s32 a0, void * P32 m, u32 msg, MP * P32 p) {
    s32 i;
    s32 v;
    u16 h;
    f32 f;
    f32 g;
    ST *t;
    SE *se;

    switch (msg) {
    case 0:
        func_800D8100(D_800B5BAC, (s32)m);
        D_80091E74 = D_80092B5C;
        D_800E46D0 = D_80090CF8;
        func_8005E5A4(1);
        D_800E46EC = 0;
        D_800E46F0 = 0;
        D_800E46F4 = 0;
        D_800E46F8 = 0;
        func_8009F528(D_800E46FC);
        D_800E46D8[1] = D_80090CF8 + (((u32)((s32)D_803DA400 - D_80090CF8) >> 1) & ~0xF);
        D_800E46D8[0] = D_80090CF8;
        D_800E46E0 = func_80063B0C(98);
        D_800E46E2 = func_80063B0C(160);
        for (v = 0; v < 2; v++) {
            D_800E46A8[v] = func_80063730(2760);
            func_8009DC54((s32)(D_800E46B0[v] = (ST *)PC_ADDR(func_800639B0(D_800E46A8[v]))));
        }
        D_800E46C4 = 0;
        D_800E46CC = 0.0f;
        D_800E46B8 = 0;
        D_800E46C8 = 1.0f;
        func_800BE098();
        D_800E46E4 = 0;
        func_8007BD08(D_800E4AC8, 5, func_800BE068, 0, D_800E6480, 6);
        func_8007D0E8(D_800E4AC8);
        return 0;
    case 1:
        func_8005F528();
        func_800A1194();
        if (D_800E46EC != 0) {
            func_8005CE14(D_800E46EC);
            D_800E46EC = 0;
        }
        if (D_800E46F0 != 0) {
            func_8005CE14(D_800E46F0);
            D_800E46F0 = 0;
        }
        if (D_800E46F4 != 0) {
            func_8005CE14(D_800E46F4);
            D_800E46F4 = 0;
        }
        if (D_800E46F8 != 0) {
            func_8005CE14(D_800E46F8);
            D_800E46F8 = 0;
        }
        for (i = 0; i < 2; i++) {
            func_8009EEFC((s32)D_800E46B0[i]);
            func_80063878(D_800E46A8[i]);
            D_800E46A8[i] = 0;
            D_800E46B0[i] = 0;
        }
        func_80063878(D_800E46BC);
        D_800E46BC = 0;
        func_80063878(D_800E46E0);
        func_80063878(D_800E46E2);
        for (i = 0; i < 26; i++) {
            D_801822E0[i] = D_80181FD0[i];
        }
        for (i = 0; i < 13; i++) {
            D_80182280[i] = D_80181F00[i];
        }
        D_80091E54 = 1;
        D_80092CC4 = -1;
        D_80090CF8 = D_800E46D0;
        break;
    case 15:
        p->f24 = 40;
        break;
    case 18:
        p->f0 = 0.0f;
        break;
    case 19:
        f = D_800E1F78;
        if (f < 0.5f) {
            f = f * f * 2.0f;
        } else {
            f = 1.0f - (1.0f - f) * (1.0f - f) * 2.0f;
        }
        p->f4 = -f * 24.0f;
        p->f18 = f * D_800E46C0->fC + 1.0f;
        if (D_800E46C4 >= 4) {
            p->f18 = p->f18 * D_800E46C8 + (f * 1.6f + 1.0f) * (1.0f - D_800E46C8);
        }
        if (3.9f <= p->f18) {
            p->f18 = 0.0f;
        }
        p->f34 = 0.0f;
        p->f50 = !IDLE;
        break;
    case 16:
        f = (1.0f - D_800E46C8) * (1.0f - D_800E46C8);
        if (D_800E46CC < 0.0f) {
            f = -f;
        }
        switch (D_800E46C4) {
        case 4:
            p->f4 = 0.0f;
            p->f0 = -f * 90.0f;
            break;
        case 5:
            p->f0 = 0.0f;
            p->f4 = f * 90.0f;
            break;
        case 6:
            p->f0 = (D_800E46CC < 0.0f) ? f * 180.0f : -f * 180.0f;
            p->f4 = f * 90.0f;
            break;
        case 7:
            p->f0 = f * 90.0f;
            if (D_800E46CC < 0.0f) {
                p->f4 = f * 180.0f;
            } else {
                p->f4 = -f * 180.0f;
            }
            break;
        case 8:
            p->f0 = f * 180.0f;
            p->f4 = f * 90.0f;
            break;
        default:
            p->f0 = 0.0f;
            p->f4 = 0.0f;
            break;
        }
        return 1;
    case 20:
        return -1;
    case 21:
        return 1;
    case 26:
        v = 0;
        if (IDLE) {
            v = 1;
        }
        return v;
    case 2:
        if (D_80092B60 == 0 && D_80092B64 == 0) {
            s32 v_b;
            f32 f_b;
            f_b = (1.0f - D_800E1F78 * 2.0f) * 255.0f;
            v_b = 0;
            if (f_b >= 0.0f) {
                v_b = f_b;
            }
            D_800E6DF0 = v_b;
        } else {
            D_800E6DF0 = 0;
        }
        D_8017CC58 = 1;
        D_80091E74 = D_80092B5C;
        func_8009E3E4(D_800E46B0[D_800E46B8], 0.5f);
        if (D_800E4A9C != 0) {
            for (i = 0; i < 24; i++) {
                if (D_800E46B0[D_800E46B8]->e[i].f0 != 0 && D_800E46B0[D_800E46B8]->e[i].type == 70) {
                    D_800E46B0[D_800E46B8]->e[i].p58->b39 = 1;
                }
            }
        }
        if (!(!(D_800E46C0->f14 & 0x10) || D_800E46B0[D_800E46B8]->f4 < 550)) {
        stop:
            do {
                if (D_800E1F6C == 0) {
                    if (D_800E46E8 != 0) {
                        func_8005C8EC(30, 0);
                        func_8005C88C(21);
                        D_800E46E8 = 0;
                    }
                    func_800BF794();
                }
            } while (0);
        } else {
            t = D_800E46B0[D_800E46B8];
            if (t->f4 >= (f32)t->fC - 0.5f / D_800E46C0->f8 - 1.0f) {
                se = D_800E46C0;
                if (!(se->f14 & 8)) {
                    if (se->f14 & 1) {
                        f32 f_b;
                        if (p != 0 && D_800E1F6C == 0) {
                            func_800DE4B0(14);
                        }
                        D_800E46C4 = 8;
                        D_800E46CC = -0.015f;
                        f_b = D_800E46C8 + -0.015f;
                        if (!(0.0f <= f_b)) {
                            f_b = 0.0f;
                        } else {
                        }
                        D_800E46C8 = f_b;
                    } else if (se->f14 & 2) {
                        goto stop;
                    } else {
                        if (D_800E46C8 == 1.0f) {
                            func_8005CCE0(14, 0.9f, 0x10000, 64, 0);
                        }
                        if (0.4f < D_800E46C8 && D_800E46C8 + D_800E46CC <= 0.4f && D_800E46E8 < 0 && D_800E46C0->f10 == 0 && D_800E46C0[1].f0 == 10) {
                            func_8005C8EC(15, 0);
                            func_8005C88C(17);
                            D_800E46E8 = 1;
                        }
                        se = D_800E46C0;
                        D_800E46C4 = se->f4;
                        D_800E46CC = -se->f8;
                        D_800E46C8 = D_800E46C8 + D_800E46CC;
                        if (D_800E46C8 <= 0.0f) {
                            D_800E46C8 = 0.0f;
                            D_800E46CC = se->f8;
                            if (se->f14 & 4) {
                                D_80092CC4 = -1;
                            }
                            if (se->f10 != 0) {
                                D_800E46C0 = se->f10;
                            } else {
                                D_800E46C0 = se + 1;
                            }
                            D_800E46B8 = 1 - D_800E46B8;
                            func_800BE098();
                        }
                    }
                }
            } else {
                D_800E46C8 = D_800E46C8 + D_800E46CC;
                if (1.0f <= D_800E46C8) {
                    D_800E46C8 = 1.0f;
                    D_800E46CC = 0.0f;
                    D_800E46C4 = 0;
                }
            }
        }
        D_80091E54 = 0;
        break;
    case 27:
    case 28:
        if (msg == 27 && !IDLE) {
            func_800BE498(0);
            D_800B3324 = func_800BE334;
        } else {
            func_800BE498(0x3FFF);
            D_800B3324 = func_80052C88;
        }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xDB080000; gg->w1 = 0x0A00F700; }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xF8000000; gg->w1 = 0xFF; }
        if (D_800E46C0->f0 == 90) {
            PC_FN(D_800B3324)(0, 0, 0);
            D_800B3324 = 0;
            func_800BE8DC();
        }
        func_800AEDD4();
        func_8009EDA8(D_800E46B0[D_800E46B8]);
        func_800AEDD4();
        if (D_800E46C0->f0 == 0) {
            func_800BE5A0();
            if (D_800E46B0[D_800E46B8]->f4 < 120) {
                func_800BE498(0x3FFF);
            }
        }
        func_800A84D4(0);
        if (D_800E46C8 < 1.0f) {
            switch (D_800E46C4) {
            case 2:
                if (IDLE) {
                    func_80062F4C(255.0f - D_800E46C8 * 255.0f, 0, 0, 0);
                } else {
                    func_800BE170(255.0f - D_800E46C8 * 255.0f, 0, 0, 0);
                }
                break;
            case 3:
                if (IDLE) {
                    func_80062F4C(255.0f - D_800E46C8 * 255.0f, 255, 255, 255);
                } else {
                    func_800BE170(255.0f - D_800E46C8 * 255.0f, 255, 255, 255);
                }
                break;
            case 6:
            case 7:
                func_800BE170(255.0f - D_800E46C8 * 255.0f, 0, 0, 0);
                break;
            case 8:
                func_80062F4C(255.0f - D_800E46C8 * 255.0f, 0, 0, 0);
                break;
            }
        }
        if (IDLE) {
            D_8017C8A4++;
        }
        D_800B3324 = 0;
        if (!IDLE) {
            func_800BE498(0x3FFF);
        }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xE7000000; gg->w1 = 0; }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xE3000A01; gg->w1 = 0x100000; }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xD7000002; gg->w1 = -1; }
        { Gfx *gg = D_80173CC0++; gg->w0 = 0xD9FCFFFF; gg->w1 = 0; }
        func_800BEBCC(D_800E46B0[D_800E46B8], D_800E46C0->f0);
        return 1;
    case 13:
        if (D_800E46C0->f14 & 8) {
            t = D_800E46B0[D_800E46B8];
            if (t->f4 < t->fC - 1) {
                func_8009E318(t, t->fC - 1, 0);
                func_8005CCE0(69, 1.0f, 0x10000, 64, 0);
                func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
                return 0;
            }
        }
        if (D_800E46E4 != 0) {
            if (D_800E46E8 != 0) {
                func_8005C8EC(30, 0);
                func_8005C88C(21);
                D_800E46E8 = 0;
            }
            func_800BF794();
        }
        break;
    }
    return 0;
}
