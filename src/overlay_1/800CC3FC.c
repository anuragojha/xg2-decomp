/* CC_FLAGS: -fforce-addr */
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
extern GS D_80182EA8, D_80184640;
extern s32 D_800E650C, D_800E64FC, D_800E6500, D_800E6504, D_800E6984;
extern u16 D_800B3A20;
extern u8 D_800E3F5C[], D_8018DBC8[];
s32 func_80070ED4(void);
void func_800C9138(u8 *, s32);
void func_800619B0(void *, void *, s32);
void *P32 func_800639B0(u16);
void func_80070DC4();
s32 func_800DD984();
void func_800CC3E8();
void func_800DD9A0();

void func_800CC3FC(s32 arg0) {
    s32 slot;
    s32 i;

    slot = func_80070ED4();
    if (slot >= 0) {
        if (D_800E650C != 0) {
            func_800C9138(D_800E3F5C, 0);
            D_800E6984 = 5;
        } else {
            if (D_800E64FC != 0) {
                D_80184640.fB78 = D_80182EA8.f16D8;
                D_80184640.fB7C = D_80182EA8.fB7C;
                D_80184640.fB80 = D_80182EA8.fB80;
                D_80184640.f10EC = D_80182EA8.f10EC = D_80182EA8.fB0C;
                D_80184640.f10F0 = D_80182EA8.f10F0 = D_80182EA8.fB14;
                D_80184640.f10F4 = D_80182EA8.f10F4 = D_80182EA8.fB18;
                D_80184640.f10F8 = D_80182EA8.f10F8 = D_80182EA8.fB6C;
                D_80184640.f10FC = D_80182EA8.f10FC = D_80182EA8.fB70;
                for (i = 0; i < 8; i++) {
                    D_80184640.idx[i] = D_80182EA8.idx[i];
                }
                for (i = 0; i < 4; i++) {
                    D_80184640.b[i] = D_80182EA8.b[i] = D_80182EA8.a[i];
                }
                for (i = 0; i < 7; i++) {
                    D_80184640.c[i] = D_80182EA8.c[i];
                }
                D_80182EA8.fB84 = 1;
                D_80184640.fB84 = 1;
            } else if (D_800E6500 != 0) {
                D_80184640.f1100 = D_80182EA8.f1100;
                D_80184640.f1104 = D_80182EA8.f1104;
                D_80184640.f1108 = D_80182EA8.f1108;
                D_80184640.f110C = D_80182EA8.f110C = D_80182EA8.fB18;
                for (i = 0; i < 16; i++) {
                    D_80184640.d[i] = D_80182EA8.d[i];
                }
                D_80182EA8.f1110 = 1;
                D_80184640.f1110 = 1;
                D_80184640.f16D4 = D_80182EA8.fB70;
            } else if (D_800E6504 != 0) {
                func_800619B0(D_8018DBC8, func_800639B0(D_800B3A20), 0x16A8);
            }
            for (i = 0; i < 13; i++) {
                D_80184640.rec[i] = D_80182EA8.rec[i];
            }
            for (i = 0; i < 4; i++) {
                D_80184640.a[i] = D_80182EA8.a[i];
            }
            D_80184640.fAFC = D_80182EA8.fAFC;
            D_80184640.fB00 = D_80182EA8.fB00;
            D_80184640.fB04 = D_80182EA8.fB04;
            D_80184640.fB08 = D_80182EA8.fB08;
            D_80184640.fB0C = D_80182EA8.fB0C;
            D_80184640.fB10 = D_80182EA8.fB10;
            D_80184640.fB14 = D_80182EA8.fB14;
            D_80184640.fB18 = D_80182EA8.fB18;
            D_80184640.fB1C = D_80182EA8.fB1C;
            D_80184640.fB6C = D_80182EA8.fB6C;
            D_80184640.fB70 = D_80182EA8.fB70;
            D_80184640.fB24 = D_80182EA8.fB24;
            D_80184640.fB28 = D_80182EA8.fB28;
            D_80184640.fB2C = D_80182EA8.fB2C;
            D_80184640.fB30 = D_80182EA8.fB30;
            D_80184640.fB34 = D_80182EA8.fB34;
            for (i = 0; i < 13; i++) {
                D_80184640.fB38[i] = D_80182EA8.fB38[i];
            }
            D_80184640.f16D8 = D_80182EA8.f16D8;
            D_80184640.f16DC = D_80182EA8.f16DC;
            D_80184640.f16E0 = D_80182EA8.f16E0;
            func_80070DC4(arg0, func_800CC3E8, slot, func_800DD984(), func_800DD9A0);
            D_800E6984 = 7;
        }
    } else {
        D_800E6984 = 8;
    }
}
