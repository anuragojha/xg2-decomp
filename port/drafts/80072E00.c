typedef struct { u8 pad0[0x31C]; s32 st[4]; s32 a32C[4]; s32 a33C[4]; s32 a34C[4]; s32 a35C[4]; s32 a36C[4]; s32 a37C[4]; } PK;
typedef struct { u8 pad[0x68]; } PD;
typedef struct { u16 type; u8 status; u8 err; } CS;
extern PK D_801887D0;
extern PD D_8018894C[];
extern u8 D_801887A0[];
extern void *P32 D_80188770;
extern u8 D_8017C890[];
extern CS D_80192860[];
extern u8 D_8018AD28[];
extern s32 D_80093EFC, D_80093F00, D_80093F04, D_80093F08;
extern s32 D_800925C8;
extern s32 D_8017C940;
u32 func_80061924(void);
void func_8007BA98(void *, s32);
void func_8007BC28(void *, s32);
void func_8007CD08(void *, void *, s32);
void func_8007CF98(s32, void *, void *);
void func_80087BC8(void *);
void func_80087C4C(void *);
s32 func_8008C898(PD *);
s32 func_8008CA00(PD *);
s32 func_8008CCE8(void *, PD *, s32);

void func_80072E00(s32 force) {
    s32 queried;
    s32 ch;
    s32 i;
    s32 flag;

    s32 chk;
    queried = 0;

    func_8007CF98(5, D_801887A0, D_8017C890);
    if (force != 0) {
        D_80093F04 = 1;
    }
    for (ch = 0; ch < 4; ch++) {
        if (D_801887D0.st[ch] == 5) {
            if (D_80093F04 != 0 || D_800925C8 != 0) {
                if (D_80093F08 == 0) {
                    if (func_8008CCE8(D_801887A0, &D_8018894C[ch], ch) == 0) {
                        D_801887D0.a33C[ch] = 0;
                    } else {
                        D_801887D0.a33C[ch] = 1;
                    }
                    D_801887D0.a32C[ch] = 1;
                }
                for (i = 0; i < 3; i++) {
                    if (func_8008C898(&D_8018894C[ch]) != 0) {
                        D_801887D0.a33C[ch] = 1;
                    }
                }
            } else {

                if (D_801887D0.a35C[ch] > 0 && force == 0 && D_8017C940 == 0) {
                    if (D_801887D0.a36C[ch] > 0) {
                        chk = func_80061924() % D_801887D0.a36C[ch] == 0;
                    } else if (D_801887D0.a35C[ch] < D_801887D0.a37C[ch]) {
                        chk = func_80061924() % (D_801887D0.a37C[ch] - D_801887D0.a35C[ch]) == 0;
                    } else {
                        chk = 1;
                    }
                    D_801887D0.a35C[ch]--;
                } else {
                    chk = 0;
                }
                if (D_801887D0.a33C[ch] != 0) {
                    if (D_80093EFC >= 15 && D_80093F00 == ch) {
                        if (queried == 0) {
                            func_8007BC28(D_80192860, 16);
                            func_80087BC8(D_801887A0);
                            func_8007CD08(D_801887A0, 0, 1);
                            func_8007BA98(D_8018AD28, 64);
                            func_80087C4C(D_80192860);
                            queried = 1;
                        }
                        if ((D_80192860[ch].status & 1) && func_8008CCE8(D_801887A0, &D_8018894C[ch], ch) == 0) {
                            D_801887D0.a33C[ch] = 0;
                            D_801887D0.a32C[ch] = 1;
                            D_801887D0.a34C[ch] = 0;
                        } else if (D_80192860[ch].status & 2) {
                            D_801887D0.a34C[ch] = 1;
                        }
                    }
                } else if (chk != 0) {
                    if (D_801887D0.a32C[ch] == 0) {
                        if (func_8008CA00(&D_8018894C[ch]) != 0) {
                            D_801887D0.a33C[ch] = 1;
                        }
                        D_801887D0.a32C[ch] = 1;
                    }
                } else if (D_801887D0.a32C[ch] != 0) {
                    if (func_8008C898(&D_8018894C[ch]) == 0) {
                        D_801887D0.a32C[ch] = 0;
                    } else {
                        D_801887D0.a33C[ch] = 1;
                    }
                }
            }
        } else if (D_80093EFC >= 15 && D_80093F00 == ch) {
            if (queried == 0) {
                func_8007BC28(D_80192860, 16);
                func_80087BC8(D_801887A0);
                func_8007CD08(D_801887A0, 0, 1);
                func_8007BA98(D_8018AD28, 64);
                func_80087C4C(D_80192860);
                queried = 1;
            }
            if (D_80192860[ch].status & 2) {
                D_801887D0.a34C[ch] = 1;
            }
            if ((D_80192860[ch].status & 1) &&
                (D_801887D0.a34C[ch] != 0 || D_801887D0.st[ch] == 0 || D_801887D0.st[ch] == 1)) {
                if (func_8008CCE8(D_801887A0, &D_8018894C[ch], ch) == 0) {
                    D_801887D0.a32C[ch] = 0;
                    D_801887D0.a33C[ch] = 0;
                    D_801887D0.a34C[ch] = 0;
                    D_801887D0.a35C[ch] = 0;
                    D_801887D0.a36C[ch] = 0;
                    D_801887D0.a37C[ch] = 0;
                    D_801887D0.st[ch] = 5;
                } else {
                    D_801887D0.st[ch] = 7;
                    D_801887D0.a34C[ch] = 0;
                }
            }
        }
    }
    if (++D_80093EFC >= 16) {
        D_80093EFC = 0;
        if (++D_80093F00 >= 4) {
            D_80093F00 = 0;
        }
    }
    D_80093F08 = (D_80093F04 != 0 || D_800925C8 != 0);
    func_8007CF98(5, D_80188770, D_8017C890);
}
