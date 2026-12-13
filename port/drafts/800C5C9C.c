/* CC_FLAGS: -fforce-addr */
typedef struct MN { s32 (*P32 fn)(s32, struct MN *, s32, s32, s32); u8 pad4[0xC]; s32 f10; s32 f14[4]; } MN;
typedef struct { f32 a0, a1, a2; f32 s0, s1, s2; f32 f18; f32 b0, b1, b2; f32 t0, t1, t2; } ST;
typedef struct { s32 a; f32 b, c; } SM;
typedef struct { u8 pad[0xC]; s32 fC; s32 f10; s32 f14; u8 pad18[0xC]; } PAD;
extern s32 D_800E1F70, D_800E1F74, D_800E1F6C, D_800E4898, D_800E4990, D_800E4988, D_800E498C;
extern u32 D_800E4A9C, D_800E1F80, D_800E1F84;
extern s32 D_800E1F88;
extern s32 D_800E4858[8], D_800E4878[8];
extern MN *P32 D_800E1F68;
extern MN D_800E3E00;
extern s32 D_800E4AA0[4], D_800E4AB0[4];
extern ST D_800E48A8[4];
extern f32 D_800E1F78, D_800E1F7C;
extern s32 D_800E6DF0;
extern s32 D_80092CC8, D_80092B60, D_80092B64, D_80184580, D_80091E54;
extern s32 D_800E4C78, D_800E4C7C;
extern SM D_800E4998;
extern s32 D_800E3684;
extern s32 D_800E1F30;
void func_800C50F4(s32, s32);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
f32 func_800C541C(f32 x, s32 m);
void func_800C549C(f32 *spd, f32 *ang, f32 target, s32 dir);
void func_800C5700(s32 *a0, f32 *cur, f32 target, s32 wrap);
s32 func_800C5798(f32 *, f32 *, f32, s32);
void func_800C5834(ST *);
void func_800C5AA0(s32);
void func_800D8100(s32 a, s32 b);
void func_800D835C(s32 *, void *, s32);
s32 func_80062278(void);
s32 func_80062240(void);
void func_80061FB4(s32, s32, s32);
void func_800620CC(s32 a0);
void func_80062F1C(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_80062D98(s32, s32);
void func_800D41A0(void);
void func_800C1594(void);
f32 fabsf(f32);
void func_800C5C9C(PAD *pads, s32 sel);

void func_800C5C9C(PAD * P32 pads, s32 sel) {
    s32 cnt[3];
    s32 i, j, k, n, multi, ret, first;
    f32 f, t;
    ST *st;

    PAD * pd;
    f32 q_332;
    s32 d;
    first = 1;
    if (D_800E1F74 != 0) {
        sel = 0;
    }
    for (i = 0; i < D_800E1F70; i++) {
        if (D_800E4878[i] >= 6) {
            func_800C50F4((s32)pads, D_800E4858[i]);
            D_800E1F70--;
            for (j = i; j < D_800E1F70; j++) {
                D_800E4858[j] = D_800E4858[j + 1];
                D_800E4878[j] = D_800E4878[j + 1];
            }
            i--;
        }
    }
    if (D_800E1F6C != 0) {
        if (D_800E4A9C != 1 && D_800E4A9C != 2) {
            D_800E1F80 = D_800E1F84++;
            D_800E1F88 = D_800E4898 != 0;
            if (D_800E1F84 >= 4) {
                D_800E1F84 = 0;
            }
        }
        D_800E4A9C = 2;
    }
    if (PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 25, 0, -1) != 0) {
        sel = 0;
    }
    multi = PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 22, 0, -1);
    k = 0;
    if (multi != 0) {
        goto check;
    }
top:
    if (k > 0) {
        goto end;
    }
mid:
    if (multi == 0) {
        goto body;
    }
