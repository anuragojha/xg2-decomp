/* CC_FLAGS: -fforce-addr */
typedef struct { u8 pad[4]; u8 f4; u8 pad5[7]; u8 fC; u8 padD[15]; u8 f1C; } MW;
typedef struct { u8 pad[12]; MW *P32 fC; s32 f10; s32 f14[1]; } MN;
typedef struct { f32 f0, f4; s32 f8, fC; } MP;
typedef struct { f32 f0, f4, f8, fC; } MQ;
typedef struct { s32 f0; s32 f4; u8 pad8[13]; char name[71]; } P5;
typedef struct { u8 pad[0x1100]; s32 f1100, f1104, f1108, f110C, f1110; P5 d[16]; } GS;
extern GS D_80182EA8;
extern s32 D_80183FA8, D_80183FAC, D_80183FB0;
extern f32 D_800E1F78;
extern s32 D_800E4AA0[];
extern u8 D_80173CC0[], D_800B6D18[], D_800B6D24[], D_800E3964[];
f32 sqrtf(f32);
void func_800D8100(s32, MN *);
void func_800D835C(s32, MN *, s32);
void func_8005CCE0(s32, f32, s32, s32, s32);
void func_800C1408(s32, s32, char *, s32, void *, s32);
void func_800D4674();
void func_800C5860(s32);
void func_800C5924(MN *, s32, s32);
void func_800DEE78(void);
void func_800C9138(u8 *, s32);
void func_800C92DC(s32);
void func_80065224(u8 *);
void func_80065370(u8 *, s32);
void func_80065274(u8 *);
s32 func_80066574();

s32 func_800D479C(s32 a0, MN * P32 m, u32 msg, MP * P32 p, s32 sel) {
    f32 f;
    s32 i;

    switch (msg) {
    case 0:
        switch (m->f14[sel]) {
        case 0:
            if (D_80183FA8 >= 16) {
                m->f14[sel] = 3;
            }
            break;
        case 1:
            if (D_80183FA8 <= 0) {
                m->f14[sel] = 0;
            }
            break;
        case 3:
            if (D_80183FA8 < 3) {
                m->f14[sel] = 0;
            }
            break;
        }
        D_80183FAC = -1;
        break;
    case 15:
        p->f0 *= 1.4f;
        *(volatile f32 *)&p->f4;
        p->f8 = 4;
        p->fC = 4;
        break;
    case 18:
        f = D_80182EA8.f1100;
        ((MQ *)p)->f8 = sqrtf(f) * 0.28125f + f * 0.041666668f;
        ((MQ *)p)->f4 = D_80182EA8.f1100 * 3.9f - (D_80182EA8.f1100 * D_80182EA8.f1100) * 0.14285715f;
        break;
    case 2:
        if (m->f14[sel] == 2) {
            func_800D8100(149, m);
        } else {
            func_800D835C(0, m, 0);
        }
        if (D_80183FA8 < 16) {
            m->fC->f4 = 0;
        } else {
            m->fC->f4 = 4;
        }
        if (D_80183FA8 > 0) {
            m->fC->fC = 1;
        } else {
            m->fC->fC = 5;
        }
        if (D_80183FA8 >= 3) {
            m->fC->f1C = 3;
        } else {
            m->fC->f1C = 6;
        }
        break;
    case 24:
        switch ((s32)p) {
        case 0:
            if (D_80183FA8 >= 16) {
                return 1;
            }
            break;
        case 1:
            if (D_80183FA8 <= 0) {
                return 1;
            }
            break;
        case 3:
            if (D_80183FA8 < 2) {
                return 1;
            }
            break;
        default:
            return 0;
        }
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        switch (m->f14[sel]) {
        case 0:
            if (D_80182EA8.f1100 < 16) {
                func_800C1408(92, 8, D_80182EA8.d[D_80182EA8.f1100].name, 0, func_800D4674, 0);
                return 0;
            }
            break;
        case 1:
            if (D_80182EA8.f1100 > 0) {
                D_80182EA8.f1100--;
                func_800C5860(-1);
                if (D_80182EA8.f1100 <= 0) {
                    func_800C5924(m, sel, 0);
                }
            }
            return 0;
        case 2:
            if (++D_80182EA8.f1108 >= 4) {
                D_80182EA8.f1108 = 0;
            }
            func_800C5860(1);
            return 0;
        case 3:
            if (D_80183FA8 >= 3) {
                func_800DEE78();
            }
            return 0;
        default:
            return 0;
        }
        break;
    case 14:
        func_800C9138(D_800E3964, 1);
        return 0;
    case 8:
        switch (D_800E4AA0[sel]) {
        case 0:
            func_800C92DC(91);
            return 0;
        case 1:
            func_800C92DC(93);
            return 0;
        case 2:
            func_800C92DC(D_80183FB0 + 95);
            return 0;
        case 3:
            func_800C92DC(94);
            return 0;
        default:
            return 0;
        }
    case 3:
        func_80065224(D_80173CC0);
        func_80065370(D_80173CC0, 0);
        func_80066574(D_80173CC0, D_800B6D18, 2, 11, -1, 19 - D_80182EA8.f1100 / 2, 0xFF8040A0, 0xFFA04020, (s32)(D_800E1F78 * 255.0f), 256, 60 - D_80182EA8.f1100 * 2, 320, 240);
        for (i = 0; i < D_80182EA8.f1100; i++) {
            func_80066574(D_80173CC0, D_800B6D24, D_80182EA8.d[i].name);
        }
        func_80065274(D_80173CC0);
        break;
    }
    return 0;
}
