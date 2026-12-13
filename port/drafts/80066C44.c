typedef struct { s32 v; s8 f4; char name[11]; } T16;
typedef struct { s32 f0[6]; T16 t[2][6]; } RC;
typedef struct { s32 f0; s32 f4; u8 pad[0x54]; } P5;
typedef struct {
    s32 f0;
    RC rec[13];
    s32 fAFC, fB00, fB04, fB08, fB0C, fB10, fB14, fB18, fB1C, fB20, fB24, fB28, fB2C, fB30, fB34;
    s32 fB38[13];
    s32 fB6C, fB70, fB74, fB78, fB7C, fB80, fB84;
    P5 a[4];
    P5 b[4];
    P5 c[7];
    s32 f10EC, f10F0, f10F4, f10F8, f10FC, f1100, f1104, f1108, f110C, f1110;
    P5 d[16];
    s32 f16D4, f16D8, f16DC, f16E0, f16E4, f16E8, f16EC, f16F0, f16F4;
    P5 *P32 ptr[8];
    s32 idx[8];
} GS;
typedef struct { s8 trk, cls; } GK;
extern GS D_80182EA8;
extern GS D_80184640;
extern P5 D_801845E0;
extern GK D_8018DBC8;
extern char *P32 D_80093318[];
void func_80066A60(P5 *, s32, s32);
void func_800619B0(u8 *d, u8 *s, u32 n);

void func_80066C44(void) {
    s32 i, j, v, k;
    char *s;
    char *d0, *d1;
    char c;
    s32 *p;

    D_80182EA8.f0 = 0;
    for (i = 0; i < 13; i++) {
        for (j = 0; j < 6; j++) {
            v = 0;
            if (((i == 0 || i == 8) && j == 0) || i >= 12) {
                v = 1;
                D_80182EA8.rec[i].f0[j] = v;
            } else {
                D_80182EA8.rec[i].f0[j] = v;
            }
            d1 = D_80182EA8.rec[i].t[1][j].name;
            d0 = D_80182EA8.rec[i].t[0][j].name;
            k = (i * 6 + j) % 7;
            s = D_80093318[k];
            D_80182EA8.rec[i].t[0][j].v = 3600;
            D_80182EA8.rec[i].t[0][j].f4 = k + 13;
            D_80182EA8.rec[i].t[1][j].v = 0;
            D_80182EA8.rec[i].t[1][j].f4 = k + 13;
            while ((c = *s) != 0) {
                s++;
                *d0++ = c;
                *d1++ = c;
            }
            *d1 = 0;
            *d0 = 0;
        }
    }
    D_80182EA8.fAFC = 0xC000;
    D_80182EA8.fB00 = 0xC000;
    D_80182EA8.fB04 = 0xC000;
    D_80182EA8.fB14 = 2;
    D_80182EA8.fB08 = 0;
    D_80182EA8.fB0C = 0;
    D_80182EA8.fB10 = 0;
    D_80182EA8.fB18 = 3;
    D_80182EA8.fB1C = 0;
    D_80182EA8.fB20 = 0;
    D_80182EA8.fB24 = 0;
    D_80182EA8.fB28 = 0;
    D_80182EA8.fB2C = 0;
    D_80182EA8.fB30 = 0;
    D_80182EA8.fB34 = 0;
    i = 12;
    p = D_80182EA8.fB38 + i;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    D_80182EA8.fB6C = 0;
    D_80182EA8.fB70 = 1;
    D_80182EA8.fB78 = 6;
    D_80182EA8.fB7C = 0;
    D_80182EA8.fB80 = -1;
    D_80182EA8.fB84 = 0;
    D_80182EA8.f10F8 = 0;
    D_80182EA8.f10FC = 1;
    D_80182EA8.f10EC = D_80182EA8.fB0C;
    D_80182EA8.f10F0 = D_80182EA8.fB14;
    D_80182EA8.f10F4 = D_80182EA8.fB18;
    for (i = 0; i < 4; i++) {
        func_80066A60(&D_80182EA8.a[i], i, 1);
        func_80066A60(&D_80182EA8.b[i], i, 1);
    }
    for (i = 0; i < 7; i++) {
        func_80066A60(&D_80182EA8.c[i], i, 0);
    }
    func_80066A60(&D_801845E0, 0, 0);
    D_80182EA8.f1104 = -1;
    D_80182EA8.f1100 = 0;
    D_80182EA8.f1108 = 0;
    D_80182EA8.f1110 = 0;
    D_80182EA8.f16D4 = 1;
    D_80182EA8.f110C = D_80182EA8.fB18;
    for (i = 0; i < 16; i++) {
        func_80066A60(&D_80182EA8.d[i], i, 1);
        D_80182EA8.d[i].f4 = -1;
    }
    D_80182EA8.f16D8 = 6;
    D_80182EA8.f16DC = 0;
    D_80182EA8.f16E0 = 0;
    D_80182EA8.f16E4 = 0;
    D_80182EA8.f16E8 = 0;
    D_80182EA8.f16EC = 0;
    D_80182EA8.f16F0 = 0;
    for (i = 0; i < 8; i++) {
        D_80182EA8.ptr[i] = &D_80182EA8.c[i];
        D_80182EA8.idx[i] = i;
    }
    func_800619B0(&D_80184640, &D_80182EA8, sizeof(GS));
    D_8018DBC8.trk = -1;
    D_8018DBC8.cls = -1;
}