check:
    if (PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 22, 0, k) == 0) {
        goto next;
    }
    do {
    if (sel != 0) {
        D_80092CC8 = k;
    }
body:
        switch (D_800E4A9C) {
        case 1:
            if (first != 0) {
                f = D_800E1F78 + 0.025f;
                D_800E1F78 = f;
                if (1.0f <= f) {
                    D_800E1F78 = 1.0f;
                    D_800E4A9C = 0;
                    D_800E4990 = 0;
                }
            }
        case 0:
            if (sel != 0) {
                if (PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 12, 0, k) == 0) {
                    pd = &pads[D_80092CC8];
                    if (pd->f14 & 0x50500) {
                        if (D_800E1F68->f10 >= 11) {
                            n = D_800E1F68->f10 * 2 / 3;
                        } else {
                            n = D_800E1F68->f10 / 2;
                        }
                        j = 0;
                        i = D_800E1F68->f14[k];
                        do {
                            i++;
                            j++;
                            if (i >= D_800E1F68->f10) {
                                i = 0;
                            }
                            if (n < j) {
                                goto done;
                            }
                        } while (PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 24, i, k) != 0);
                        D_800E1F68->f14[k] = i;
                        if (PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 29, 0, k) == 0) {
                            func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
                        }
                        D_800E4AB0[k] = 1;
                        {
                            s32 o = 360 / D_800E1F68->f10 / 2 - 60;
                            f = func_800C541C(D_800E1F68->f14[k] * 360 / D_800E1F68->f10 - o, 360);
                        }
                        t = D_800E48A8[k].f18;
                        while (f < t) {
                            f += 360.0f;
                        }
                        D_800E48A8[k].f18 = f;
                    } else if (pd->f14 & 0xA0A00) {
                        if (D_800E1F68->f10 >= 11) {
                            n = D_800E1F68->f10 * 2 / 3;
                        } else {
                            n = D_800E1F68->f10 / 2;
                        }
                        j = 0;
                        i = D_800E1F68->f14[k];
                        do {
                            i--;
                            j++;
                            if (i < 0) {
                                i = D_800E1F68->f10 - 1;
                            }
                            if (n < j) {
                                goto done;
                            }
                        } while (PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 24, i, k) != 0);
                        D_800E1F68->f14[k] = i;
                        if (PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 29, 0, k) == 0) {
                            func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
                        }
                        D_800E4AB0[k] = -1;
                        {
                            s32 o = 360 / D_800E1F68->f10 / 2 - 60;
                            f = func_800C541C(D_800E1F68->f14[k] * 360 / D_800E1F68->f10 - o, 360);
                        }
                        t = D_800E48A8[k].f18;
                        while (t < f) {
                            f -= 360.0f;
                        }
                        D_800E48A8[k].f18 = f;
                    } else if (pd->f10 & 0x9000) {
                        if (D_800E4A9C == 0) {
                            PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 13, 0, k);
                        }
                    } else if (pd->f10 & 0x6000) {
                        if (D_800E4A9C == 0) {
                            PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 14, 0, k);
                        }
                    } else if (D_800E4988 >= 3601 && D_800E4A9C == 0) {
                        s32 ret_b;
                        ret_b = PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 20, 0, k);
                        if (ret_b >= 0) {
                            func_800D8100(&D_800E3684, func_800C5C9C);
                            switch (ret_b) {
                            case 1:
                                D_800E4A9C = 5;
                                break;
                            case 2:
                                D_800E4A9C = 6;
                                break;
                            default:
                                D_800E4A9C = 3;
                                break;
                            }
                        }
                    }
                }
            done:
                if (D_800E1F74 != 0 || func_80062278() != (s32)&D_800E1F30 || D_800E1F6C != 0) {
                    sel = 0;
                }
            }
            if (PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 16, (s32)&D_800E48A8[k], k) == 0) {
                func_800C549C(&D_800E48A8[k].s0, &D_800E48A8[k].a0, 0.0f, 1);
                func_800C549C(&D_800E48A8[k].s1, &D_800E48A8[k].a1, 0.0f, 1);
                func_800C5834(&D_800E48A8[k]);
                if (D_800E1F68->f14[k] == D_800E4AA0[k]) {
                    func_800C549C(&D_800E48A8[k].t0, &D_800E48A8[k].b0, 0.0f, 0);
                    func_800C549C(&D_800E48A8[k].t1, &D_800E48A8[k].b1, 0.0f, 0);
                    func_800C549C(&D_800E48A8[k].t2, &D_800E48A8[k].b2, 0.0f, 0);
                } else {
                    func_800C5700(&D_800E48A8[k].t0, &D_800E48A8[k].b0, 0.0f, 1);
                    if (func_800C5798(&D_800E48A8[k].t1, &D_800E48A8[k].b1, (D_800E4AB0[k] > 0) ? 270.0f : 90.0f, -D_800E4AB0[k]) != 0) {
                        if (D_800E48A8[k].b1 < 180.0f) {
                            D_800E48A8[k].b1 += 180.0f;
                        } else {
                            D_800E48A8[k].b1 -= 180.0f;
                        }
                        D_800E4AA0[k] = D_800E1F68->f14[k];
                    }
                    do {
                        func_800C5700(&D_800E48A8[k].t2, &D_800E48A8[k].b2, 0.0f, 1);
                    } while (0);
                }
            }
            break;
        case 2:
            if (first != 0) {
                D_800E1F78 -= 0.025f;
                do {
                    if (D_800E1F78 <= 0.0f) {
                        func_800C5AA0((s32)pads);
                    }
                } while (0);
            }
            func_800C5700(&D_800E48A8[k].s0, &D_800E48A8[k].a0, 0.0f, 1);
            func_800C5700(&D_800E48A8[k].s1, &D_800E48A8[k].a1, 0.0f, 1);
            func_800C5834(&D_800E48A8[k]);
            func_800C5700(&D_800E48A8[k].t0, &D_800E48A8[k].b0, 0.0f, 1);
            func_800C5700(&D_800E48A8[k].t1, &D_800E48A8[k].b1, 0.0f, 1);
            func_800C5700(&D_800E48A8[k].t2, &D_800E48A8[k].b2, 0.0f, 1);
            break;
        case 5:
            D_800E48A8[k].a0 = func_800C541C(D_800E48A8[k].a0 + 0.7f, 360);
            (&D_800E48A8[k])->a1 = func_800C541C((&D_800E48A8[k])->a1 + 0.6f, 360);
            (&D_800E48A8[k])->a2 = func_800C541C((&D_800E48A8[k])->a2 + 0.5f, 360);
            if (sel != 0 && pads[D_80092CC8].f10 != 0) {
                D_800E4988 = 0;
                D_800E4A9C = 0;
                func_800D835C(&D_800E3684, func_800C5C9C, 0);
            }
            break;
        case 4:
            D_800E48A8[k].a0 = func_800C541C(D_800E48A8[k].a0 + 0.7f, 360);
            (&D_800E48A8[k])->a1 = func_800C541C((&D_800E48A8[k])->a1 + 0.6f, 360);
            (&D_800E48A8[k])->a2 = func_800C541C((&D_800E48A8[k])->a2 + 0.5f, 360);
        case 3:
        case 6:
            st = &D_800E48A8[k];
            st->b0 = func_800C541C(st->b0 + 1.2f, 360);
            st->b1 = func_800C541C(st->b1 + 1.0f, 360);
            st->b2 = func_800C541C(st->b2 + 0.8f, 360);
            if (sel != 0 && pads[D_80092CC8].f10 != 0) {
                D_800E4988 = 0;
                D_800E4A9C = 0;
                func_800D835C(&D_800E3684, func_800C5C9C, 0);
            } else if (D_800E4A9C == 3 && D_800E4988 >= 5401) {
                D_800E4A9C = 4;
            }
            break;
        }
        if (pads[D_80092CC8].fC != 0) {
            D_800E4988 = 0;
        }
        while (D_800E48A8[k].f18 < 0.0f) {
            D_800E48A8[k].f18 += 360.0f;
            D_800E48A8[k].a2 += 360.0f;
        }
        while (360.0f <= D_800E48A8[k].f18) {
            D_800E48A8[k].f18 -= 360.0f;
            D_800E48A8[k].a2 -= 360.0f;
        }
    } while (0);
        first = 0;
