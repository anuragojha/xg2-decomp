typedef struct { s32 w[8]; } S32;
typedef struct { s32 w[10]; } S40;
typedef struct { u8 f0; u8 f1; u8 pad2[2]; s16 f4; u8 pad6[0x14 - 6]; s32 f14; u8 pad18[0x20 - 0x18]; } B32;
typedef struct OBJ { void (*P32 fn)(struct OBJ *, s32); } OBJ;
extern s32 D_80173C28;
extern s32 D_8018D6E8, D_8018D6EC, D_8018D6F0, D_8018D6F4;
extern s32 D_800B2A20, D_800B39B0;
extern OBJ *P32 D_8018D628;
extern OBJ *P32 D_800B2A28;
extern s32 D_8018D62C, D_80091E74;
extern S32 D_80096880;
extern S40 D_800968A0;
extern s32 D_8018D6B4, D_8018D6B8, D_8018D6BC, D_8018D6C0, D_8018D6C4, D_8018D6C8, D_8018D6CC, D_8018D6D0, D_8018D6D4, D_8018D6D8, D_8018D6DC, D_8018D700, D_8018D708;
extern s32 D_8018D68C, D_8018D690, D_8018D694, D_8018D698, D_8018D69C, D_8018D6A4, D_8018D6A8;
extern void *P32 D_8018D6FC, *P32 D_8018D704, *P32 D_8018D6F8, *P32 D_8018D6E0, *P32 D_8018D6E4, *P32 D_8018D70C, *P32 D_8018D710;
extern s32 D_8018D6A0, D_8018D714, D_8018D6AC, D_8018D6B0;
extern s32 D_800B3320;
extern s32 D_801822E0[];
extern u8 D_80182280[];
extern s32 D_8017C950;
void func_800ABA58(s32);
void func_800A9AE8(s32);
s32 *P32 func_800ABE68(s32);
void func_8009C360(void);
void func_8009B928(S32 *);
void func_80061A9C(void *, s32, s32);
void func_8009C9D0(B32 *);
void func_800A92A8(S40 *);
void func_800A6C30(s32);
s32 func_800DA858(s32);
s32 func_80063A20(s32);
void *P32 func_8004D4A8(s32);
void func_80063A3C(s32, void *);
s32 func_8004E6C8(s32);
s32 func_8004E6F4(s32);
void func_800AE368(s32);

void func_8009F528(s32 a) {
    S32 s;
    B32 b;
    S40 c;
    s32 i;
    void *p;

    if (a == 23 || a == 19) {
        func_800ABA58(1);
        func_800A9AE8(1);
        D_80173C28 = 0;
        if (a == 23) {
            D_8018D6E8 = *func_800ABE68(0x10064);
            D_8018D6EC = *func_800ABE68(0x10065);
            D_8018D6F0 = *func_800ABE68(0x10068);
            D_8018D6F4 = *func_800ABE68(0x10067);
        }
        D_800B2A20 = 1;
        func_8009C360();
        D_8018D628 = D_800B2A28;
        D_8018D62C = D_80091E74;
        for (i = 0; i < 60; i++) {
            PC_FN(D_8018D628->fn)(D_8018D628, 0);
        }
        for (i = 0; i < 4; i++) {
            s = D_80096880;
            func_8009B928(&s);
        }
        func_80061A9C(&b, 0, 32);
        b.f0 = 3;
        b.f1 = 7;
        b.f4 = 1;
        b.f14 = 0x10000;
        func_8009C9D0(&b);
        c = D_800968A0;
        func_800A92A8(&c);
        func_800A6C30(1);
        D_800B2A20 = 0;
        D_800B39B0 = 0;
    }
    if (a == 23 || a == 20 || a == 21 || a == 22) {
        D_8018D6B4 = 0;
        D_8018D6B8 = 0;
        D_8018D6BC = 0;
        D_8018D6C0 = 0;
        D_8018D6C4 = 0;
        D_8018D6C8 = 0;
        D_8018D6CC = 0;
        D_8018D6D0 = 0;
        D_8018D6D4 = 0;
        D_8018D6D8 = 0;
        D_8018D6DC = 0;
        D_8018D700 = 0;
        D_8018D708 = 0;
        if (a == 23 || a == 20) {
            D_8018D68C = func_800DA858(75);
            D_8018D690 = func_800DA858(72);
            D_8018D694 = func_800DA858(74);
            D_8018D698 = func_800DA858(73);
            D_8018D69C = func_800DA858(1);
            D_8018D6A4 = func_800DA858(89);
            D_8018D6A8 = func_800DA858(91);
            D_8018D6FC = func_8004D4A8(func_80063A20(166));
            D_8018D704 = func_8004D4A8(func_80063A20(133));
            D_8018D6F8 = func_8004D4A8(func_80063A20(161));
            func_80063A3C(161, D_8018D6F8);
            D_8018D6E0 = func_8004D4A8(func_80063A20(107));
            func_80063A3C(107, D_8018D6E0);
            D_8018D6E4 = func_8004D4A8(func_80063A20(96));
            func_80063A3C(96, D_8018D6E4);
        } else {
            D_8018D68C = 0;
            D_8018D690 = 0;
            D_8018D694 = 0;
            D_8018D698 = 0;
            D_8018D69C = 0;
            D_8018D6A4 = 0;
            D_8018D6A8 = 0;
            D_8018D6FC = 0;
            D_8018D704 = 0;
        }
        if (a == 23 || a == 21 || a == 22) {
            D_8018D6A0 = func_800DA858(88);
        } else {
            D_8018D6A0 = 0;
        }
        if (D_801822E0[D_800B3320] == 0) {
            if (D_800B3320 >= 13) {
                D_801822E0[D_800B3320] = func_8004E6F4(D_800B3320 % 13);
            } else {
                D_801822E0[D_800B3320] = func_8004E6C8(D_800B3320);
            }
        }
        if (D_80182280[D_800B3320 % 13] == 0) {
            func_800AE368(D_800B3320 % 13);
            D_80182280[D_800B3320 % 13] = 1;
        }
        if (a == 22 || a == 23) {
            D_8018D70C = func_8004D4A8(func_80063A20(76));
            func_80063A3C(76, D_8018D70C);
        }
        if (a == 23 || a == 21) {
            D_8018D710 = func_8004D4A8(func_80063A20(11));
            D_8018D714 = 0;
            D_8018D6AC = func_800DA858(95);
            D_8018D6B0 = func_800DA858(94);
        } else {
            D_8018D710 = 0;
            D_8018D714 = 0;
            D_8018D6AC = 0;
            D_8018D6B0 = 0;
        }
    }
    if (a == 5 && D_8017C950 < 2) {
        D_8018D6E8 = *func_800ABE68(0x10064);
    }
    if (a == 3 && D_8017C950 < 2) {
        D_8018D6EC = *func_800ABE68(0x10065);
    }
    if (a == 8 && D_8017C950 < 2) {
        D_8018D6F0 = *func_800ABE68(0x10068);
    }
    if (a == 1 && D_8017C950 < 2) {
        D_8018D6F4 = *func_800ABE68(0x10067);
    }
    if (a == 23) {
        for (i = 1; i < 13; i++) {
            D_801822E0[i] = func_8004E6C8(i);
            D_801822E0[i + 13] = func_8004E6F4(i);
            func_800AE368(i);
            D_80182280[i] = 1;
        }
    }
}
