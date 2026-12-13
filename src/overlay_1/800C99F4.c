typedef struct { s32 id; u8 flag; u8 pad[3]; } ME;
typedef struct { u8 pad0[0xC]; ME *P32 e; s32 f10; s32 f14[4]; } MN;
typedef struct { f32 f0, f4; s32 f8, fC; } SP;
extern s32 D_801839DC, D_801851C4, D_80184580, D_801839CC, D_801839D0, D_801839D4;
extern s32 D_800E4AA0[];
extern s32 D_800E4C78;
extern u8 D_800E39B8[], D_800E3848[];
s32 func_8005CCE0(s32, f32, s32, s32, s32);
void func_800C9704(s32, s32);
void func_800C9138(u8 *, s32);
void func_800C92DC(s32);

s32 func_800C99F4(s32 arg0, MN * P32 m, s32 ev, s32 arg3, s32 idx) {
    s32 v;
    s32 w;

    switch (ev) {
    case 0:
        if (D_801839DC != 0) {
            m->f10 = 6;
        } else {
            m->f10 = 5;
        }
        if (D_801851C4 != 0) {
            m->f14[idx] = 0;
        } else if (D_80184580 == 6) {
            m->f14[idx] = 1;
        } else if (D_80184580 == 7) {
            m->f14[idx] = 2;
        } else if (D_80184580 == 8) {
            m->f14[idx] = 3;
        } else if (D_80184580 == 10) {
            m->f14[idx] = 4;
        } else if (D_80184580 == 9) {
            m->f14[idx] = 5;
        }
        break;
    case 15:
        ((SP *)PC_ADDR(arg3))->f8 = 4;
        ((SP *)PC_ADDR(arg3))->fC = 4;
        ((SP *)PC_ADDR(arg3))->f0 *= 1.4f;
        *(volatile f32 *)&((SP *)PC_ADDR(arg3))->f4;
        break;
    case 2:
        if (D_801851C4 != 0) {
            m->e[0].flag = 5;
        } else {
            m->e[0].flag = 9;
        }
        if (D_801839CC != 0) {
            m->e[2].flag = 1;
        } else {
            m->e[2].flag = 6;
        }
        if (D_801839D0 != 0) {
            m->e[3].flag = 2;
        } else {
            m->e[3].flag = 7;
        }
        if (D_801839D4 != 0) {
            m->e[4].flag = 3;
        } else {
            m->e[4].flag = 8;
        }
        break;
    case 24:
        switch (arg3) {
        case 0:
            w = D_801851C4;
            break;
        case 2:
            w = D_801839CC;
            break;
        case 3:
            w = D_801839D0;
            break;
        case 4:
            w = D_801839D4;
            break;
        case 5:
            w = D_801839DC;
            break;
        default:
            return 0;
        }
        if (w == 0) {
            return 1;
        }
        break;
    case 13:
        func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
        v = m->e[m->f14[idx]].id;
        if (v == 12) {
            func_800C9704(arg0, v);
        } else {
            D_80184580 = v;
            func_800C9138(D_800E39B8, 0);
        }
        return 0;
    case 14:
        func_800C9138(D_800E3848, 1);
        return 0;
    case 8:
        switch (D_800E4AA0[idx]) {
        case 0:
            func_800C92DC(166);
            return 0;
        case 1:
            func_800C92DC(155);
            return 0;
        case 2:
            func_800C92DC(157);
            return 0;
        case 3:
            func_800C92DC(168);
            return 0;
        case 4:
            func_800C92DC(175);
            return 0;
        case 5:
            func_800C92DC(169);
            return 0;
        }
        break;
    case 3:
        switch (D_800E4C78) {
        case 0:
            return 45;
        case 1:
            return 17;
        case 2:
            return 27;
        case 3:
            return 47;
        case 4:
            return 30;
        case 5:
            return 48;
        }
        break;
    }
    return 0;
}
