typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 f0, f4; } MI;
typedef struct { u8 pad0[0xC]; MI *P32 fC; s32 f10; s32 f14[4]; } MN;
typedef struct { f32 f0, f4; s32 f8, fC; } FP;
typedef struct { u8 pad0[0x16DC]; s32 f16DC; s32 f16E0; } GS;
extern s32 D_80184584;
extern u16 D_800E4A88[];
extern s32 D_800E3C74[];
extern s32 D_800E4AA0[];
extern GS D_80182EA8;
extern s32 D_800E3C70, D_800E1F48, D_800E4C78;
extern u8 D_800E3F10[], D_800E1794[], D_800B65F8[], D_800B65FC[];
extern Gfx *P32 D_80173CC0;
u16 func_80063B0C(s32);
void func_80063878(u16);
s32 func_800639B0(u16);
void func_8005CCE0(s32, f32, s32, s32, s32);
void func_800C9138(void *, s32);
void func_800C9388(f32);
void func_80074E6C(Gfx *P32 *, s32, s32, s32, s32, s32);
u16 *P32 func_80061894(s32);
s32 func_80066574();
void func_80065274(Gfx *P32 *);

s32 func_800CBB68(s32 arg0, void * P32 m_, s32 ev, void * P32 p_, s32 idx) {
    MN *m = m_;
    FP *p = p_;
    s32 i, n, v;
    u16 *s;
    u8 *str;

    switch (ev) {
    case 0:
        v = D_80184584 - 13;
        if ((u32)v < 6) {
            m->f14[idx] = v;
        }
        for (i = 5; i >= 0; i--) {
            D_800E4A88[i] = 0;
        }
        D_800E4A88[m->f14[idx]] = func_80063B0C(D_800E3C74[m->f14[idx] + 13]);
        break;
    case 1:
        for (i = 0; i < 6; i++) {
            if (D_800E4A88[i] != 0) {
                func_80063878(D_800E4A88[i]);
            }
        }
        break;
    case 15:
        p->f8 = 4;
        p->fC = 4;
        p->f0 *= 1.4f;
        *(volatile f32 *)&p->f4;
        break;
    case 17:
        *(s32 *)&p->f0 = 0xFF000000;
        break;
    case 2:
        for (i = 0; i < m->f10; i++) {
            if (D_800E4A88[i] == 0) {
                D_800E4A88[i] = func_80063B0C(D_800E3C74[i + 13]);
                break;
            }
        }
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        D_80182EA8.f16DC = m->f14[idx] + 13;
        D_80182EA8.f16E0 = 0;
        if (D_800E3C70 != 0) {
            D_800E3C70 = 0;
            func_800C9138(D_800E3F10, 0);
        } else {
            func_800C9138(D_800E1794, 0);
        }
        break;
    case 14:
        str = (u8 *)PC_ADDR(D_800E1F48);
        D_800E3C70 = 0;
        if (str != 0) {
            func_800C9138(str, 1);
        }
        break;
    case 7:
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC12FECC; g->w1 = 0xF0FFFC38; }
        if (D_800E4A88[D_800E4AA0[idx]] != 0) {
            func_80074E6C(&D_80173CC0, func_800639B0(D_800E4A88[D_800E4AA0[idx]]), 0, -196, -196, 0x10000);
        }
        break;
    case 3:
        func_800C9388(2.0f);
        switch (m->fC[D_800E4C78].f0) {
        case 0:
            n = 1;
            break;
        case 1:
            n = 2;
            break;
        case 2:
            n = 3;
            break;
        case 3:
            n = 4;
            break;
        case 4:
            n = 5;
            break;
        case 5:
            n = 6;
            break;
        default:
            n = 0;
            break;
        }
        s = func_80061894(n);
        for (i = 0; s[i] != 0; i++) {
            if (s[i] == 13 || s[i] == 10) {
                break;
            }
        }
        if (s[i] != 0) {
            func_80066574(&D_80173CC0, D_800B65F8, 0, -6, 1, 240);
        }
        func_80066574(&D_80173CC0, D_800B65FC, s);
        func_80065274(&D_80173CC0);
        break;
    }
    return 0;
}
