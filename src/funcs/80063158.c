typedef struct { s32 v; u8 pad[12]; } T16;
typedef struct { u8 pad[0x1C]; T16 t[6]; u8 pad7C[0x5C]; } RR;
typedef struct { u8 pad[0xC]; s32 fC; } SM;
extern s32 D_801823C0, D_801823C4, D_801823C8, D_801823CC, D_80173D08, D_801839A8, D_80092B64;
extern u8 D_80093EE4[], D_80092CE0[], D_80092CD0[];
extern u8 D_80096540[], D_0001F080[];
extern s32 D_8004BA14;
extern RR D_80182EA8[];
extern u8 D_800DDC5C[];
s32 func_8006216C();
void func_8007BCA8();
void func_8007BA98();
void func_8007BB48();
void func_8005B224();
void func_8005F838();
void func_80063100();
void func_80070C3C();
s32 func_80070ED4(void);
void func_80070CD4();
void func_80070D50();
s32 func_800DD984();
s32 func_80066FD0(s32, s32);
s32 func_80063B0C(s32);
SM *P32 func_800639B0(s32);
void func_80063878(s32);
void func_8005C8D4(s32);
void func_800C0810(s32);

void func_80063158(s32 arg0, s32 arg1) {
    s32 i, j, n, v, r;

    if (arg1 != 0 && func_8006216C(D_80093EE4) == 0) {
        switch (D_801823C0) {
        case 0:
            if (func_8006216C(D_80092CE0) == 0) {
                func_8007BCA8();
                func_8007BA98(D_80096540, PC_LNUM(D_0001F080, 0x1F080));
                func_8007BB48(D_80096540, PC_LNUM(D_0001F080, 0x1F080));
                func_8005B224(D_8004BA14 + 0x18, D_80096540, PC_LNUM(D_0001F080, 0x1F080));
                func_8007BCA8();
                func_8007BA98(D_80096540, PC_LNUM(D_0001F080, 0x1F080));
                func_8007BB48(D_80096540, PC_LNUM(D_0001F080, 0x1F080));
                func_8005F838();
                D_801823C0++;
            } else {
                for (i = 0; i < 4; i++) {
                    if (D_80092CD0[i] != 0) {
                        D_801823C4 = 1;
                    }
                }
            }
            break;
        case 1:
            func_80070C3C(arg0, func_80063100);
            break;
        case 2:
            if (D_801823C4 != 0) {
                D_801823C8 -= 8;
                if (D_801823C8 <= 0) {
                    D_801823C8 = 0;
                    D_801823C4 = 0;
                    D_801823CC = D_80173D08;
                }
            } else {
                D_801823C8 += 4;
                if (D_801823C8 >= 255) {
                    D_801823C8 = 255;
                    D_801823C0++;
                }
            }
            break;
        case 3:
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 3; j++) {
                    n = func_80063B0C(func_80066FD0(i, j)) & 0xFFFF;
                    v = func_800639B0(n)->fC * 3 / 2;
                    if (v > 5400) {
                        v = 5400;
                    }
                    D_80182EA8[i].t[j].v = v;
                    D_80182EA8[i].t[j + 3].v = v;
                    func_80063878(n);
                }
            }
            D_801823C0++;
            break;
        case 4:
            r = func_80070ED4();
            if (r >= 0) {
                func_80070CD4(arg0, func_80063100, r, func_800DD984());
            } else {
                func_80063100(arg0, 1);
            }
            break;
        case 5:
            r = func_80070ED4();
            if (r >= 0) {
                func_80070D50(arg0, func_80063100, r, D_800DDC5C);
            } else {
                func_80063100(arg0, 1);
            }
            break;
        case 6:
            D_801823C0++;
            break;
        case 7:
            if (D_80173D08 > D_801823CC + 180) {
                func_8005C8D4(D_801839A8);
                D_80092B64 = 1;
                func_800C0810(0);
            }
            break;
        }
    } else if (D_801823C4 != 0) {
        D_801823C8 -= 8;
        if (D_801823C8 <= 0) {
            D_801823C8 = 0;
        }
    }
}
