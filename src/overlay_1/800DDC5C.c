typedef struct { s32 v; u8 n; u8 name[11]; } EN;
typedef struct { s32 flags[6]; EN a[6]; EN b[6]; } RE;
typedef struct { u8 d[92]; } R92;
typedef struct {
    u8 pad0[4];
    RE rec[13];
    s32 fAFC, fB00, fB04, fB08, fB0C, fB10, fB14, fB18, fB1C, fB20;
    s32 fB24[5];
    s32 fB38[13];
    s32 fB6C, fB70, fB74, fB78, fB7C, fB80, fB84;
    u8 padB88[0x10EC - 0xB88];
    s32 f10EC, f10F0, f10F4, f10F8, f10FC, f1100, f1104, f1108, f110C, f1110;
    R92 f1114[16];
    s32 f16D4, f16D8, f16DC, f16E0;
    u8 pad16E4[0x1718 - 0x16E4];
    s32 f1718[8];
} GS;
extern GS D_80182EA8;
extern s32 D_80092CD8, D_80092B7C;
extern R92 D_80183A30[4], D_80183BA0[4], D_80183D10[7];
extern u8 D_8018DBC8[];
extern u8 D_80184640[];
u16 func_800DCEDC(u8 *P32 *, s32 *);
s32 func_800DCF2C(u8 *P32 *, s32 *);
s8 func_800DCEA0(u8 *P32 *, s32 *);
s32 func_800DD004(s32, s32, s32);
void func_800DD9C4(u8 *P32 *, s32 *, R92 *);
void func_800619B0(void *, void *, s32);
#ifdef TARGET_PC
void xg2_save_ghost(u8 *, u32, s32); /* port/src/assets.cpp */
#endif
void func_8005C8D4(s32);
void func_8005CF84(s32);
void func_8005CF9C(s32);

