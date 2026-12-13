typedef struct { s32 f0; s32 f4; s32 f8; u8 b[8]; u8 f14; u8 pad15[0x5C - 0x15]; } EN;
typedef struct {
    u8 pad0[0xB0C];
    s32 fB0C, fB10, fB14, fB18;
    u8 padB1C[0xB6C - 0xB1C];
    s32 fB6C, fB70;
    f32 fB74;
    s32 fB78, fB7C, fB80, fB84;
    EN a[4];
    EN c[4];
    EN d[7];
    s32 f10EC, f10F0, f10F4, f10F8, f10FC;
    s32 f1100, f1104, f1108, f110C, f1110;
    EN f[16];
    s32 f16D4, f16D8, f16DC, f16E0, f16E4, f16E8, f16EC, f16F0, f16F4;
    EN *P32 p[8];
    s32 q[8];
} GS;
extern GS D_80182EA8;
extern GS D_80184640;
extern s32 D_80093338, D_8009333C, D_80093340, D_80093344, D_80093348, D_80091E58, D_80093334;
extern u8 D_800E3D28[], D_800E3D94[], D_800E4010[];
extern u8 D_800E4414[];
void func_800C9138(void *, s32);
void func_800DEE78(void);
void func_8005CCE0(s32, f32, s32, s32, s32);
void func_8005FF44(s32, s32);
#ifdef TARGET_PC
s32 xg2_test_demo_track(s32);
#endif

