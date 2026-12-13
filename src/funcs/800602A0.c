typedef struct { u8 pad[0xAFC]; s32 fAFC, fB00, fB04, fB08; u8 padB0C[0xBD0]; s32 f16DC, f16E0, f16E4, f16E8; } GS;
extern GS D_80182EA8;
extern s32 D_80092B5C, D_80093F08, D_80174C28, D_80173C38, D_80173C0C, D_80181E48, D_80181E4C;
extern s32 D_80091E54, D_80173D08, D_80092B80, D_80092B88;
extern u8 D_80173CB8[], D_8017C800[], D_801786C0[], D_80178450[], D_80173C20[], D_801786A0[], D_80173C40[], D_8017C108[];
s32 func_8007CD08(void *, void *, s32);
s32 func_8007CE48(void *, void *, s32);
void func_8005F6B8(void);
void func_8005F980(s32);
void func_8005CFB4(void);
void func_8005CF84(s32);
void func_8005CF9C(s32);
s32 func_800625C0(void);
void func_800B0F10(void);
void func_8005C8EC(s32, s32);
void func_8005C8B8(void);
void func_8005C8D4(s32);
void func_8005C88C(s32);
void func_800600D8(s32, s32);
void func_80072E00(s32);
#ifdef TARGET_PC
void xg2_rumble_frame(s32 stop);
void xg2_race_over(void);
#endif

void func_800602A0(void *P32 * P32 arg) {
    void *P32 msg;
    void *out;
    void *in;
    s32 state, t, n, k, v, r;
    f32 f;

    state = 0;
    t = state;
    n = state;
    out = arg[0];
    in = arg[1];
    for (;;) {
        func_8007CD08(in, &msg, 1);
        switch (*(s32 *)msg) {
        case 19:
            func_8005F6B8();
            if (state != 0) {
                state = 2;
            } else {
                func_8005F980(1);
                state = 4;
            }
            t = 0;
            func_8007CE48(out, D_80173CB8, 0);
            break;
        case 20:
            D_80092B5C++;
            switch (state) {
            case 2:
                t += 2184;
                if (t > 0xFFFF && D_80093F08 != 0) {
                    t = 0x10000;
                    state = 3;
                    n = 0;
                    func_8007CE48(out, D_8017C800, n);
                    D_80092B88 = 0;
                    func_8005CFB4();
                } else if (D_80174C28 == 0 && D_80173C38 == 0) {
                    func_8005CF84(D_80182EA8.fAFC * (f32)(0x10000 - t) * (1.0f / 65536));
                    func_8005CF9C(D_80182EA8.fB04 * (f32)(0x10000 - t) * (1.0f / 65536));
                }
                break;
            case 3:
                if (n >= 6) {
                    func_8005CFB4();
                    state = 4;
                    func_8005CF84(D_80182EA8.fAFC);
                    func_8005CF9C(D_80182EA8.fB04);
                    func_8005F980(0);
#ifdef TARGET_PC
                    xg2_race_over();  /* a race has faded out, the results or menus are next (port/src/testmode.cpp) */
#endif
                    if (D_80173C0C == 0) {
                        D_80093F08 = 0;
                    }
                }
                break;
            case 4:
                r = func_800625C0() == 0;
                if (D_80181E48 == 1) {
                    D_80091E54 = 0;
                }
                if (r) {
                    D_80181E48 = 2;
                    D_80181E4C = D_80173D08;
                    func_800B0F10();
                    func_8007CE48(out, D_80178450, 0);
                    state = 5;
                    if (D_80092B80 == 0) {
                        func_8005C8EC(240, 0);
                        func_8005C8B8();
                    }
                } else if (t > 0) {
                    t -= 9362;
                    if (t < 0) {
                        t = 0;
                    }
                }
                break;
            case 5:
            case 6:
                if (D_80181E48 == 3 && state == 6) {
                    func_8007CE48(out, D_80173C20, 0);
                    D_80181E48 = 0;
                    D_80091E54 = 1;
                    func_8005C8EC(0, 0);
                    func_8005C8D4(D_80182EA8.fB00);
                    state = 7;
                    t = 0x10000;
                    if (D_80182EA8.fB00 > 0) {
                        k = D_80182EA8.f16DC;
                        if (k >= 13) {
                            switch (k) {
                            case 13: func_8005C88C(2); break;
                            case 14: func_8005C88C(3); break;
                            case 15: func_8005C88C(4); break;
                            case 16: func_8005C88C(5); break;
                            case 17: func_8005C88C(6); break;
                            case 18: func_8005C88C(7); break;
                            }
                        } else if (D_80182EA8.f16E8 < 3) {
                            v = D_80182EA8.fB08;
                            if (v != 0) {
                                if (v < 0) {
                                    k = D_80173D08 % 12;
                                } else {
                                    k = v - 1;
                                }
                            }
                            switch (k) {
                            case 0: func_8005C88C(0); break;
                            case 1: func_8005C88C(1); break;
                            case 2: func_8005C88C(12); break;
                            case 3: func_8005C88C(13); break;
                            case 4: func_8005C88C(14); break;
                            case 5: func_8005C88C(15); break;
                            case 6: func_8005C88C(8); break;
                            case 7: func_8005C88C(9); break;
                            case 8: func_8005C88C(10); break;
                            case 9: func_8005C88C(11); break;
                            case 10: func_8005C88C(19); break;
                            case 11: func_8005C88C(20); break;
                            default: func_8005C88C(18); break;
                            }
                        } else {
                            func_8005C88C(18);
                        }
                    } else {
                        func_8005C8B8();
                    }
                }
                break;
            case 7:
                t -= 1092;
                if (t <= 0) {
                    t = 0;
                    state = 1;
                    func_8007CE48(out, D_801786A0, t);
                }
                break;
            }
            func_8007CE48(out, D_801786C0, 0);
            break;
        case 23:
            func_800600D8(state, t);
            n++;
            func_8007CE48(out, D_80173C40, 0);
            break;
        case 11:
            state = 6;
            break;
        case 27:
            func_80072E00(D_80173C0C != 0);
#ifdef TARGET_PC
            xg2_rumble_frame(D_80173C0C != 0);  /* rumble on PC pads, with the Controller Pak still in */
#endif
            func_8007CE48(out, D_8017C108, 0);
            break;
        }
    }
}
