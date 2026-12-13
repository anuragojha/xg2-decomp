typedef struct { s32 v; s8 f4; char name[11]; } T16;
typedef struct { s32 f0[6]; T16 t[2][6]; } RC;
typedef struct { s32 f0; u32 f4; u8 pad[0x54]; } P5;
typedef struct {
    s32 f0;
    RC rec[13];
    s32 fAFC, fB00, fB04, fB08, fB0C, fB10, fB14, fB18, fB1C, fB20, fB24, fB28, fB2C, fB30, fB34;
    s32 fB38[13];
    s32 fB6C, fB70;
    f32 fB74;
    s32 fB78, fB7C, fB80, fB84;
    P5 a[4];
    P5 b[4];
    P5 c[7];
    s32 f10EC, f10F0, f10F4, f10F8, f10FC, f1100, f1104, f1108, f110C, f1110;
    P5 d[16];
    s32 f16D4, f16D8, f16DC, f16E0, f16E4, f16E8, f16EC, f16F0, f16F4;
    P5 *P32 ptr[8];
    s32 idx[8];
} GS;
typedef struct { s8 f0; u8 pad[3]; f32 f4; s8 f8[4]; } LE;
extern GS D_80182EA8;
extern u8 D_80093300[];
extern s32 D_80173D08;
extern u8 D_800E1794[], D_800E4064[];
void func_8005FF44(s32);
LE *P32 func_800669F8(s32);
void func_800C9138(u8 *, s32);
void func_800DED54();
void func_800D44E0(s32, s32, s32, s32 *, s32 *, s32, s32 *, s32 *, s32 *);
void func_800D45C4(s32 *, s32 *, s32);

void func_800DEE78(void) {
    s32 pa[8];
    s32 pb[8];
    s32 x;
    s32 y;
    s32 k;
    s32 v, i, n, w;
    u32 j;
    LE *e;

    switch (D_80182EA8.f16D8) {
    case 0:
        D_80182EA8.f16F4 = D_80182EA8.fB14;
        func_8005FF44(0);
        return;
    case 1:
    case 2:
        D_80182EA8.f16F4 = 0;
        goto common;
    case 3:
    case 4:
        v = 0;
        if (D_80182EA8.f16E8 >= 3) {
            v = D_80182EA8.fB14;
        }
        D_80182EA8.f16F4 = v;
        goto common;
    case 5:
        D_80182EA8.f16F4 = 1;
        goto common;
    case 6:
    case 7:
    case 8:
    case 9:
        if (D_80182EA8.fB80 < 0) {
            D_80182EA8.f16EC = D_80182EA8.f16E8 = 1;
            D_80182EA8.f16F0 = 2;
        } else {
            D_80182EA8.f16F0 = D_80182EA8.f16EC = D_80182EA8.f16E8 = D_80182EA8.fB7C;
        }
        n = (s32)func_800669F8(D_80182EA8.f16D8);
        e = (LE *)PC_ADDR((++D_80182EA8.fB80 * 12 + n));
        D_80182EA8.f16DC = e->f0;
        D_80182EA8.f16E0 = e->f8[D_80182EA8.fB6C];
        D_80182EA8.fB74 = e->f4;
        if (D_80182EA8.f16D8 == 9) {
            for (i = 0; i < 6; i++) {
                D_80182EA8.rec[D_80182EA8.f16DC].f0[i] = 1;
            }
        } else {
            for (i = 0; i <= D_80182EA8.f16E0; i++) {
                D_80182EA8.rec[D_80182EA8.f16DC].f0[i] = 1;
            }
        }
        D_80182EA8.f16F4 = D_80182EA8.fB14;
        if (D_80182EA8.fB80 == 0) {
            func_800C9138(D_800E1794, 0);
            return;
        }
        goto common;
    case 10:
        n = D_80182EA8.fB80;
        w = D_80182EA8.fB6C;
        D_80182EA8.f16F0 = D_80182EA8.f16EC = D_80182EA8.f16E8 = 1;
        n++;
        D_80182EA8.fB80 = n;
        D_80182EA8.f16DC = D_80093300[n];
        D_80182EA8.f16E0 = w;
        D_80182EA8.f16F4 = 0;
        if (n == 0) {
            func_800C9138(D_800E1794, 0);
            return;
        }
        func_800DED54(w, n);
    common:
        func_8005FF44(0);
        return;
    case 11:
        D_80182EA8.f1104++;
        func_800D44E0(D_80182EA8.f1100, D_80182EA8.f1104, 0, &x, pa, 0, &y, pb, &k);
        func_800D45C4(&x, pa, D_80182EA8.f1104);
        func_800D45C4(&y, pb, D_80182EA8.f1104);
        D_80182EA8.f16E8 = 2;
        D_80182EA8.f16EC = 2;
        D_80182EA8.f16F0 = 2;
        if (D_80182EA8.f1108 >= 3) {
            D_80182EA8.f16E0 = 0;
            D_80182EA8.f16DC = D_80173D08 % 6 + 13;
        } else {
            D_80182EA8.f16DC = D_80093300[D_80182EA8.f1108 * 4 + k];
            D_80182EA8.f16E0 = 0;
        }
        j = D_80182EA8.d[pb[0]].f4;
        if (j >= 2) {
            j = 1;
        }
        D_80182EA8.ptr[1 - j] = &D_80182EA8.d[pa[0]];
        D_80182EA8.ptr[j] = &D_80182EA8.d[pb[0]];
        D_80182EA8.ptr[0]->f4 = 0;
        D_80182EA8.ptr[1]->f4 = 1;
        D_80182EA8.f16F4 = D_80182EA8.f1108 >= 3;
        func_800C9138(D_800E4064, 0);
        return;
    }
}