s32 func_800DDC5C(u8 *P32 p, s32 len) {
    u16 a, b;
    s32 i, j, k, v;
    u32 n;

    a = func_800DCEDC(&p, &len);
    b = func_800DCEDC(&p, &len);
    if (a != 0x5847 || b < 0x3031) {
        return 0;
    }
    D_80092CD8 = func_800DCF2C(&p, &len);
    D_80092B7C = 0;
    for (i = 0; i < 13; i++) {
        for (j = 0; j < 6; j++) {
            if (func_800DCEA0(&p, &len)) {
                D_80182EA8.rec[i].flags[j] = 1;
            }
            D_80182EA8.rec[i].a[j].v = func_800DCF2C(&p, &len);
            D_80182EA8.rec[i].a[j].n = func_800DCEA0(&p, &len);
            for (k = 0; k < 8; k++) {
                D_80182EA8.rec[i].a[j].name[k] = func_800DCEA0(&p, &len);
            }
            D_80182EA8.rec[i].a[j].name[k] = 0;
            D_80182EA8.rec[i].b[j].v = func_800DCF2C(&p, &len);
            D_80182EA8.rec[i].b[j].n = func_800DCEA0(&p, &len);
            for (k = 0; k < 8; k++) {
                D_80182EA8.rec[i].b[j].name[k] = func_800DCEA0(&p, &len);
            }
            D_80182EA8.rec[i].b[j].name[k] = 0;
        }
    }
    D_80182EA8.fB00 = func_800DD004(0, func_800DCF2C(&p, &len), 0x10000);
    D_80182EA8.fAFC = func_800DD004(0, func_800DCF2C(&p, &len), 0x10000);
    D_80182EA8.fB04 = func_800DD004(0, func_800DCF2C(&p, &len), 0x10000);
    D_80182EA8.fB08 = func_800DCF2C(&p, &len);
    D_80182EA8.fB0C = func_800DCEA0(&p, &len);
    D_80182EA8.fB10 = func_800DCEA0(&p, &len);
    D_80182EA8.fB14 = func_800DD004(0, func_800DCEA0(&p, &len), 2);
    D_80182EA8.fB18 = func_800DD004(1, func_800DCEA0(&p, &len), 7);
    func_800DCEA0(&p, &len);
    D_80182EA8.fB20 = 0;
    i = func_800DCEA0(&p, &len);
    D_80182EA8.fB24[0] = (D_80182EA8.fB24[0] < i) ? i : D_80182EA8.fB24[0];
    i = func_800DCEA0(&p, &len);
    D_80182EA8.fB24[1] = (D_80182EA8.fB24[1] < i) ? i : D_80182EA8.fB24[1];
    i = func_800DCEA0(&p, &len);
    D_80182EA8.fB24[2] = (D_80182EA8.fB24[2] < i) ? i : D_80182EA8.fB24[2];
    i = func_800DCEA0(&p, &len);
    D_80182EA8.fB24[3] = (D_80182EA8.fB24[3] < i) ? i : D_80182EA8.fB24[3];
    i = func_800DCEA0(&p, &len);
    D_80182EA8.fB24[4] = (D_80182EA8.fB24[4] < i) ? i : D_80182EA8.fB24[4];
    for (i = 0; i < 13; i++) {
        D_80182EA8.fB38[i] = func_800DCEA0(&p, &len);
    }
    D_80182EA8.fB6C = func_800DD004(0, func_800DCEA0(&p, &len), 2);
    D_80182EA8.fB70 = func_800DCEA0(&p, &len);
    D_80182EA8.fB78 = func_800DD004(6, func_800DCEA0(&p, &len), 10);
    D_80182EA8.fB7C = func_800DD004(1, func_800DCEA0(&p, &len), 2);
    D_80182EA8.fB80 = func_800DD004(0, func_800DCEA0(&p, &len), 12);
    D_80182EA8.fB84 = func_800DCEA0(&p, &len);
    D_80182EA8.f10EC = func_800DCEA0(&p, &len);
    D_80182EA8.f10F0 = func_800DD004(0, func_800DCEA0(&p, &len), 2);
    D_80182EA8.f10F4 = func_800DD004(1, func_800DCEA0(&p, &len), 7);
    D_80182EA8.f10F8 = func_800DD004(0, func_800DCEA0(&p, &len), 2);
    D_80182EA8.f10FC = func_800DCEA0(&p, &len);
    for (i = 0; i < 8; i++) {
        D_80182EA8.f1718[i] = func_800DD004(0, func_800DCEA0(&p, &len), 7);
    }
    for (i = 0; i < 4; i++) {
        func_800DD9C4(&p, &len, &D_80183A30[i]);
    }
    for (i = 0; i < 4; i++) {
        func_800DD9C4(&p, &len, &D_80183BA0[i]);
    }
    for (i = 0; i < 7; i++) {
        func_800DD9C4(&p, &len, &D_80183D10[i]);
    }
    D_80182EA8.f1100 = func_800DCEA0(&p, &len);
    D_80182EA8.f1104 = func_800DCEA0(&p, &len);
    D_80182EA8.f1108 = func_800DD004(0, func_800DCEA0(&p, &len), 3);
    D_80182EA8.f110C = func_800DD004(1, func_800DCEA0(&p, &len), 7);
    D_80182EA8.f1110 = func_800DCEA0(&p, &len);
    D_80182EA8.f16D4 = func_800DCEA0(&p, &len);
    for (i = 0; i < 16; i++) {
        func_800DD9C4(&p, &len, &D_80182EA8.f1114[i]);
    }
    D_80182EA8.f16D8 = func_800DD004(0, func_800DCEA0(&p, &len), 14);
    D_80182EA8.f16DC = func_800DD004(0, func_800DCEA0(&p, &len), 18);
    D_80182EA8.f16E0 = func_800DD004(0, func_800DCEA0(&p, &len), 5);
    if (D_80182EA8.fB84 != 0 && (u32)(D_80182EA8.f16D8 - 6) < 5) {
        D_80182EA8.f16D8 = 12;
    } else if (D_80182EA8.f1110 != 0 && D_80182EA8.f16D8 == 11) {
        D_80182EA8.f16D8 = 13;
    }
    for (i = 0; i < 5800U; i++) {
        D_8018DBC8[i] = func_800DCEA0(&p, &len);
    }
#ifdef TARGET_PC
    xg2_save_ghost(D_8018DBC8, 5800, 0); /* saved in the N64's layout (800DD418) */
#endif
    func_800619B0(D_80184640, &D_80182EA8, 5944);
    func_8005C8D4(D_80182EA8.fB00);
    func_8005CF84(D_80182EA8.fAFC);
    func_8005CF9C(D_80182EA8.fB04);
    return 1;
}
