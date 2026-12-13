typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 id; s8 flag; u8 pad[3]; } ME;
typedef struct { u8 pad0[0xC]; ME *P32 e; s32 f10; s32 f14[4]; } MN;
typedef struct { f32 f0, f4; s32 f8, fC; } FP;
typedef struct { s32 v; s8 f4; char name[11]; } T16;
typedef struct { s32 f0[6]; T16 t[2][6]; } RC;
typedef struct { s32 f0; RC rec[13]; u8 padAFC[0x16D8 - 0xAFC]; s32 f16D8, f16DC, f16E0; } GS;
extern s32 D_80184584;
extern u16 D_800E4A68[];
extern s32 D_800E3C74[];
extern s32 D_800E4AA0[];
extern GS D_80182EA8;
extern s32 D_800E3C70, D_800E1F48, D_800E4C78;
extern u8 D_800E3E00[], D_800B65F8[], D_800B65FC[];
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

s32 func_800CB62C(s32 arg0, MN * P32 m, s32 ev, s32 arg3, s32 idx) {
    s32 i, n;
    u16 *s;
    u8 *str;
    ME *e;

    switch (ev) {
    case 0:
        if ((u32)D_80182EA8.f16DC < 13 && D_80182EA8.rec[D_80182EA8.f16DC].f0[0] != 0) {
            for (i = 0; i < 13; i++) {
                if (m->e[i].id == D_80182EA8.f16DC) {
                    m->f14[idx] = i;
                    break;
                }
            }
        }
        for (i = 12; i >= 0; i--) {
            D_800E4A68[i] = 0;
        }
        i = m->e[m->f14[idx]].id;
        D_800E4A68[i] = func_80063B0C(D_800E3C74[i]);
        m->f10 = 12;
        break;
    case 1:
        for (i = 0; i < 13; i++) {
            if (D_800E4A68[i] != 0) {
                func_80063878(D_800E4A68[i]);
            }
        }
        return 0;
    case 15:
        ((FP *)PC_ADDR(arg3))->f8 = 4;
        ((FP *)PC_ADDR(arg3))->fC = 4;
        ((FP *)PC_ADDR(arg3))->f0 *= 1.4f;
        *(volatile f32 *)&((FP *)PC_ADDR(arg3))->f4;
        break;
    case 17:
        *(s32 *)&((FP *)PC_ADDR(arg3))->f0 = 0xFF000000;
        break;
    case 2:
        for (i = 0; i < m->f10; i++) {
            if (D_80182EA8.rec[m->e[i].id].f0[0] != 0) {
                m->e[i].flag &= ~1;
            } else {
                m->e[i].flag |= 1;
            }
        }
        for (i = 0; i < m->f10; i++) {
            if (D_800E4A68[i] == 0) {
                D_800E4A68[i] = func_80063B0C(D_800E3C74[i]);
                break;
            }
        }
        break;
    case 24:
        if (D_80182EA8.rec[m->e[arg3].id].f0[0] == 0) {
            return 1;
        }
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        D_80184584 = m->e[m->f14[idx]].id;
        func_800C9138(D_800E3E00, 0);
        return 0;
    case 14:
        str = (u8 *)PC_ADDR(D_800E1F48);
        D_800E3C70 = 0;
        if (str != 0) {
            func_800C9138(str, 1);
            return 0;
        }
        break;
    case 7:
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC12FECC; g->w1 = 0xF0FFFC38; }
        if (D_800E4A68[m->e[D_800E4AA0[idx]].id] != 0) {
            func_80074E6C(&D_80173CC0, func_800639B0(D_800E4A68[m->e[D_800E4AA0[idx]].id]), 0, -196, -196, 0x10000);
            return 0;
        }
        break;
    case 3:
        func_800C9388(2.0f);
        switch (m->e[D_800E4C78].id) {
        case 0: n = 239; break;
        case 1: n = 243; break;
        case 2: n = 267; break;
        case 3: n = 271; break;
        case 4: n = 275; break;
        case 5: n = 279; break;
        case 6: n = 251; break;
        case 7: n = 255; break;
        case 8: n = 259; break;
        case 9: n = 263; break;
        case 10: n = 283; break;
        case 11: n = 287; break;
        case 12: n = 247; break;
        default: n = 0; break;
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
