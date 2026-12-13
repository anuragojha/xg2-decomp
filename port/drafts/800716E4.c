typedef struct { u8 pad0[0x164]; s32 f164; u8 pad168[0x31C - 0x168]; s32 st[4]; s32 a32C[4]; s32 a33C[4]; s32 a34C[4]; s32 a35C[4]; s32 a36C[4]; s32 a37C[4]; } PK;
typedef struct { u8 pad[0x68]; } PD;
extern PK D_801887D0;
extern PD D_8018894C[];
extern s32 D_80188940;
extern u8 D_801887A0[];
extern u8 D_80092CD0[];
s32 func_80070F50(s32, s32, s32, s32, s32, s32, s32);
void func_80071360(s32 n);
s32 func_80071408(s32);
s32 func_8008B858(void *, PD *, s32);
s32 func_8008C528(PD *);
s32 func_8008CCE8(void *, PD *, s32);

void func_800716E4(s32 a0, s32 ch, s32 mode_A) { s32 mode = mode_A;
    u8 *gp1;
    PD *g33_5;
    s32 k31_4;
    PD *pd;
    s32 pending;
    s32 done;
    s32 r;
    s32 i;

    s32 v;
    do {
        pending = 0;
    } while (0);
    pd = &D_8018894C[ch];

    D_801887D0.a32C[ch] = 0;
    D_801887D0.a33C[ch] = 0;
    D_801887D0.a34C[ch] = 0;
    D_801887D0.a35C[ch] = 0;
    D_801887D0.a36C[ch] = 0;
    D_801887D0.a37C[ch] = 0;
    k31_4 = 2;
    g33_5 = D_8018894C;
    do {
    gp1 = D_801887A0;
    done = 1;
    if (pending != 0) {
        r = pending;
        pending = 0;
    } else {
        r = func_8008B858(gp1, &g33_5[ch], ch);
    }
    switch (r) {
    case 0:
        if (func_80071408(ch) == 0) {
            D_801887D0.st[ch] = 3;
            if (func_80070F50(62, ch, 82, 54, 0, 0, 0) == 0) {
                done = 0;
                break;
            }
            goto fail_msg;
        } else {
            if (D_801887D0.st[ch] != 0 && D_801887D0.st[ch] != 4) {
                func_80071360(ch);
            }
            do {
                D_801887D0.f164 = 1;
                D_801887D0.st[ch] = k31_4;
            } while (0);
        }
        break;
    case 1:
        D_801887D0.st[ch] = 1;
        if (func_80070F50(74, ch, 82, 49, 0, 0, 0) != 0) {
            break;
        }
    again:
        done = 0;
        break;
    case 2:
        D_801887D0.st[ch] = 6;
        goto again;
    default:
        D_801887D0.st[ch] = 3;
        func_80070F50(60, ch, 0, 0, 0, 0, 0);
        done = 0;
        break;
    case 11:
        D_801887D0.st[ch] = 3;
        func_80070F50(61, ch, 0, 0, 0, 0, 0);
        done = 0;
        break;
    case 10:
        if (func_8008CCE8(gp1, pd, ch) == 0) {
            if (mode == k31_4 && func_80070F50(61, ch, 82, 49, 0, 0, 0) == 0) {
                goto again;
            }
            D_801887D0.st[ch] = 5;
            return;
        }
        D_801887D0.st[ch] = 3;
        if (D_80188940 != 0) {
            if (func_80070F50(64, ch, 83, 54, 0, 0, 0) != 0) {
                goto fail_msg;
            }
            pending = func_8008C528(pd);
            goto again;
        } else {
            s32 v_b;
            v_b = func_80070F50(63, ch, 82, 80, 54, 0, 0);
            if (v_b == 0) {
                goto again;
            }
            if (v_b != 1) {
                goto fail_msg;
            }
            pending = func_8008C528(pd);
            D_80188940 = v_b;
            goto again;
        }
    fail_msg:
        if (mode != k31_4) {
            func_80070F50(86, ch, 0, 0, 0, 0, 0);
        }
        break;
    }
    if (done != 0) {
        break;
    }
    for (done = 3; done >= 0; done--) {
        D_80092CD0[done] = 0;
    }
    } while (1);
}