void func_800DE4B0(s32 mode) {
    s32 old;
    s32 i, j, k;
    s32 c;

    old = D_80182EA8.f16D8;
    D_80182EA8.f16D8 = mode;
    D_80182EA8.f16F4 = 0;
    D_80093338 = old;
    D_80182EA8.fB74 = 1.0f;
    D_8009333C = D_80182EA8.f16DC;
    D_80093340 = D_80182EA8.f16E0;
    D_80093344 = D_80182EA8.fB6C;
    D_80093348 = D_80182EA8.fB0C;
    D_80091E58 = D_80182EA8.fB18;
    if (mode != 14) {
        for (i = 3; i >= 0; i--) {
            D_80182EA8.p[i] = &D_80182EA8.a[i];
        }
        i = 4;
        k = 0;
    } else {
        i = 0;
        k = D_80093334 % 7;
    }
    for (; i < 8; i++) {
        D_80182EA8.p[i] = &D_80182EA8.d[k];
        k++;
        if (k >= 7) {
            k = 0;
        }
    }
    for (i = 7; i >= 0; i--) {
        D_80182EA8.q[i] = i;
    }
    if ((u32)(D_80182EA8.f16D8 - 6) < 4 || D_80182EA8.f16D8 == 0) {
        if (D_80182EA8.fB6C == 1) {
            D_80182EA8.q[0] = 3;
            D_80182EA8.q[3] = 0;
            D_80182EA8.q[4] = 1;
            D_80182EA8.q[1] = 4;
        } else if (D_80182EA8.fB6C == 2) {
            D_80182EA8.q[0] = 7;
            D_80182EA8.q[7] = 0;
            D_80182EA8.q[6] = 1;
            D_80182EA8.q[1] = 6;
        }
    } else if (D_80182EA8.f16D8 == 10) {
        D_80182EA8.q[0] = 1;
        D_80182EA8.q[1] = 0;
    }
    for (i = 0; i < 4; i++) {
        D_80182EA8.a[i].f0 = 0;
        for (c = 0; c < 8; c++) {
            D_80182EA8.a[i].b[c] = 0;
        }
    }
    for (i = 0; i < 7; i++) {
        D_80182EA8.d[i].f0 = 0;
        for (c = 0; c < 8; c++) {
            D_80182EA8.d[i].b[c] = 0;
        }
    }
    switch (mode) {
    case 0:
        D_80182EA8.f16F4 = D_80182EA8.fB14;
    case 1:
    case 2:
        D_80182EA8.fB74 = (mode == 2) ? 0.9f : 1.0f;
        D_80182EA8.f16E4 = (mode == 0) ? 8 : 1;
        D_80182EA8.f16E8 = 1;
        D_80182EA8.f16EC = 1;
        D_80182EA8.f16F0 = 1;
        func_800C9138(D_800E3D28, 0);
        break;
    case 3:
    case 4:
        D_80182EA8.f16EC = 2;
        D_80182EA8.f16E4 = 0;
        D_80182EA8.f16E8 = 0;
        D_80182EA8.f16F0 = 4;
        func_800C9138(D_800E3D28, 0);
        break;
    case 5:
        D_80182EA8.f16F4 = 1;
        D_80182EA8.f16EC = 2;
        D_80182EA8.f16E4 = 0;
        D_80182EA8.f16E8 = 0;
        D_80182EA8.f16F0 = 4;
        func_800C9138(D_800E3D94, 0);
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        D_80182EA8.f16E4 = 8;
        D_80182EA8.fB78 = mode;
        D_80182EA8.fB7C = 0;
        D_80182EA8.fB80 = -1;
        D_80182EA8.fB84 = 0;
        func_800DEE78();
        break;
    case 10:
        D_80182EA8.f16E4 = 2;
        D_80182EA8.fB78 = 10;
        D_80182EA8.fB7C = 1;
        D_80182EA8.fB80 = -1;
        D_80182EA8.fB84 = 0;
        func_800DEE78();
        break;
    case 11:
        D_80182EA8.f16E4 = 2;
        D_80182EA8.f1100 = 0;
        D_80182EA8.f1104 = -1;
        D_80182EA8.f1110 = 0;
        for (i = 0; i < 16; i++) {
            D_80182EA8.f[i].f0 = 255;
            D_80182EA8.f[i].f14 = 0;
            D_80182EA8.f[i].f4 = -1;
        }
        func_800C9138(D_800E4010, 0);
        break;
    case 12:
        if (D_80184640.fB84 != 0) {
            D_80182EA8.fB84 = 1;
            D_80182EA8.fB78 = D_80182EA8.f16D8 = D_80184640.fB78;
            D_80182EA8.fB7C = D_80184640.fB7C;
            D_80182EA8.fB80 = D_80184640.fB80;
            D_80182EA8.fB0C = D_80182EA8.f10EC = D_80184640.f10EC;
            D_80182EA8.fB14 = D_80182EA8.f10F0 = D_80184640.f10F0;
            D_80182EA8.fB18 = D_80182EA8.f10F4 = D_80091E58 = D_80184640.f10F4;
            D_80182EA8.fB6C = D_80182EA8.f10F8 = D_80184640.f10F8;
            D_80182EA8.fB70 = D_80182EA8.f10FC = D_80184640.f10FC;
            if (D_80184640.fB78 == 10) {
                D_80182EA8.f16E4 = 2;
                D_80182EA8.q[0] = 1;
                D_80182EA8.q[1] = 0;
            } else {
                D_80182EA8.f16E4 = 8;
                for (i = 0; i < 8; i++) {
                    D_80182EA8.q[i] = D_80184640.q[i];
                }
            }
            for (i = 0; i < 4; i++) {
                D_80182EA8.a[i] = D_80184640.c[i];
                D_80182EA8.c[i] = D_80184640.c[i];
            }
            for (i = 0; i < 7; i++) {
                D_80182EA8.d[i] = D_80184640.d[i];
            }
            for (i = 0; i < D_80182EA8.fB7C; i++) {
                D_80182EA8.p[i] = &D_80182EA8.a[i];
            }
            for (k = 0; i < 8; i++) {
                D_80182EA8.p[i] = &D_80182EA8.d[k];
                k++;
                if (k >= 7) {
                    k = 0;
                }
            }
            func_800DEE78();
            break;
        }
        func_8005CCE0(9, 1.5f, 0x10000, 64, 0);
        break;
    case 13:
        if (D_80184640.f1110 != 0) {
            D_80182EA8.f16E4 = 2;
            D_80182EA8.f16D8 = 11;
            D_80182EA8.f1110 = 1;
            D_80182EA8.f1100 = D_80184640.f1100;
            D_80182EA8.f1104 = D_80184640.f1104;
            D_80182EA8.f1108 = D_80184640.f1108;
            D_80182EA8.fB18 = D_80182EA8.f110C = D_80091E58 = D_80184640.f110C;
            D_80182EA8.fB70 = D_80182EA8.f16D4 = D_80184640.f16D4;
            for (i = 0; i < 16; i++) {
                D_80182EA8.f[i] = D_80184640.f[i];
            }
            func_800DEE78();
            break;
        }
        func_8005CCE0(9, 1.5f, 0x10000, 64, 0);
        break;
    case 14:
        D_80182EA8.f16E8 = 0;
        D_80182EA8.fB6C = 0;
        D_80182EA8.f16E4 = 4;
        D_80182EA8.fB0C = (D_80093334 % 9) == 8;
        c = D_800E4414[D_80093334 % 3];
#ifdef TARGET_PC
        c = xg2_test_demo_track(c); /* tests: XG2_DEMO_TRACK=N runs the demo on any track (port/src/testmode.cpp) */
#endif
        D_80182EA8.f16E0 = 0;
        D_80091E58 = 7;
        D_80182EA8.f16DC = c;
        func_8005FF44(1, c);
        D_80093334++;
        break;
    }
}
