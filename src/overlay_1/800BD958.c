typedef struct { s32 k[11]; } KS;
typedef struct { u8 pad[40]; KS ks; } CF;
typedef struct { CF *P32 cf; u8 pad[116]; } CE;
typedef struct { u8 pad[20]; s32 f14; u8 pad18[12]; } EN;
typedef struct { u8 pad[12]; void *P32 fC; s32 f10; s32 f14[1]; } MN;
typedef struct { f32 f0, f4; s32 f8, fC; } MP;
typedef struct { s32 f0; u8 pad4[0xE8C]; KS fE90; } GS;
extern GS D_80182EA8;
extern CE D_800E4448[];
extern s32 D_80092CC4, D_80092CC8, D_800E4AA0[], D_800E4C78;
extern u16 D_800E46A4;
extern u8 D_80173CC0[], D_800B58D4[], D_800B58DC[], D_800E1794[];
u16 func_80063B0C(s32);
void func_80063878(u16);
void func_800D8100(s32, MN *);
s32 func_800BD754(KS *, s32, s32);
void func_8005CCE0(s32, f32, s32, s32, s32);
void func_800DFEFC(CF *, s32, s32, s32);
void func_800C5860(s32);
void func_800C9138(u8 *, s32);
void func_800C92DC(s32);
s32 func_80066574();
s32 func_80061894(s32);
void func_800BD864(s32);

#define CFG (D_800E4448[D_80092CC4].cf)

s32 func_800BD958(EN * P32 en, MN * P32 m, u32 msg, MP * P32 p, s32 sel) {
    s32 v, n, fl;
    s32 *q;
    EN *e;

    switch (msg) {
    case 0:
        D_800E46A4 = func_80063B0C(105);
        break;
    case 1:
        func_80063878(D_800E46A4);
        return 0;
    case 15:
        p->f0 *= 1.4f;
        *(volatile f32 *)&p->f4;
        p->f8 = 4;
        p->fC = 4;
        break;
    case 2:
        v = m->f14[sel];
        if (v == 0 || v == 12 || v == 13) {
            n = 148;
        } else {
            n = 137;
        }
        func_800D8100(n, m);
        return 0;
    case 12:
        e = &en[D_80092CC8];
        fl = e->f14;
        if (fl & 0x1000) {
            return 0;
        }
        if (func_800BD754(&CFG->ks, m->f14[sel], fl)) {
            func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
            return 1;
        }
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        v = m->f14[sel];
        if (v == 0) {
            func_800DFEFC(CFG, 0, 0, 0);
            return 0;
        }
        if (v == 12) {
            CFG->ks = D_80182EA8.fE90;
            D_80182EA8.f0 = 1;
            func_800C5860(1);
            return 0;
        }
        func_800C9138(D_800E1794, 1);
        return 0;
    case 14:
        func_800C9138(D_800E1794, 1);
        return 0;
    case 8:
        v = D_800E4AA0[sel];
        if (v == 0) {
            func_800C92DC(39);
            return 0;
        }
        if (v == 12) {
            func_800C92DC(42);
            return 0;
        }
        if (v == 13) {
            func_800C92DC(203);
            return 0;
        }
        func_80066574(D_80173CC0, D_800B58D4, 0, 16, 0xFFFFFF, 0, -8, 1, 32);
        switch (D_800E4AA0[sel]) {
        case 1: n = 36; break;
        case 2: n = 37; break;
        case 3: n = 44; break;
        case 4: n = 40; break;
        case 5: n = 41; break;
        case 6: n = 43; break;
        case 7: n = 38; break;
        case 8: n = 46; break;
        case 9: n = 45; break;
        case 10: n = 47; break;
        case 11: n = 48; break;
        default: return 0;
        }
        func_80066574(D_80173CC0, D_800B58DC, func_80061894(n));
        return 0;
    case 7:
        switch (D_800E4AA0[sel]) {
        case 1: func_800BD864(CFG->ks.k[0]); return 0;
        case 2: func_800BD864(CFG->ks.k[4]); return 0;
        case 3: func_800BD864(CFG->ks.k[1]); return 0;
        case 4: func_800BD864(CFG->ks.k[5]); return 0;
        case 5: func_800BD864(CFG->ks.k[6]); return 0;
        case 6: func_800BD864(CFG->ks.k[7]); return 0;
        case 7: func_800BD864(CFG->ks.k[8]); return 0;
        case 8: func_800BD864(CFG->ks.k[3]); return 0;
        case 9: func_800BD864(CFG->ks.k[2]); return 0;
        case 10: func_800BD864(CFG->ks.k[9]); return 0;
        case 11: func_800BD864(CFG->ks.k[10]); return 0;
        }
        break;
    case 3:
        switch (D_800E4C78) {
        case 0: return 51;
        case 1: return 14;
        case 2: return 20;
        case 3: return 61;
        case 4: return 52;
        case 5: return 68;
        case 6: return 69;
        case 7: return 29;
        case 8: return 22;
        case 9: return 21;
        case 10: return 23;
        case 11: return 24;
        case 12: return 56;
        case 13: return 55;
        }
        break;
    }
    return 0;
}
