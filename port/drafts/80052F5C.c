/* CC_FLAGS: -fforce-addr */
typedef struct { s32 w[11]; } T44;
typedef struct { u8 pad[8]; s32 f8; u8 padC[0x1C]; T44 f28; } CH;
typedef struct { u8 pad0[0xB0C]; s32 fB0C, fB10; u8 padB14[0x16D8 - 0xB14]; s32 f16D8, f16DC, f16E0, f16E4, f16E8; u8 pad16EC[0x16F8 - 0x16EC]; CH *P32 f16F8[8]; } GS;
typedef struct { u8 pad0[0xC]; void *P32 fC; u8 pad10[0x54 - 0x10]; s32 f54; u8 pad58[0x114 - 0x58]; void *P32 f114; u8 pad118[0x2DC - 0x118]; f32 f2DC; u8 pad2E0[0x588 - 0x2E0]; s32 f588; u8 pad58C[0x594 - 0x58C]; s16 f594; u8 pad596[0x64C - 0x596]; s32 f64C; u8 pad650[0x668 - 0x650]; } PL;
typedef struct { f32 a, b, c, d, e, f; s32 f18; f32 f1C; s32 f20; u8 pad24[0xB0 - 0x24]; s32 fB0, fB4, fB8; u8 padBC[0xD0 - 0xBC]; s32 fD0; u8 padD4[0x1E0 - 0xD4]; s32 f1E0, f1E4; u8 pad1E8[0x228 - 0x1E8]; } CM;
typedef struct { u8 pad[0x6C]; void *P32 f6C; u8 pad70[0xD4 - 0x70]; } PS;
typedef struct { u8 pad[0x20]; s32 f20; } MD;
typedef struct { u8 b[0x2C]; } TS;
typedef struct { u8 pad[4]; s8 f4; } SL;
typedef struct { s16 a; u8 c, d, e, f; } SB;
typedef struct { u8 pad[0x5C]; f32 f5C; u8 pad60[8]; f32 f68; u8 pad6C[0x38]; f32 fA4; u8 padA8[8]; f32 fB0; } MS;
extern GS D_80182EA8;
extern s32 D_8017C938;
extern s32 D_8017C888;
extern s32 D_8017C940;
extern s32 D_80174C10;
extern s32 D_80178750;
extern s32 D_80174C38;
extern s32 D_8017C954;
extern s32 D_80174BEC;
extern s32 D_80174C24;
extern s32 D_80174C20;
extern s32 D_8017C1A8;
extern s32 D_80173C3C;
extern s32 D_80174C28;
extern s32 D_80173C38;
extern s32 D_80093F04;
extern s32 D_8017CDF0;
extern s32 D_80091E68;
extern s32 D_80091FCC;
extern s32 D_80173C28;
extern s32 D_80091968;
extern s32 D_80091FD0;
extern s32 D_80173C1C;
extern s32 D_8017C958;
extern s32 D_80184580;
extern s32 D_8017C950;
extern s32 D_80093334;
extern s32 D_80091E5C;
extern s32 D_801839B4;
extern CM D_80090EA0[];
extern s32 D_80173C70;
extern u8 D_800E6E40[];
extern u8 D_00085388[];
extern s32 D_8004BA1C;
extern u8 D_800B55C0[];
extern u8 D_00031880[];
extern s32 D_8017CDE0;
extern s32 D_8017CDD0;
extern f32 D_8017CDE4;
extern f32 D_8017CDE8;
extern f32 D_8017CDD4;
extern f32 D_8017CDD8;
extern u32 D_8018D878;
extern u32 D_80090CF8;
extern T44 D_80091EA0[];
extern s32 D_8017CD30[22];
extern PL D_80170880[];
extern MD *P32 D_80091DFC[];
extern f32 D_800924D8[];
extern PS D_8016BE58[];
extern s32 D_80092B88;
extern MS D_80092500;
extern SL *P32 D_80093350;
extern s32 D_801786C8;
extern f32 D_80174728;
extern s32 D_800B39B0;
extern s32 D_80174C14;
extern CM D_800910C8;
extern SB D_80173BD0[];
extern s32 D_80173BC8;
extern s32 D_80174C48;
extern s32 D_80091E74;
extern s32 D_80091E78;
extern s32 D_80170874;
extern s32 D_80174C4C;
extern s32 D_80091E7C;
extern s32 D_80174720;
extern s32 D_8004B7A0;
extern s32 D_80183A14;
extern s32 D_80174550;
extern u8 D_80091F84[];
extern s32 D_80178608;
extern s32 D_8017C93C;
extern s32 D_8017C110;
extern s32 D_8017CA40;
void func_8004D358(void);
void func_8004E4B0(void);
void func_8007BCA8(void);
void func_8007BA98(void *, void *);
void func_8007BB48(void *, void *);
void func_8005B224(s32, void *, void *);
void func_8010AAC8(void);
void func_800ABA58(s32);
void func_8004D3A8(u8 *buf, s32 size);
void func_800AC1E8(void);
void func_800A6C30(s32);
void func_800A666C(u32 id);
void func_800A9AE8(s32 arg0);
void func_800AE1C8(void);
void func_800AE368(u32 id);
void func_8004E670(s32 i, u8 *a1, u8 *a2);
void func_8004E5F0(s32 i, s32 *dst);
s32 func_8004E6C8(s32 i);
void func_80097040(void);
s32 func_800EAFE8(s32 n);
void func_801342B8(void);
void func_8013C2A0(void);
void func_800521BC(s32);
void func_80146CFC(void);
void func_80097430(void);
void func_801343BC(void);
void func_8014AFC8(void);
void func_8013C334(void);
void func_8004EFFC(u8 *o, u8 *a1);
void func_8004E830(void);
void func_8009B230(void);
s32 *P32 func_8004D7A0(s32 *);
void func_8005CFC4(void);
void func_8005E5A4(s32);
void func_80102850(void);
s32 func_8004D4A8(s32);
void func_80134A44(void);