next:
    k++;
    if (multi == 0) {
        goto top;
    }
    if (k < 4) {
        goto mid;
    }
end:
    if (D_800E4A9C == 2 && first != 0) {
        func_800C5AA0((s32)pads);
        D_800E4990 = 1;
    }
    if (D_800E1F74 != 0) {
        if (D_80092B60 != 0 && D_80184580 == 14) {
            D_800E1F7C = D_800E1F7C + 2.5f;
        } else {
            t = (288.0f - D_800E1F7C) * 0.03125f;
            f = 255.0f - D_800E1F7C;
            if (!(f <= t)) {
                f = t;
            }
            D_800E1F7C = D_800E1F7C + f;
        }
        if (255.0f <= D_800E1F7C) {
            D_800E1F7C = 255.0f;
            if (D_80092B60 != 0) {
                func_80061FB4(D_800E1F74, -2, 1);
                func_800620CC(func_80062240());
            } else {
                func_80062F1C(0, 64, 3, 4, 0xFFFFFF);
                func_80062D98(D_800E1F74, 0);
            }
            D_800E1F74 = 0;
        }
        D_80092B64 = 0;
    } else {
        f32 f_b;
        f32 t_b;
        t_b = D_800E1F7C * 0.05f + 0.1f;
        f_b = D_800E1F7C;
        if (!(f_b <= t_b)) {
            f_b = t_b;
        }
        D_800E1F7C = D_800E1F7C - f_b;
        if (D_800E1F7C <= 0.0f) {
            D_80092B64 = 0;
        }
    }
    {
        q_332 = 255.0f - D_800E1F7C;
        D_800E6DF0 = q_332 * q_332 * 0.003921569f;
    }
    if (D_800E1F68 == &D_800E3E00 || D_800E4C78 == D_800E1F68->f14[0]) {
        ret = D_800E1F68->f10 / 2 + 15;
        if (255 - D_800E4C7C < ret) {
            ret = 255 - D_800E4C7C;
        }
        D_800E4C7C += ret;
    } else {
        ret = D_800E1F68->f10 / 2 + 15;
        if (D_800E4C7C < ret) {
            ret = D_800E4C7C;
        }
        D_800E4C7C -= ret;
        if (D_800E4C7C <= 0) {
            D_800E4C78 = D_800E1F68->f14[0];
        }
    }
    D_80091E54 = 1;
    PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 2, sel != 0, 0);
    cnt[0] = 255;
    *(f32 *)&cnt[1] = 0.0f;
    *(f32 *)&cnt[2] = 1.0f;
    PC_FN(D_800E1F68->fn)((s32)pads, D_800E1F68, 18, (s32)cnt, 0);
    {
        if (D_800E4998.a > cnt[0]) {
            d = D_800E4998.a - cnt[0];
            if (d >= 6) D_800E4998.a -= 6; else D_800E4998.a -= d;
        } else {
            d = cnt[0] - D_800E4998.a;
            if (d >= 6) D_800E4998.a += 6; else D_800E4998.a += d;
        }
    }
    D_800E4998.b = D_800E4998.b * 0.925f + *(f32 *)&cnt[1] * 0.075f;
    if (fabsf(D_800E4998.b - *(f32 *)&cnt[1]) < 0.01f) {
        D_800E4998.b = *(f32 *)&cnt[1];
    }
    D_800E4998.c = D_800E4998.c * 0.925f + *(f32 *)&cnt[2] * 0.075f;
    if (fabsf(D_800E4998.c - *(f32 *)&cnt[2]) < 0.01f) {
        D_800E4998.c = *(f32 *)&cnt[2];
    }
    D_800E4988++;
    if (D_800E498C != 0) {
        func_800D41A0();
    }
    func_800C1594();
}
