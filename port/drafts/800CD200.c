/* CC_FLAGS: -fforce-addr */
typedef struct { s32 f0; s32 f4; s32 f8; u8 fC[8]; u8 f14; u8 pad15[0xF]; s32 f24; } DRV;
typedef struct { u8 pad0[0x2B0]; s32 laps[7]; s32 f2CC; s32 f2D0; u8 pad2D4[0x30C - 0x2D4]; f32 f30C; u8 pad310[0x588 - 0x310]; s32 f588; u8 pad58C[0x668 - 0x58C]; } PS;
typedef struct { s32 f0; DRV *P32 drv; PS *P32 ps; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; } EN;
typedef struct { s32 id; s32 time; } RS;
typedef struct { s8 f0; s8 f1; u8 pad2[10]; } CUP;
typedef struct { s32 time; u8 car; char name[11]; } REC;
typedef struct { u8 pad[120]; REC rec[6]; } TRK;
typedef struct {
    s32 f0;
    TRK trk[27];
} GT;
typedef struct {
    u8 pad0[0xB24];
    s32 fB24[5];
    s32 fB38[13];
    s32 fB6C;
    u8 padB70[0xB80 - 0xB70];
    s32 fB80;
    u8 padB84[0x1108 - 0xB84];
    s32 f1108;
    u8 pad110C[0x16D8 - 0x110C];
    s32 mode;
    s32 track;
    s32 cls;
    u8 pad16E4[0x16F8 - 0x16E4];
    DRV *P32 ptrs[8];
    s32 f1718[8];
} GG;
typedef struct { s32 w[6]; } W6;
typedef struct { u8 padD8[0xD8]; W6 fD8; u8 padF0[0x138 - 0xF0]; W6 f138; u8 pad150[0x1E0 - 0x150]; W6 f1E0; } OBJ;
typedef struct { u8 pad0[0xC]; void *P32 fC; s32 f10; s32 f14; } MN;
typedef struct { u8 pad[0x31C]; s32 f31C[4]; } SV;
typedef struct { s32 time; } Q4;

extern GG D_80182EA8;
extern u32 D_80184580;
extern EN *P32 D_800E6484;
extern EN *P32 D_800E6490[];
extern RS D_80173D10[];
extern PS D_80170880[];
extern DRV *P32 D_801845A0;
extern SV D_801887D0;
extern MN D_800E3F10, D_800E3F5C;
extern Q4 *P32 D_80093350;
extern u16 D_800E6480, D_800E64B4, D_800E64B6, D_800E655A, D_800E6558, D_800B3A20;
extern u16 D_800E6580[], D_800E6780[], D_800E6990[], D_800E6980;
extern u16 D_800E3E40[], D_800E3E80[];
extern u8 D_800E3E44[], D_800E3E4C[], D_800E3E5C[];
extern u8 *P32 D_800E3E88[];
extern void *P32 D_800E1F68;
extern u8 D_800E1EF0[];
extern u8 D_80182280[], D_80181F00[];
extern s32 D_801822E0[], D_80181FD0[];
extern s32 D_800E6520[];
extern s32 D_800E64B8, D_80173C28, D_801786C8, D_80092B64, D_800E64B0, D_800E64C8, D_800E64CC, D_800E64D0, D_800E64D4, D_800E64D8, D_800E64DC, D_800E64E0;
extern s32 D_800E64F0, D_800E64F4, D_800E64F8, D_800E64C0, D_800E6508, D_800E6540, D_800E6510, D_800E64C4, D_8017C958;
extern s32 D_800E4700, D_800B3320, D_80092B8C, D_80183FB0, D_80174C28, D_80174C24, D_80183FAC, D_800E4438, D_800E6500, D_800E6504;
extern s32 D_800E650C, D_800E64FC, D_80183A28, D_80183FB8, D_800E6984, D_800E655C, D_800E64BC, D_800E3F20, D_800E6548, D_800E6544;
extern s32 D_800E654C, D_800E6554, D_80173D08;
#ifdef TARGET_PC
s32 xg2_cheats_entered(void); /* port/src/menu.cpp: D_80092B8C, or 0 with "Save progress with cheats on" chosen */
#define D_80092B8C xg2_cheats_entered()
#endif
extern void *P32 D_800E6550;
void func_80056424(void);
u16 func_80063730(s32);
s32 func_800639B0(u16 i);
u16 func_80063B0C(s32);
void func_800CCBE8(s32 save);
void func_800CCF40(void);
s32 func_800CD0FC(EN *, EN *);
s32 func_800CD188(EN *, EN *);
s32 func_800CD1BC(EN *, EN *);
CUP *P32 func_800669F8(s32);
void func_800DF4C0(s32 *);
s32 func_800DF2B0(void);
s32 func_80070ED4(void);
s32 func_80061894(s32 a0);
u16 *P32 func_80061F0C(s32 a0, s32 a1, s32 a2);
void func_80065618(u16 *dst, u16 *src);
void func_80065648(u16 *, u16 *);
void func_8005C88C(s32 a0);
s32 func_8004E6C8(s32 i);
s32 func_8004E6F4(s32 i);
void func_800AE368(u32 id);
void func_800C9138(MN *, s32);

