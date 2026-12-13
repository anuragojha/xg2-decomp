/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad[0x1F540]; u32 f1F540; u32 f1F544; } FB;
typedef struct { s16 a; u8 b, c, d, e; } P6;
typedef struct { s32 f0; s32 idx; } PI;
typedef struct { u8 padB1C[0xB1C]; s32 fB1C; u8 padB20[0x16E8 - 0xB20]; s32 nhum; u8 pad16EC[0xC]; PI *P32 pl[8]; } GS;
extern GS D_80182EA8;
extern FB *P32 D_80170390;
extern Gfx *P32 D_80173CC0;
extern s32 *P32 D_8017CDDC;
extern u8 D_80174708[], D_80173CE8[], D_80174730[], D_80173C48[], D_80174BD0[], D_801887B8[], D_8016DF70[], D_8016E290[], D_80170310[], D_8018AD28[];
extern u8 D_800956F0[], D_80095B50[], D_80095FB0[];
extern s32 D_80174C18, D_8017C948, D_80174C08, D_80174C00, D_80173D00, D_8017C108, D_80174C30, D_8017CC50, D_8017CA48, D_80173C40, D_8017C960, D_801747C8;
extern s32 D_80173C0C, D_80173BC4, D_80090CFC, D_80090CF8, D_801786B8, D_8017CCCC, D_80174724, D_8017CCD0, D_800924B4;
extern s32 D_80173D08, D_80092B88, D_8017CA44, D_80091E80, D_80091E84, D_80093EDC, D_80093EE0, D_800925C4, D_800924C4;
extern s32 D_800924D0, D_80091E54, D_80173BC0, D_80173C18, D_800925C8;
#ifdef TARGET_PC
/* the port: retraces between frames, 2 as on the N64 (30 fps at most); 1 with Experimental > 60 fps in scenes
   that advance by ticks (port/src/main.cpp decides) */
extern s32 xg2_frame_retraces;
#define XG2_FRAME_RETRACES xg2_frame_retraces
#else
#define XG2_FRAME_RETRACES 2
#endif
extern P6 D_8017CA08[4], D_80192840[];
extern s32 D_80000300;
extern u8 D_803DA400[], D_80000400[], D_80025C00[], D_80400000[], D_80496000[];
void func_80066C44(void);
void func_8004D358(void);
void func_80052BB0(void);
void func_8005C0BC(void);
void func_80063CD8(void);
void func_8004EC54(void);
void func_8007BCD8(void *, void *, s32);
s32 func_8007CD08(void *, s32 *P32 *, s32);
void func_8007CE48(void *, void *, s32);
void func_8006CF98(void *, s32);
void func_80052C88(s32 r, s32 g_, s32 b);
void func_800701C8(void);
void func_800555D8(s32 a0);
void func_80060834(s32 a0);
void func_80070B24(s32 a0);
void func_8005C538(s32);
void func_8005C688(void);
void func_80087318(void *);
void func_80087548(f32);
void func_80087678(f32);
void func_80087A88(s32);
void func_8004D8C0(s32 w, s32 h);
void func_80086D28(void);
s32 func_80086D48(s32);
void func_80086A44(s32);
void func_80086BD4(s32);
s32 func_8006CE9C(void *, s32);
void func_80052D84(f32 a);
void func_800A85BC(u16 *zb);
void func_800876D8(u32);
void func_8004DC24(void *, s32, s32, s32, s32, s32, s32);
void func_80087388(s32);
void func_8007BA98(void *, s32);
void func_80087EAC(void *);
void func_8005CF84(s32 a0);
void func_8005CF9C(s32 a0);
void func_8005C8EC(s32 a, s32 b);
void func_8005C8B8(void);