void func_80052F5C(void) {
    s32 used[13];
    s32 i, j;
    s32 t;
    s32 m;
    f32 f0, f2;

    CM * c;
    D_8017C938 = 1;
    D_8017C888 = 0;
    D_8017C940 = 0;
    D_80174C10 = 0;
    D_80178750 = 0;
    D_80174C38 = 0;
    D_8017C954 = 0;
    D_80174BEC = 0;
    D_80174C24 = 0;
    D_80174C20 = 0;
    D_8017C1A8 = 0;
    D_80173C3C = 0;
    D_80174C28 = 0;
    D_80173C38 = 0;
    D_80093F04 = 0;
    D_8017CDF0 = 0;
    D_80091E68 = D_80182EA8.f16DC;
    D_80091FCC = (D_80182EA8.f16E0 < 3) ^ 1;
    D_80173C28 = D_80182EA8.f16E8;
    D_80091968 = D_80182EA8.f16E4;
    D_80091FD0 = 1 << (D_80182EA8.f16E0 % 3);
#ifdef TARGET_PC
    {   /* port/src/testmode.cpp: one line in the log per race (which mode, track and track layout it loads) */
        extern void xg2_log_race(s32 mode, s32 track, s32 layout, s32 cls, s32 cars);
        xg2_log_race(D_80182EA8.f16D8, D_80182EA8.f16DC, D_80182EA8.f16E0, *(s32 *)((u8 *)&D_80182EA8 + 0xB6C),
                     D_80182EA8.f16E4);
    }
#endif
    if (D_80182EA8.f16D8 == 2) {
        D_80173C1C = 1;
    } else {
        D_80173C1C = 0;
    }
    if (D_80091E68 >= 13 || D_80184580 == 5) {
        D_8017C958 = 1;
    } else {
        D_8017C958 = 0;
    }
    D_8017C950 = D_80173C28;
    if (D_8017C950 == 0) {
        switch (D_80093334 % 9) {
        case 0:
        case 4:
        case 6:
            D_8017C950 = 2;
            break;
        default:
            D_8017C950 = 1;
            break;
        }
    }
    switch (D_8017C950) {
    case 0:
    case 1:
        D_80091E5C = 0;
        break;
    case 2:
        if (D_801839B4 != 0) {
            D_80091E5C = 2;
        } else {
            D_80091E5C = 1;
        }
        break;
    case 3:
        if (D_80182EA8.fB10 != 0) {
            if (D_80182EA8.fB0C != 0) {
                D_80091E5C = 6;
            } else {
                D_80091E5C = 5;
            }
        } else {
            D_80091E5C = 4;
        }
        break;
    case 4:
        D_80091E5C = 3;
        break;
    }
    for (i = 0; i < D_8017C950; i++) {
        c = &D_80090EA0[i];
        c->b = c->c = c->a = 4294967296.0f;
        c->f18 = 0;
        c->f1C = 1.0f;
        c->f20 = 0;
        c->fB4 = 920;
        c->fB0 = 6000;
        c->fB8 = 1;
        c->fD0 = 0;
        c->f1E0 = 0;
        c->f1E4 = 0;
        c->d = c->a;
        c->e = c->d;
        c->f = c->e + 256.0f;
    }
    func_8004D358();
    func_8004E4B0();
    D_80173C70 = 0;
    func_8007BCA8();
    func_8007BA98(D_800E6E40, PC_LNUM(D_00085388, 0x85388));
    func_8007BB48(D_800E6E40, PC_LNUM(D_00085388, 0x85388));
    func_8005B224(D_8004BA1C + 24, D_800E6E40, PC_LNUM(D_00085388, 0x85388));
    func_8007BCA8();
    func_8007BA98(D_800E6E40, PC_LNUM(D_00085388, 0x85388));
    func_8007BB48(D_800E6E40, PC_LNUM(D_00085388, 0x85388));
    if (D_80182EA8.f16D8 == 14) {
        func_8010AAC8();
    }
    func_800ABA58(0);
    func_8004D3A8(D_800B55C0, PC_LNUM(D_00031880, 0x31880));
    func_800AC1E8();
    func_800A6C30(0);
    D_8017CDE0 = 0;
    D_8017CDE4 = 0.0f;
    D_8017CDE8 = 0.0f;
    D_8017CDD0 = 0;
    D_8017CDD4 = 0.0f;
    D_8017CDD8 = -20.0f;
    func_800A666C(D_80091E68);
    func_800A9AE8(0);
    if (D_8018D878 < D_80090CF8) {
        for (;;) {
        }
    }
    for (i = 0; i < D_80173C28; i++) {
        D_80091EA0[i] = D_80182EA8.f16F8[i]->f28;
    }
    for (i = 21; i >= 0; i--) {
        D_8017CD30[i] = 0;
    }
    for (i = 12; i >= 0; i--) {
        used[i] = 0;
    }
    for (i = 0; i < D_80173C28; i++) {
        if (D_80182EA8.f16F8[i]->f8 >= 13) {
            func_800AE1C8();
            break;
        }
    }
    if (i >= D_80173C28 && D_80184580 == 1 && D_80093350->f4 >= 13) {
        func_800AE1C8();
    }
    for (i = 0; i < D_80091968 || (i < 8 && D_80173C1C != 0); i++) {
        if (i < D_80173C28 || D_80182EA8.f16D8 == 14 || D_80182EA8.f16D8 == 10) {
            m = D_80182EA8.f16F8[i]->f8 % 13;
            if (i >= D_80173C28) {
                D_80170880[i].f588 = 1;
            } else {
                D_80170880[i].f588 = 0;
            }
        } else {
            m = 20;
            if (D_80173C1C == 0) {
                m = D_80182EA8.f16F8[i]->f8 + 13;
                D_80170880[i].f2DC = D_800924D8[i - D_80173C28];
                D_80170880[i].f588 = 1;
            } else {
                D_80170880[i].f588 = 3;
            }
        }
        if (D_80182EA8.f16F8[i]->f8 >= 13) {
            if (D_8017C958 != 0) {
                t = D_80091DFC[m]->f20;
                if (D_8017CD30[t] != 0) {
                    D_8016BE58[i].f6C = (void *)PC_ADDR(D_8017CD30[t]);
                } else {
                    func_8004E670(t, &D_80170880[i], &D_8016BE58[i]);
                    D_8017CD30[t] = (s32)D_8016BE58[i].f6C;
                }
                do {
                    D_80170880[i].f64C = 1;
                } while (0);
                f0 = 16.0f;
                f2 = 12.0f;
            } else {
                f2 = -52.0f;
                f0 = -48.0f;
            }
            D_80170880[i].fC = &D_80092500;
            D_80092500.f5C = f0;
            D_80092500.f68 = f0;
            D_80092500.fA4 = f2;
            D_80092500.fB0 = f2;
            if (used[m] == 0) {
                func_800AE368(m);
                used[m] = 1;
            }
        } else if (D_8017C958 == 0) {
            t = D_80091DFC[m]->f20;
            if (t >= 13) {
                t = 13;
            }
            if (D_8017CD30[t] != 0) {
                D_80170880[i].fC = (void *)PC_ADDR(D_8017CD30[t]);
            } else {
                func_8004E5F0((D_80092B88 & 0x400) ? 14 : t, &D_80170880[i]);
                D_8017CD30[t] = (s32)D_80170880[i].fC;
            }
            D_80170880[i].f54 = D_80091DFC[m]->f20;
            D_80170880[i].f64C = 0;
        } else {
            t = D_80091DFC[m]->f20;
            if (D_8017CD30[t] != 0) {
                D_8016BE58[i].f6C = (void *)PC_ADDR(D_8017CD30[t]);
                D_80170880[i].fC = *(void *P32 *)((u8 *)PC_ADDR(D_8017CD30[t]) + 0x30);
                D_80170880[i].f64C = 1;
            } else {
                func_8004E670(t, &D_80170880[i], &D_8016BE58[i]);
                D_8017CD30[t] = (s32)D_8016BE58[i].f6C;
                D_80170880[i].f64C = 1;
            }
        }
        D_80170880[i].f114 = D_80091DFC[m];
        D_80170880[i].f594 = 0;
    }
    if (D_80184580 == 1) {
        if (D_80093350->f4 >= 13) {
            m = D_80093350->f4 % 13;
            if (used[m] == 0) {
                func_800AE368(m);
            }
        } else {
            t = D_80091DFC[D_80093350->f4]->f20;
            if (D_8017CD30[t] == 0) {
                j = t;
                if (D_80092B88 & 0x400) {
                    j = 14;
                    D_8017CD30[t] = func_8004E6C8(j);
                } else {
                    D_8017CD30[t] = func_8004E6C8(j);
                }
            }
        }
    }
    for (; i < 10; i++) {
        D_80170880[i].fC = 0;
    }
    D_801786C8 = 0;
    D_80174728 = 1.0f;
    func_80097040();
    func_800EAFE8(7);
    func_800EAFE8(4);
    if (D_8017C958 == 0) {
        func_801342B8();
    }
    if (D_80173C1C != 0) {
        func_8013C2A0();
    }
    D_800B39B0 = 0;
    func_800521BC(D_80091E68);
    func_80146CFC();
    func_80097430();
    if (D_8017C958 == 0) {
        func_801343BC();
        if (D_80092B88 & 0x400) {
            func_8014AFC8();
        }
    }
    if (D_80173C1C != 0) {
        func_8013C334();
    }
    D_80174C14 = D_8017C950;
    if (D_8017C950 == 1) {
        func_8004EFFC(&D_800910C8, D_80170880);
        D_800910C8.f1E0 = D_8017C950;
    }
    for (i = 0; i < D_8017C950; i++) {
        func_8004EFFC(&D_80090EA0[i], &D_80170880[i]);
    }
    func_8004E830();
    func_8009B230();
    for (i = 0; i < D_80091968 - D_80173C28; i++) {
        D_80173BD0[i].a = 0;
        D_80173BD0[i].c = 0;
        D_80173BD0[i].d = 0;
    }
    D_80173BC8 = 3;
    D_80174C48 = 0;
    if (D_8017C958 != 0) {
        D_80173BC8 = 0;
    }
    if (!(D_80184580 == 14 || D_8017C958 != 0)) {
        D_80091E74 = 0;
    } else {
        D_80091E74 = 661;
    }
    D_80091E78 = 0;
    D_80170874 = 0;
    D_80174C4C = 0;
    D_80091E7C = D_80091E74;
    D_80174720 = *func_8004D7A0(&D_8004B7A0);
    D_80174550 = (s32)(D_80183A14 * 24 + D_80091F84);
    func_8005CFC4();
    func_8005E5A4(0);
    func_80102850();
    if (D_8017C950 >= 3) {
#ifdef TARGET_PC
        /* the second matrix buffer (3-4 players), bigger on PC as 8004EC54's: 500 slots overran at high draw
           distances */
        void *xg2_big_buffer(s32 which, u32 size);
        func_8004D4A8(0xFA00); /* (the N64's, unused: keeps the heap after it where the N64 has it; see 8004EC54) */
        D_80178608 = (s32)xg2_big_buffer(3, 8192 * 128);
#else
        D_80178608 = func_8004D4A8(0xFA00);
#endif
    }
    D_8017C93C = 0;
    D_8017C110 = 1;
    if (D_8017C958 == 0) {
        func_80134A44();
    }
    D_8017CA40 = -1;
}
