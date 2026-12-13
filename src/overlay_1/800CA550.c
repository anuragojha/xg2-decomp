typedef struct { u8 pad[36]; u8 f24; u8 pad25[7]; u8 f2C; } MW;
typedef struct { u8 pad[12]; MW *P32 fC; s32 f10; s32 f14[1]; } MN;
typedef struct { f32 f0, f4; s32 f8, fC; } MP;
typedef struct { u8 pad[0xB08]; s32 fB08, fB0C, fB10, fB14, fB18, fB1C; u8 padB20[0x50]; s32 fB70; } GS;
extern GS D_80182EA8;
extern u8 D_80093300[];
extern s32 D_800E4AA0[], D_800E4C78;
extern u8 D_800E3BBC[], D_800E3C34[], D_800E3BF8[], D_800E3848[], D_800E4438[];
void func_800D8100(s32, MN *);
void func_800D835C(s32, MN *, s32);
void func_8005CCE0(s32, f32, s32, s32, s32);
void func_800C9138(u8 *, s32);
void func_8005C8EC(s32, s32);
void func_8005C88C(s32);
void func_800C5860(s32);
void func_800C1408(s32, s32, u8 *, s32, void *, s32);
void func_800CA4C0();
void func_800C92DC(s32);
void func_80065694(u16 *, s32);
s32 func_80061894(s32);
s32 func_80061EA4(u16 *, s32, u16 *);

s32 func_800CA550(s32 a0, MN * P32 m, u32 msg, MP * P32 p, s32 sel) {
    u16 buf[256];
    u16 num[16];
    s32 v, k, n, i;
    GS *g;
    u8 *s;

    switch (msg) {
    case 0:
        m->f10 = 8;
        break;
    case 15:
        p->f0 *= 1.4f;
        *(volatile f32 *)&p->f4;
        p->f8 = 4;
        p->fC = 4;
        break;
    case 2:
        if (m->f14[sel] - 3U < 4) {
            func_800D8100(149, m);
        } else {
            func_800D835C(0, m, 0);
        }
        switch (D_80182EA8.fB14) {
        case 0:
            m->fC->f24 = 2;
            break;
        case 1:
            m->fC->f24 = 8;
            break;
        case 2:
            m->fC->f24 = 6;
            break;
        }
        if (D_80182EA8.fB70 != 0) {
            m->fC->f2C = 3;
        } else {
            m->fC->f2C = 7;
        }
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        switch (m->f14[sel]) {
        case 0:
            func_800C9138(D_800E3BBC, 0);
            break;
        case 1:
            func_800C9138(D_800E3C34, 0);
            break;
        case 2:
            func_800C9138(D_800E3BF8, 0);
            break;
        case 3:
            g = &D_80182EA8;
            v = g->fB08;
            if (v == 0) {
                g->fB08 = -1;
            } else if (v < 0) {
                g->fB08 = 1;
            } else if (v == 22) {
                g->fB08 = 0;
            } else if (v >= 13) {
                g->fB08 = v + 1;
            } else {
                for (k = 0; k < 12; k++) {
                    if (D_80093300[k] == v - 1) {
                        break;
                    }
                }
                if (k < 11) {
                    g->fB08 = D_80093300[k + 1] + 1;
                } else {
                    g->fB08 = 0;
                }
            }
            func_8005C8EC(3, 0);
            switch (D_80182EA8.fB08) {
            case 1: n = 0; break;
            case 2: n = 1; break;
            case 3: n = 12; break;
            case 4: n = 13; break;
            case 5: n = 14; break;
            case 6: n = 15; break;
            case 7: n = 8; break;
            case 8: n = 9; break;
            case 9: n = 10; break;
            case 10: n = 11; break;
            case 11: n = 19; break;
            case 12: n = 20; break;
            case 13: n = 16; break;
            case 14: n = 22; break;
            case 15: n = 17; break;
            case 16: n = 18; break;
            case 17: n = 2; break;
            case 18: n = 3; break;
            case 19: n = 4; break;
            case 20: n = 5; break;
            case 21: n = 6; break;
            case 22: n = 7; break;
            default: n = 21; break;
            }
            func_8005C88C(n);
            goto snd;
        case 4:
            if (++D_80182EA8.fB14 >= 3) {
                D_80182EA8.fB14 = 0;
            }
            goto snd;
        case 5:
            D_80182EA8.fB70 = !D_80182EA8.fB70;
            func_800C5860(1);
            return 0;
        case 6:
            if (++D_80182EA8.fB18 >= 8) {
                D_80182EA8.fB18 = 1;
            }
        snd:
            func_800C5860(1);
            return 0;
        case 7:
            func_800C1408(195, 12, D_800E4438, 0, func_800CA4C0, 0);
            return 0;
        case 8:
            D_80182EA8.fB1C = !D_80182EA8.fB1C;
            func_800C5860(1);
            return 0;
        }
        break;
    case 14:
        func_800C9138(D_800E3848, 1);
        return 0;
    case 8:
        switch (D_800E4AA0[sel]) {
        case 0:
            n = 179;
        show:
            func_800C92DC(n);
            return 0;
        case 1:
            n = 182;
            goto show;
        case 2:
            n = 171;
            goto show;
        case 3:
            v = D_80182EA8.fB08;
            if (v == 0) {
                n = 172;
            } else if (v < 0) {
                n = 173;
            } else {
                k = v;
                if (k < 13) {
                    for (k = 0; k < 12; k++) {
                        if (D_80093300[k] == v - 1) {
                            break;
                        }
                    }
                    k++;
                }
                func_80065694(num, k);
                n = func_80061EA4(buf, func_80061894(174), num);
            }
            goto show;
        case 4:
            switch (D_80182EA8.fB14) {
            case 0:
                n = 189;
                break;
            case 1:
                n = 190;
                break;
            case 2:
                n = 191;
                break;
            default:
                return 0;
            }
            goto show;
        case 5:
            n = 192;
            if (D_80182EA8.fB70 != 0) {
                n = 193;
            }
            goto show;
        case 6:
            func_80065694(num, D_80182EA8.fB18);
            n = func_80061EA4(buf, func_80061894(188), num);
            goto show;
        case 7:
            n = 160;
            goto show;
        case 8:
            n = 186;
            if (D_80182EA8.fB1C != 0) {
                n = 187;
            }
            goto show;
        }
        break;
    case 3:
        v = D_800E4C78;
        switch (v) {
        case 0: return 57;
        case 1: return 62;
        case 2: return 50;
        case 3: return 67;
        case 4: return 59;
        case 5: return 70;
        case 6: return 66;
        case 7: return 43;
        case 8: return 42;
        }
        break;
    }
    return 0;
}