void func_8005566C(void) {
    P6 *g266_61;
    u8 *gp429;
    s32 snd, f2, f3, n2, n3;
    s32 n2_c69;
    s32 v20, v34;
    u32 v28;
    u32 v2C;
    u32 v30;
    u16 v24;
    void *v38;
    s32 v3C, v40;
    s32 w, k, t;
    Gfx *ge;

    snd = 0;
    v34 = 1;
    f2 = 1;
    n2 = 0;
    n2_c69 = n2;
    n3 = 0;
    D_80173C0C = 0;
    v20 = 0;
    v24 = 0;
    v28 = 0;
    v2C = 0;
    v30 = 0;
    v38 = 0;
    v3C = 0;
    v40 = 0;
    D_80173BC4 = 0;
    func_80066C44();
    func_8004D358();
    func_80052BB0();
    func_8005C0BC();
    func_80063CD8();
    func_8004EC54();
    D_80090CFC = D_80090CF8;
    func_8007BCD8(D_8016DF70, D_8016E290, 32);
    while (func_8007CD08(D_80174708, &D_8017CDDC, 0) != -1) {
    }
    while (func_8007CD08(D_80173CE8, &D_8017CDDC, 0) != -1) {
    }
    D_80174C18 = 19;
    D_8017C948 = 20;
    D_80174C08 = 22;
    D_80174C00 = 23;
    D_80173D00 = 27;
    D_8017C108 = 28;
    if (D_801786B8 == 0) {
        D_80170390[0].f1F540 = (u32)D_80000400;
        D_80173BC0 = (u32)D_803DA400;
        D_80170390[1].f1F540 = (u32)D_80025C00;
    } else {
        D_80170390[0].f1F540 = (u32)D_80400000;
        D_80173BC0 = 0x8076A000;
        D_80170390[1].f1F540 = (u32)D_80496000;
    }
    D_8017CCCC = D_80174724;
    if (D_80174724 < 0) {
        D_8017CCD0 = 0;
    } else {
        D_8017CCD0 = 1;
    }
    D_800924B4 = 0;
    func_8006CF98(D_80170390, 0);
    f3 = 2;
    func_80052C88(0, 0, 0);
    func_800701C8();
    func_800555D8(D_80174708);
    func_80060834(D_80174708);
    func_80070B24(D_80173C48);
    func_8007CE48(D_80174730, &D_80174C18, 0);
    func_8005C538(0);
    func_8005C688();
    for (;;) {
        func_8007CD08(D_80174708, &D_8017CDDC, 1);
        switch (*D_8017CDDC) {
        case 2:
            D_80173D08++;
            if (D_80173C0C != 0) {
                if (++D_80173C0C == 24) {
                    switch (D_80000300) {
                    case 0:
                        func_80087318(D_80095B50);
                        break;
                    case 1:
                        func_80087318(D_800956F0);
                        break;
                    case 2:
                        func_80087318(D_80095FB0);
                        break;
                    }
                    func_80087548(1.0f);
                    func_80087678(1.0f);
                    func_80087A88(1);
                }
            }
            if (f2 & 3) {
                w = 320;
                if (D_80182EA8.fB1C != 0) {
                    w = 448;
                }
            } else if (D_80092B88 & 0x1000) {
                w = 192;
            } else {
                w = 320;
                if (D_80182EA8.fB1C != 0) {
                    w = 448;
                }
            }
            if (D_8017CA44 != w && v34 != 0) {
                D_801786B8 = w > 320;
                func_8004D8C0(w, w * 240 / 320);
                if (D_801786B8 == 0) {
                    D_80173BC0 = (u32)D_803DA400;
                    D_80170390[0].f1F540 = (u32)D_80000400;
                    D_80170390[1].f1F540 = (u32)D_80025C00;
                } else {
                    D_80173BC0 = 0x8076A000;
                    D_80170390[0].f1F540 = (u32)D_80400000;
                    D_80170390[1].f1F540 = (u32)D_80496000;
                }
                v24 = 1;
                v20 = 1;
            }
            if (D_8017CCD0 != 0) {
                if (D_80091E80 != 0) {
                    D_80091E84 = 1;
                    D_8017CCD0 = 0;
                    func_8007CE48(D_80173C48, &D_80174C30, 0);
                } else if (D_80093EDC == 0 && D_80093EE0 != 0) {
                    func_8007CE48(D_801887B8, &D_8017C948, 0);
                }
            }
            if (v2C != 0) {
                func_8007CE48(D_80174708, &D_8017CC50, 0);
            }
            if (snd == 0 && D_800925C4 != 0) {
                if (D_800924C4 != 0) {
                    func_80086D28();
                    v2C = 1;
                    snd = 1;
                } else {
                    func_8007CE48(D_80174708, &D_8017CC50, 0);
                    v2C = 1;
                    snd = 1;
                }
            }
            if (v34 != 0 && D_800924D0 >= XG2_FRAME_RETRACES && v30 == 0 && (!(f2 & 8) || n2_c69 < 2) && (!(f3 & 8) || n3 < 2)) {
                if (D_80173C0C < 24) {
                    if (D_80173BC4 == 4) {
                        func_8007CE48(D_80174BD0, &D_8017CA48, 0);
                        D_80173BC4++;
                    }
                    if (D_80173BC4 < 4) {
                        v34 = 0;
                        v38 = &D_80170390[D_800924B4];
                        ge = D_80173CC0 - 11;
#ifdef TARGET_PC
                        /* the list lives in the port's big buffer (8006CF98), not after the frame's header: measure
                           from where it starts there, plus the 0x58-byte header the N64 counts. From v38 it was the
                           distance between two unrelated buffers, which moved with every build */
                        {
                            extern Gfx *P32 D_8017C8A8;
                            v3C = (ge - D_8017C8A8) * sizeof(Gfx) + 0x58;
                        }
#else
                        v3C = (ge - (Gfx *)v38) * sizeof(Gfx);
#endif
                        if (snd == 0) {
                            func_8007CE48(D_80174708, &D_8017CC50, 0);
                        }
                        if (v20 != 0) {
                            v38 = 0;
                            v20 = 0;
                            v34 = 1;
                        }
                        D_800924B4 ^= 1;
                        if (!(f2 & ~0x10)) {
                            t = D_80091E54;
                            D_80091E54 = 0;
                            func_8006CF98(&D_80170390[D_800924B4], 0);
                            D_80091E54 = t;
                        } else {
                            func_8006CF98(&D_80170390[D_800924B4], 0);
                        }
                        if (!(f2 & ~0x10)) {
                            f2 |= 8;
                        }
                        if (!(f3 & ~0x10)) {
                            f3 |= 8;
                        }
                        if (f2 & 8) {
                            v40 = 1;
                        } else if (f3 & 8) {
                            func_8007CE48(D_80174730, &D_80174C00, 0);
                        } else {
                            func_80052C88(0, 0, 0);
                            func_8007CE48(D_80174708, &D_80173C40, 0);
                        }
                        v30 = 1;
                        D_800924D0 = 0;
                    }
                }
            }
            D_800924D0++;
            if (D_80173BC4 == 0 && (n2_c69 < 3 || v40 != 0) && n3 < 3) {
                if (!(f2 & 1)) {
                    for (k = 0; k < D_80182EA8.nhum; k++) {
                        D_8017CA08[k] = D_80192840[D_80182EA8.pl[k]->idx];
                    }
                    for (; k < 4; k++) {
                        D_8017CA08[k].a = 0;
                        D_8017CA08[k].b = 0;
                        D_8017CA08[k].c = 0;
                        D_8017CA08[k].d = 0;
                    }
                } else {
                    g266_61 = D_8017CA08;
                    for (k = 0; k < 4; k++) {
                        g266_61[k] = D_80192840[k];
                    }
                }
                if (!(f2 & 7)) {
                    if (v40 != 0) {
                        func_8007CE48(D_80174BD0, &D_80174C08, 0);
                    } else {
                        func_8007CE48(D_80174BD0, &D_8017C948, 0);
                    }
                    f2 |= 0x10;
                    n2_c69++;
                }
                if (!(f3 & 7)) {
                    func_8007CE48(D_80174730, &D_8017C948, 0);
                    f3 |= 0x10;
                    n3++;
                }
            }
            if (v40 != 0) {
                func_8007CE48(D_80174BD0, &D_80174C00, 0);
                v40 = 0;
            }
            break;
        case 9:
            if (f2 & 8) {
                f2 &= ~8;
                if (f3 & 8) {
                    func_8007CE48(D_80174730, &D_80174C00, 0);
                    break;
                }
            } else if (f3 & 8) {
                f3 &= ~8;
            }
            if (D_80173C0C != 0) {
                func_80052D84(D_80173C0C * 0.06666667f);
            }
            func_800701C8();
            v30 = 0;
            break;
        case 7:
            v34 = 1;
            if (D_80173BC4 != 0) {
                D_80173BC4++;
            }
            break;
        case 4:
            if (!(f2 & 3)) {
#ifdef TARGET_PC
                {   /* the depth at the flares, from the graphics card (port/src/flarez.cpp); that RAM is in use */
                    extern u16 xg2_flare_zbuf[];
                    func_800A85BC(xg2_flare_zbuf);
                }
#else
                func_800A85BC(D_803DA400);
#endif
            }
            func_800876D8(D_80170390[D_800924B4 ^ 1].f1F540);
            func_80087A88(0);
            func_8007CE48(D_80174708, &D_8017C960, 0);
            if (v24 != 0) {
                func_8004DC24(D_80170310, D_8017CA44, D_80173C18, 0, 0, 0, 0);
                v24 = 0;
                func_80087318(D_80170310);
                func_80087388(66);
            }
            break;
        case 3:
            if (v2C != 0 && D_80173C0C < 24) {
                v2C = 0;
                if (D_800924C4 != 0 && func_80086D48(D_800924C4) != 0) {
                    v28 = 1;
                } else {
                    v28 = 0;
                }
                func_8005C538(0);
                snd = 1;
            } else {
                if (v28 != 0) {
                    func_80086A44(D_800924C4);
                    v28 = 0;
                    func_80086BD4(D_800924C4);
                } else if (v38 != 0) {
                    D_800924C4 = func_8006CE9C(v38, v3C);
                    v38 = 0;
                } else {
                    D_800924C4 = 0;
                }
                if (snd != 0) {
                    snd = 0;
                    func_8005C688();
                }
                snd = 0;
            }
            break;
        case 28:
            D_8017CCD0 = 1;
            D_80091E84 = 0;
            break;
        case 1:
            func_8007BA98(D_8018AD28, 64);
            func_80087EAC(D_80192840);
            if (!(f2 & 7)) {
                D_800925C8 = (f3 ^ 1) & 1;
                func_8007CE48(D_80174730, &D_80173D00, 0);
            } else {
                D_8017CCD0 = 1;
                D_80091E84 = 0;
            }
            break;
        case 8:
            D_80173C0C = 1;
            func_8005CF84(0);
            func_8005CF9C(0);
            func_8005C8EC(15, 0);
            func_8005C8B8();
            break;
        case 10:
            if (--n2_c69 == 0) {
                f2 &= ~0x10;
            }
            break;
        case 11:
            f2 &= ~2;
            f2 |= 4;
            func_8007CE48(D_80174730, &D_801747C8, 0);
            break;
        case 12:
            if (--n3 == 0) {
                f3 &= ~0x10;
            }
            break;
        case 13:
            f3 &= ~2;
            break;
        case 14:
            if (f2 & 1) {
                func_8007CE48(D_80174BD0, &D_80174C18, 0);
                f2 &= ~1;
                f2 |= 2;
            }
            break;
        case 15:
            f2 |= 1;
            break;
        case 16:
            f2 &= ~4;
            break;
        case 17:
            if (f3 & 1) {
                func_8007CE48(D_80174730, &D_80174C18, 0);
                f3 &= ~1;
                f3 |= 2;
            }
            break;
        case 18:
            f3 |= 1;
            break;
        case 25:
            D_80173BC4 = 0;
            break;
        case 5:
        case 6:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 26:
        case 27:
            break;
        }
    }
}