#define TOPMAX(a, b) { s32 v_ = (a); if (v_ < (b)) v_ = (b); (a) = v_; }

void func_800CD200(void) {
    s32 *gp14;
    s32 k125_7;
    s32 *g200_20;
    EN *en;
    EN *e;
    EN *w;
    DRV *d;
    CUP *cup;
    OBJ *o;
    u8 *s;
    s32 i, j, sorted, x;
    s32 ann;
    s32 rew;
    EN *tp;
    PS *p;

    ann = 0;
    rew = 0;
    func_80056424();
    D_800E64B8 = 0;
    D_80173C28 = 0;
    D_800E64B0 = D_801786C8;
    D_80092B64 = 1;
    D_800E6480 = func_80063730(D_801786C8 * sizeof(EN));
    en = PC_ADDR(func_800639B0(D_800E6480));
    D_800E6484 = en;
    D_800E64C8 = -1;
    D_800E64CC = 1;
    D_800E64D0 = 0;
    D_800E64D4 = 0;
    D_800E64D8 = 0;
    D_800E64DC = 0;
    D_800E64E0 = 0;
    D_800E64F0 = -1;
    D_800E64F4 = -1;
    D_800E64F8 = -1;
    D_800E64C0 = 1;
    D_800E6508 = 0;
    D_800E6540 = 0;
    D_800E6510 = 3;
    k125_7 = 359999;
    for (i = 0; i < D_800E64B0; i++) {
        en[i].f0 = D_80173D10[i].id;
        en[i].drv = D_80182EA8.ptrs[en[i].f0];
        p = en[i].ps = &D_80170880[en[i].f0];
        gp14 = &D_8017C958;
        en[i].fC = D_80173D10[i].time;
        en[i].f1C = i;
        en[i].f20 = -1;
        if (p->f588 != 5) {
            s32 x_b;
            x_b = p->f2CC;
            if (i != 0) {
                x_b += 7;
                en[i].f14 = x_b - i;
            } else {
                en[i].f14 = x_b + 8;
            }
        } else {
            en[i].f14 = 0;
        }
        en[i].f18 = en[i].f14;
        if ((*gp14) == 0 && D_80182EA8.mode != 4 && i > 0) {
            if (en[i].fC >= 0 && en[i - 1].fC >= 0 && en[i - 1].fC >= en[i].fC) {
                en[i].fC = en[i - 1].fC + 1;
            }
        }
        if (en[i].fC > k125_7) {
            en[i].fC = k125_7;
        }
        for (j = 0; j < 3; j++) {
            if (en[i].ps->laps[j] > 35999) {
                en[i].ps->laps[j] = 35999;
            }
        }
        en[i].f10 = en[i].fC - en[0].fC;
        if (en[i].f10 < 0) {
            en[i].f10 = 0xFFFF;
        }
        D_800E6490[i] = &D_800E6484[i];
    }
    switch (D_80184580) {
    case 6:
    case 7:
    case 8:
    case 9:
        D_800E64C4 = 1;
        D_800E64CC = 2;
        func_800CCBE8(0);
        for (i = 0; i < D_800E64B0; i++) {
            D_80182EA8.f1718[i] = D_800E6484[i].f0;
            if (D_800E6484[i].drv->f24 != 0 && i < 7 && D_800E6484[i].fC >= 0 && D_80182EA8.mode != 9) {
                if (!(D_800E6484[i].ps->f2D0 & 1)) {
                    D_800E6484[i].f14++;
                }
                if (!(D_800E6484[i].ps->f2D0 & 4)) {
                    D_800E6484[i].f14++;
                }
                if (D_800E6484[i].ps->f2D0 & 0x80) {
                    D_800E6484[i].f14++;
                }
            }
            D_800E6484[i].drv->f0 += D_800E6484[i].f14;
            D_800E6484[i].drv->fC[i]++;
        }
        do {
            sorted = 1;
            for (i = 0; i < D_800E64B0 - 1; i++) {
                if (func_800CD0FC(D_800E6490[i], D_800E6490[i + 1]) > 0) {
                    sorted = 0;
                    tp = D_800E6490[i];
                    D_800E6490[i] = D_800E6490[i + 1];
                    D_800E6490[i + 1] = tp;
                }
            }
        } while (sorted == 0);
        cup = &func_800669F8(D_80182EA8.mode)[D_80182EA8.fB80];
        D_800E64C8 = cup->f1;
        D_800E64C0 = 0;
        g200_20 = &D_800E64C8;
        for (i = 0; i < D_800E64B0; i++) {
            if (D_800E6484[i].drv->f24 != 0) {
                D_800B3320 = D_800E6484[i].drv->f8 % 13;
                d = D_800E6484[i].drv;
                D_800E4700 = d->f4;
                if (!(D_800E6484[i].drv->f0 < (*g200_20))) {
                    D_800E64C0 = 1;
                    break;
                }
            }
        }
        if (cup[1].f0 >= 0) {
            if (D_800E64C0 == 0) {
                D_800E6510 = 5;
            }
        } else {
            w = D_800E6490[0];
            if (w->drv->f24 != 0 && D_800E64C0 != 0) {
                D_800B3320 = w->drv->f8 % 13;
                D_800E6510 = 6;
                D_800E6508 = 1;
                D_800E4700 = w->drv->f4;
                if (D_80092B8C != 0) {
                    ann = 6;
                    rew = 8;
                } else if (w->drv->f8 >= 10) {
                    ann = 6;
                    rew = 7;
                } else {
                    if (D_80182EA8.mode == 6) {
                        ann = 1;
                        if (D_80182EA8.fB24[0] != 0) {
                            ann = 6;
                        }
                        rew = 1;
                        if (D_80182EA8.fB6C >= 2 && w->drv->fC[0] >= 4) {
                            D_80182EA8.fB24[0] = 4;
                        } else {
                            TOPMAX(D_80182EA8.fB24[0], D_80182EA8.fB6C + 1);
                        }
                    } else if (D_80182EA8.mode == 7) {
                        ann = 2;
                        if (D_80182EA8.fB24[1] != 0) {
                            ann = 6;
                        }
                        rew = 2;
                        if (D_80182EA8.fB6C >= 2 && w->drv->fC[0] >= 8) {
                            D_80182EA8.fB24[1] = 4;
                        } else {
                            TOPMAX(D_80182EA8.fB24[1], D_80182EA8.fB6C + 1);
                        }
                    } else if (D_80182EA8.mode == 8) {
                        ann = 3;
                        if (D_80182EA8.fB24[2] != 0) {
                            ann = 6;
                        }
                        rew = 3;
                        if (D_80182EA8.fB6C >= 2 && w->drv->fC[0] >= 12) {
                            D_80182EA8.fB24[2] = 4;
                        } else {
                            TOPMAX(D_80182EA8.fB24[2], D_80182EA8.fB6C + 1);
                        }
                    } else if (D_80182EA8.mode == 9) {
                        ann = 6;
                        if (D_80182EA8.fB6C >= 2) {
                            rew = 9;
                            if (D_80182EA8.fB38[D_800E6484->drv->f8 % 13] == 0) {
                                D_80182EA8.fB38[D_800E6484->drv->f8 % 13] = 1;
                                ann = 5;
                            }
                        } else {
                            rew = 5;
                        }
                        if (D_80182EA8.fB6C >= 2 && D_800E6490[0]->drv->fC[0] >= 12) {
                            D_80182EA8.fB24[3] = 4;
                        } else {
                            TOPMAX(D_80182EA8.fB24[3], D_80182EA8.fB6C + 1);
                        }
                    }
                }
            } else {
                for (i = 0; i < D_800E64B0; i++) {
                    if (D_800E6484[i].drv->f24 != 0) {
                        D_800B3320 = D_800E6484[i].drv->f8 % 13;
                        break;
                    }
                }
                D_800E6510 = 5;
            }
            if (D_800E64C0 != 0) {
                D_800E64C8 = -1;
                D_800E64C0 = 0;
            }
        }
        break;
    case 10:
        D_800E64C4 = 1;
        func_800CCBE8(0);
        e = D_800E6484;
        if (e->drv->f24 == 0) {
            w = e + 1;
            D_800E64C0 = 0;
            D_800E6510 = 5;
            D_800E4700 = w->drv->f4;
            D_800B3320 = w->drv->f8 % 13;
        } else if (e->ps->f588 == 5) {
            D_800E64C0 = 0;
            D_800E6510 = 5;
            D_800E4700 = e->drv->f4;
            D_800B3320 = e->drv->f8 % 13;
        } else if (D_80182EA8.fB80 + 1 >= 12) {
            D_800E64C0 = 0;
            D_800E6510 = 6;
            D_800E6508 = 1;
            D_800E4700 = e->drv->f4;
            D_800B3320 = e->drv->f8 % 13;
            if (D_80092B8C != 0) {
                sorted = 6;
                rew = 8;
            } else {
                rew = 7;
                if (D_800E6490[0]->drv->f8 < 10) {
                    TOPMAX(D_80182EA8.fB24[4], D_80182EA8.fB6C + 1);
                    rew = 4;
                }
                ann = 6;
            }
        }
        break;
    case 11:
        if (D_80183FB0 >= 3) {
            if (D_80174C28 != 0) {
                if (D_800E6484->drv->f4 == D_80174C24) {
                    EN t;
                    t = D_800E6484[0];
                    D_800E6484[0] = D_800E6484[1];
                    D_800E6484[1] = t;
                }
                e = D_800E6484;
                e[0].fC = -1;
                e[0].f20 = -1;
                e[1].f20 = -1;
                e[0].f0 = 0;
                e[0].f10 = 0;
                e[0].f14 = 0;
                e[0].f1C = 0;
                e[1].f0 = 1;
                do {
                    e[1].fC = 0;
                    e[1].f10 = 0;
                } while (0);
                do {
                    e[1].f14 = 0;
                } while (0);
                e[1].f1C = 1;
                e[1].drv->f14 = 4;
            } else {
                do {
                    sorted = 1;
                    for (i = 0; i < D_800E64B0 - 1; i++) {
                        if (func_800CD188(&D_800E6484[i], &D_800E6484[i + 1]) > 0) {
                            EN t;
                            t = D_800E6484[i];
                            D_800E6484[i] = D_800E6484[i + 1];
                            D_800E6484[i + 1] = t;
                            sorted = 0;
                        }
                    }
                } while (sorted == 0);
                e = D_800E6484;
                if (e->ps->f30C < 15.0f) {
                    e[1].drv->f14 = 1;
                } else if (e->ps->f30C < 33.0f) {
                    e[1].drv->f14 = 2;
                } else if (e->ps->f30C < 66.0f) {
                    e[1].drv->f14 = 3;
                } else {
                    e[1].drv->f14 = 4;
                }
            }
            D_800E64CC = 0;
        } else {
            if (D_80174C28 != 0) {
                if (D_800E6484->drv->f4 == D_80174C24) {
                    EN t;
                    t = D_800E6484[0];
                    D_800E6484[0] = D_800E6484[1];
                    D_800E6484[1] = t;
                }
                e = D_800E6484;
                e[0].f0 = 0;
                e[0].fC = 0;
                e[0].f10 = 0;
                e[0].f14 = 0;
                e[0].f1C = 0;
                e[0].f20 = -1;
                e[0].ps->laps[0] = -1;
                e[0].ps->laps[1] = -1;
                e[0].ps->laps[2] = -1;
                e[1].f0 = 1;
                e[1].fC = -1;
                e[1].f10 = 0;
                e[1].f14 = 0;
                e[1].f1C = 1;
                e[1].f20 = -1;
                e++;
                e->ps->laps[0] = -1;
                e->ps->laps[1] = -1;
                e->ps->laps[2] = -1;
                e->drv->f14 = 4;
            } else {
                func_800CCBE8(0);
                e = D_800E6484;
                w = e + 1;
                if (e[1].f10 < 120) {
                    w->drv->f14 = 1;
                } else if (e[1].f10 < 240) {
                    w->drv->f14 = 2;
                } else if (e[1].f10 < 600) {
                    w->drv->f14 = 3;
                } else {
                    w->drv->f14 = 4;
                }
            }
        }
        e = D_800E6484;
        e[1].drv->f0 = D_80183FAC;
        D_800E64C4 = 0;
        d = e->drv;
        D_800E4700 = e->drv->f4;
        D_800B3320 = d->f8 % 13;
        break;
    case 2:
        e = D_800E6484;
        D_800E64B0 = 1;
        e->drv = D_801845A0;
        e->f0 = 0;
        e->ps = D_80170880;
        e->fC = 0;
        e->f10 = 0;
        e->f1C = 0;
        e->f20 = -1;
        e->f14 = 0;
        func_800CCF40();
        D_800E64C4 = 0;
        D_800E64CC = 0;
        break;
    case 1:
        func_800CCBE8(1);
        D_800E64C4 = 0;
        D_800E64CC = 0;
        break;
    case 3:
        D_800E64C4 = 0;
        func_800CCBE8(0);
        if (D_800E6484->ps->f588 != 5) {
            D_800E6484->drv->f0++;
        }
        do {
            sorted = 1;
            for (i = 0; i < D_800E64B0 - 1; i++) {
                if (func_800CD1BC(D_800E6490[i], D_800E6490[i + 1]) > 0) {
                    sorted = 0;
                    tp = D_800E6490[i];
                    D_800E6490[i] = D_800E6490[i + 1];
                    D_800E6490[i + 1] = tp;
                }
            }
        } while (sorted == 0);
        D_800E64CC = 2;
        break;
    case 4:
    case 5:
        D_800E64C4 = 0;
        do {
            sorted = 1;
            for (i = 0; i < D_800E64B0 - 1; i++) {
                if (func_800CD188(&D_800E6484[i], &D_800E6484[i + 1]) > 0) {
                    EN t;
                    t = D_800E6484[i];
                    D_800E6484[i] = D_800E6484[i + 1];
                    D_800E6484[i + 1] = t;
                    sorted = 0;
                }
            }
        } while (sorted == 0);
        e = D_800E6484;
        if (e->fC < 0 && e[1].fC >= 0) {
            e->drv->f0++;
        }
        do {
            sorted = 1;
            for (i = 0; i < D_800E64B0 - 1; i++) {
                if (func_800CD1BC(D_800E6490[i], D_800E6490[i + 1]) > 0) {
                    sorted = 0;
                    tp = D_800E6490[i];
                    D_800E6490[i] = D_800E6490[i + 1];
                    D_800E6490[i + 1] = tp;
                }
            }
        } while (sorted == 0);
        D_800E64CC = 1;
        break;
    default:
        func_800CCBE8(0);
        D_800E64C4 = 0;
        break;
    }
    if (D_80182EA8.mode == 5 || (D_80182EA8.mode == 11 && D_80182EA8.f1108 >= 3)) {
        D_800B3320 += 13;
    }
    func_800DF4C0(&D_800E4438);
    if (func_800DF2B0() == 0) {
        D_800E64C0 = 0;
    }
    if (D_800E64C0 != 0) {
        switch (D_80184580) {
        case 6:
            D_800E6500 = 0;
            D_800E6504 = 0;
            D_800E64FC = D_800E650C = D_80183A28 == 1;
            break;
        case 7:
            D_800E6500 = 0;
            D_800E6504 = 0;
            D_800E64FC = D_800E650C = D_80183A28 == 3;
            break;
        case 8:
        case 9:
        case 10:
            D_800E64FC = D_800E650C = (D_80183A28 == 3 || D_80183A28 == 7);
            D_800E6500 = 0;
            D_800E6504 = 0;
            break;
        case 11:
            D_800E64FC = 0;
            D_800E6500 = 1;
            D_800E6504 = 0;
            D_800E650C = D_80183FB8 == 0;
            break;
        case 1:
            D_800E64FC = 0;
            D_800E6500 = 0;
            x = 0;
            if (D_800E1F68 == D_800E1EF0) {
                x = D_800B3A20 > 0;
            }
            D_800E650C = x;
            D_800E6504 = x;
            break;
        default:
            D_800E64FC = 0;
            D_800E6500 = 0;
            D_800E6504 = 0;
            D_800E650C = 0;
            break;
        }
    } else {
        D_800E64FC = 0;
        D_800E6500 = 0;
        D_800E6504 = 0;
        D_800E650C = 0;
    }
    for (i = 0; i < 4; i++) {
        D_800E6520[i] = D_801887D0.f31C[i] == 5;
    }
    if (D_800E6540 != 0) {
        D_800E6984 = 0;
    } else if (func_80070ED4() >= 0) {
        D_800E6984 = 2;
    } else {
        D_800E6984 = 1;
    }
    if (D_80182EA8.mode == 5 || (D_80182EA8.mode == 11 && D_80182EA8.f1108 >= 3)) {
        x = 0x8C;
    } else {
        x = 0x66;
    }
    D_800E64B4 = func_80063B0C(x);
    D_800E64B6 = func_80063B0C(0x84);
    o = PC_ADDR(func_800639B0(D_800E64B4));
    if (D_80182EA8.mode == 5 || (D_80182EA8.mode == 11 && D_80182EA8.f1108 >= 3)) {
        o->fD8 = o->f138;
    } else {
        o->fD8 = o->f1E0;
    }
    o = PC_ADDR(func_800639B0(D_800E64B6));
    o->fD8 = o->f138;
    D_800E655A = func_80063B0C(0x6E);
    D_800E655C = 0;
    D_800E64BC = 0;
    if (D_80184580 < 6) {
        D_800E3F10.fC = D_800E3E5C;
        D_800E3F10.f10 = 4;
        D_800E3F10.f14 = 0;
    } else if (D_80184580 < 12) {
        if (D_800E64C0 != 0) {
            D_800E3F10.fC = D_800E3E4C;
            D_800E3F10.f10 = 2;
            D_800E3F10.f14 = 0;
        } else {
            D_800E3F10.fC = D_800E3E44;
            D_800E3F10.f10 = 1;
            D_800E3F10.f14 = 0;
        }
    }
    D_800E6580[0] = 0;
    if (D_800E3F20 >= 2) {
        func_80065648(D_800E6580, PC_ADDR(func_80061894(0x97)));
    }
    if (D_800E64CC > 0) {
        if (D_800E6580[0] != 0) {
            func_80065648(D_800E6580, D_800E3E40);
        }
        func_80065648(D_800E6580, PC_ADDR(func_80061894(0x98)));
        x = 0x92;
    } else {
        x = 0x92;
    }
    if (D_800E6504 == 0) {
        x = 0x91;
        if (D_800E64FC == 0 && D_800E6500 == 0 && D_800E6508 == 0) {
            x = 0x93;
        }
        func_80065618(D_800E6780, PC_ADDR(func_80061894(x)));
    } else {
        func_80065618(D_800E6780, PC_ADDR(func_80061894(x)));
    }
    if (D_800E6580[0] != 0) {
        func_80065648(D_800E6780, D_800E3E40);
        func_80065648(D_800E6780, D_800E6580);
    }
    D_800E6980 = 0;
    switch (D_80184580) {
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        for (i = 0; i < D_800E64B0; i++) {
            d = D_800E6484[i].drv;
            if (d->f24 != 0) {
                D_800E654C = d->f8 % 13;
                if (D_800E64C0 != 0) {
                    if (i == 0) {
                        D_800E6548 = 1;
                    } else {
                        D_800E6548 = 0;
                    }
                    D_800E6544 = 0;
                } else if (D_800E6508 != 0) {
                    D_800E6548 = 1;
                    D_800E6544 = 1;
                } else {
                    D_800E6548 = -1;
                    D_800E6544 = -1;
                }
                break;
            }
        }
        break;
    case 0:
        for (i = 0; i < D_800E64B0; i++) {
            d = D_800E6484[i].drv;
            if (d->f24 != 0) {
                D_800E654C = d->f8 % 13;
                if (i == 0) {
                    D_800E6548 = 1;
                } else if (i == 1 || i == 2) {
                    D_800E6548 = 0;
                } else {
                    D_800E6548 = -1;
                }
                break;
            }
        }
        D_800E6544 = 0;
        break;
    case 1:
        e = D_800E6484;
        x = e->ps->laps[0];
        D_800E654C = e->drv->f8 % 13;
        if (x < 0) {
            D_800E6548 = 0;
            D_800E6544 = 0;
        } else if (D_800E6540 == 0 && x >= D_80093350->time) {
            D_800E6548 = -1;
            D_800E6544 = -1;
        } else {
            D_800E6548 = 1;
            D_800E6544 = 1;
        }
        break;
    case 2:
        e = D_800E6484;
        D_800E654C = e->drv->f8 % 13;
        if (D_800E6540 == 0 && ((GT *)&D_80182EA8)->trk[D_80182EA8.track].rec[D_80182EA8.cls].time >= e->ps->f2CC) {
            D_800E6548 = -1;
            D_800E6544 = -1;
        } else {
            D_800E6548 = 1;
            D_800E6544 = 1;
        }
        break;
    case 3:
        e = D_800E6484;
        D_800E654C = e->drv->f8 % 13;
        D_800E6548 = (e->ps->f588 != 5) ? 1 : -1;
        D_800E6544 = 0;
        break;
    case 4:
    case 5:
        e = D_800E6484;
        D_800E654C = e->drv->f8 % 13;
        D_800E6548 = (e->fC < 0) ? 1 : -1;
        D_800E6544 = 0;
        break;
    case 11:
        e = D_800E6484;
        D_800E654C = e->drv->f8 % 13;
        if (D_80183FB0 >= 3) {
            D_800E6548 = (e->fC < 0) ? 1 : -1;
        } else {
            D_800E6548 = (e->ps->f588 != 5) ? 1 : -1;
        }
        D_800E6544 = 0;
        break;
    }
    if (D_800E6548 < 0) {
        D_800E6558 = func_80063B0C(0x54);
        D_800E6550 = PC_ADDR(func_800639B0(D_800E6558));
        D_800E6554 = 0x50;
    } else if (D_800E6548 > 0) {
        D_800E6558 = func_80063B0C(0xAB);
        D_800E6550 = PC_ADDR(func_800639B0(D_800E6558));
        D_800E6554 = 0x60;
    } else {
        D_800E6558 = 0;
        D_800E6550 = (void *)5;
        D_800E6554 = 0x40;
    }
    x = 0x10;
    if (D_800E6544 < 0) {
        func_8005C88C(x);
    } else {
        x = 0x15;
        if (D_800E6544 > 0) {
            x = 0x16;
            func_8005C88C(x);
        } else {
            func_8005C88C(x);
        }
    }
    if (D_801822E0[D_800B3320] == 0) {
        if (D_800B3320 >= 13) {
            D_801822E0[D_800B3320] = D_80181FD0[D_800B3320] = func_8004E6F4(D_800B3320 % 13);
        } else {
            D_801822E0[D_800B3320] = D_80181FD0[D_800B3320] = func_8004E6C8(D_800B3320);
        }
    }
    if (D_80182280[D_800E654C] == 0) {
        func_800AE368(D_800E654C);
        D_80182280[D_800E654C] = D_80181F00[D_800E654C] = 1;
    }
    if (D_80182280[D_800B3320 % 13] == 0) {
        func_800AE368(D_800B3320 % 13);
        D_80182280[D_800B3320 % 13] = D_80181F00[D_800B3320 % 13] = 1;
    }
    if (ann != 0 || rew != 0) {
        u16 buf[256];
        func_80065618(D_800E6990, PC_ADDR(func_80061894(0x136)));
        func_80065648(D_800E6990, D_800E3E80);
        switch (ann) {
        case 1:
        case 2:
        case 3:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x139), func_80061894(ann + 0x11)));
            break;
        case 4:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x13A), func_80061894(0xF7)));
            break;
        case 5:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x131), func_80061894(D_801845A0->f8 % 13 + 0x15)));
            break;
        case 6: {
            u16 nm[20];
            i = D_80173D08 % 13;
            for (j = 0; D_800E3E88[i][j] != 0; j++) {
                nm[j] = D_800E3E88[i][j];
            }
            nm[j] = 0;
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x132), nm));
            break;
        }
        }
        func_80065648(D_800E6990, D_800E3E80);
        switch (rew) {
        case 1:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x137), func_80061894(0x9D)));
            break;
        case 2:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x137), func_80061894(0xA8)));
            break;
        case 3:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x137), func_80061894(0xAF)));
            break;
        case 4:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x137), func_80061894(0xA9)));
            break;
        case 5:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x138), func_80061894(0xA9)));
            break;
        case 6:
            func_80065648(D_800E6990, func_80061F0C(buf, func_80061894(0x138), func_80061894(0xAF)));
            break;
        case 7:
            func_80065648(D_800E6990, PC_ADDR(func_80061894(0x133)));
            break;
        case 8:
            func_80065648(D_800E6990, PC_ADDR(func_80061894(0x134)));
            break;
        case 9:
            func_80065648(D_800E6990, PC_ADDR(func_80061894(0x135)));
            break;
        }
    } else {
        D_800E6990[0] = 0;
    }
    for (i = 0; i < D_800E64B0; i++) {
        D_800E6484[i].f24 = D_800E6484[i].drv->f8;
    }
    if (D_800E6984 != 0) {
        if (func_80070ED4() >= 0 && D_800E650C != 0) {
            func_800C9138(&D_800E3F5C, 0);
            D_800E6984 = 5;
            return;
        }
        func_800C9138(&D_800E3F10, 0);
    }
}
