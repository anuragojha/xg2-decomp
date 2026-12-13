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
extern GS D_80184640;
extern GS D_80182EA8;
extern u8 D_8018DBC8[];
s32 func_80061884(void);
#ifdef TARGET_PC
void func_800619B0(void *, void *, s32);
void xg2_save_ghost(u8 *, u32, s32); /* port/src/assets.cpp */
#endif
void func_800DCDA8(s32 *, s32 *, u8);
void func_800DCDD0(s32 *, s32 *, u16);
void func_800DCE00(s32 *, s32 *, s32);
void func_800DD030(s32 *, s32 *, P5 *);

s32 func_800DD418(s32 a) {
    s32 n = 0;
    s32 i, j, k;

    func_800DCDD0(&a, &n, 0x5847);
    func_800DCDD0(&a, &n, 0x3031);
    func_800DCE00(&a, &n, func_80061884());
    for (i = 0; i < 13; i++) {
        for (j = 0; j < 6; j++) {
            func_800DCDA8(&a, &n, D_80184640.rec[i].f0[j]);
            func_800DCE00(&a, &n, D_80184640.rec[i].t[0][j].v);
            func_800DCDA8(&a, &n, D_80184640.rec[i].t[0][j].f4);
            for (k = 0; k < 8; k++) {
                func_800DCDA8(&a, &n, D_80184640.rec[i].t[0][j].name[k]);
            }
            func_800DCE00(&a, &n, D_80184640.rec[i].t[1][j].v);
            func_800DCDA8(&a, &n, D_80184640.rec[i].t[1][j].f4);
            for (k = 0; k < 8; k++) {
                func_800DCDA8(&a, &n, D_80184640.rec[i].t[1][j].name[k]);
            }
        }
    }
    func_800DCE00(&a, &n, D_80184640.fB00);
    func_800DCE00(&a, &n, D_80184640.fAFC);
    func_800DCE00(&a, &n, D_80184640.fB04);
    func_800DCE00(&a, &n, D_80184640.fB08);
    func_800DCDA8(&a, &n, D_80184640.fB0C);
    func_800DCDA8(&a, &n, D_80184640.fB10);
    func_800DCDA8(&a, &n, D_80184640.fB14);
    func_800DCDA8(&a, &n, D_80184640.fB18);
    func_800DCDA8(&a, &n, D_80184640.fB1C);
    func_800DCDA8(&a, &n, D_80184640.fB24);
    func_800DCDA8(&a, &n, D_80184640.fB28);
    func_800DCDA8(&a, &n, D_80184640.fB2C);
    func_800DCDA8(&a, &n, D_80184640.fB30);
    func_800DCDA8(&a, &n, D_80184640.fB34);
    for (i = 0; i < 13; i++) {
        func_800DCDA8(&a, &n, D_80184640.fB38[i]);
    }
    func_800DCDA8(&a, &n, D_80182EA8.fB6C);
    func_800DCDA8(&a, &n, D_80182EA8.fB70);
    func_800DCDA8(&a, &n, D_80184640.fB78);
    func_800DCDA8(&a, &n, D_80184640.fB7C);
    func_800DCDA8(&a, &n, D_80184640.fB80);
    func_800DCDA8(&a, &n, D_80184640.fB84);
    func_800DCDA8(&a, &n, D_80184640.f10EC);
    func_800DCDA8(&a, &n, D_80184640.f10F0);
    func_800DCDA8(&a, &n, D_80184640.f10F4);
    func_800DCDA8(&a, &n, D_80184640.f10F8);
    func_800DCDA8(&a, &n, D_80184640.f10FC);
    for (i = 0; i < 8; i++) {
        func_800DCDA8(&a, &n, D_80184640.idx[i]);
    }
    for (i = 0; i < 4; i++) {
        func_800DD030(&a, &n, &D_80184640.a[i]);
    }
    for (i = 0; i < 4; i++) {
        func_800DD030(&a, &n, &D_80184640.b[i]);
    }
    for (i = 0; i < 7; i++) {
        func_800DD030(&a, &n, &D_80184640.c[i]);
    }
    func_800DCDA8(&a, &n, D_80184640.f1100);
    func_800DCDA8(&a, &n, D_80184640.f1104);
    func_800DCDA8(&a, &n, D_80184640.f1108);
    func_800DCDA8(&a, &n, D_80184640.f110C);
    func_800DCDA8(&a, &n, D_80184640.f1110);
    func_800DCDA8(&a, &n, D_80184640.f16D4);
    for (i = 0; i < 16; i++) {
        func_800DD030(&a, &n, &D_80184640.d[i]);
    }
    func_800DCDA8(&a, &n, D_80184640.f16D8);
    func_800DCDA8(&a, &n, D_80184640.f16DC);
    func_800DCDA8(&a, &n, D_80184640.f16E0);
#ifdef TARGET_PC
    /* the saved lap is memory copied as is: write it in the N64's layout, so the save is the N64's bytes */
    {
        static u8 n64[0x16A8];
        func_800619B0(n64, D_8018DBC8, 0x16A8);
        xg2_save_ghost(n64, 0x16A8, 1);
        for (i = 0; (u32)i < 0x16A8; i++) {
            func_800DCDA8(&a, &n, n64[i]);
        }
    }
#else
    for (i = 0; (u32)i < 0x16A8; i++) {
        func_800DCDA8(&a, &n, D_8018DBC8[i]);
    }
#endif
    return n;
}
