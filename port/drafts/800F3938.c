/* CC_FLAGS: -fno-cse-skip-blocks */
typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct { u8 pad[476]; s32 f1DC; } FX;
typedef struct {
    u8 pad0[16];
    Vec3f pos;
    u8 pad1C[648];
    s32 f2A4;
    s32 f2A8;
    s32 f2AC;
    s32 f2B0[7];
    u8 pad2CC[4];
    s32 f2D0;
    u8 pad2D4[12];
    s32 f2E0;
    s32 f2E4;
    s16 f2E8[6];
    u8 pad2F4[64];
    Vec3f f334;
    u8 pad340[112];
    TP trk;
    u8 pad438[8];
    s32 f440;
    u8 pad444[12];
    s32 f450;
    s32 f454;
    s32 f458;
    s32 f45C;
    u8 pad460[256];
    s32 f560;
    u8 pad564[4];
    FX *P32 f568;
    u8 pad56C[28];
    s32 f588;
    u8 pad58C[16];
    s32 f59C;
    s32 f5A0;
    s32 f5A4;
    u8 pad5A8[192];
} PL;
typedef struct { s32 pl, t; } FN;
extern PL D_80170880[];
extern FN D_80173D10[];
extern s32 D_8017CA40, D_80091E58, D_8017C958, D_80184580, D_801786C8, D_80091E74, D_80173C28;
extern s32 *P32 D_80093350;
extern s32 D_80091E68, D_80170874, D_80091E7C;
s32 func_800F3840(TP *t, Vec3f *p, Vec3f *q, Vec3f *v);
void func_8005CFE0(s32 a0, s32 a1);
void func_8012A290(PL *, f32, PC_DECL_AS(s32, f32), s32);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_801114B0(PL *p, s32 v);

#define LAP(a) (*N64_HI16(&(a)->trk.f80))

void func_800F3938(PL * P32 a, s32 arg1) {
    s32 tm, v, nw, d, pidx, n, i, j, k, t, best, el, rem;
    s32 n_c70;
    s32 n_c70_c73;
    s32 best_137;
    s32 best_191;
    PL *r;

    d = a->trk.f80 & 0xFFFF0000;
    pidx = a->f560;
    func_800F3840(&a->trk, &a->pos, PC_ADDR(arg1), &a->f334);
    v = a->trk.f80;
    nw = v & 0xFFFF0000;
    d -= nw;
    if (D_8017CA40 < (v >> 16)) {
        D_8017CA40 = v >> 16;
    }
    if (D_80091E58 < LAP(a) && a->f450 == 0 && D_8017C958 == 0 && D_80184580 != 1 && D_80184580 != 2 && D_80184580 != 4) {
        n = D_801786C8;
        D_80173D10[n].pl = pidx;
        n_c70 = n;
        D_80173D10[n_c70].t = D_80091E74 - 660;
        D_801786C8 = ++n_c70;
        n_c70_c73 = n_c70;
        a->f458 = 0;
        for (best = 0; best < n_c70_c73; best++) {
            if (D_80170880[D_80173D10[best].pl].f588 != 5) {
                a->f458++;
            }
        }
        if (a->f458 == 1) {
            func_8005CFE0(110, a->f560);
        } else if (a->f458 == 2) {
            func_8005CFE0(111, a->f560);
        } else if (a->f458 == 3) {
            func_8005CFE0(112, a->f560);
        }
        a->f450 = 1;
        a->f454 = D_80091E74;
        a->f45C = D_80091E74 - a->f2A4;
        if (a->f458 < 4 && pidx < D_80173C28) {
            a->f5A4 = 600;
            func_8012A290(a, 1.0f, PC_ARG_AS(s32, f32, 0), 6);
            if (a->f568 != 0) {
                a->f568->f1DC = 4;
            }
        } else if (a->f568 != 0) {
            a->f568->f1DC = 0;
        }
    }
    if (d > 0) {
        a->f2A8--;
        return;
    }
    if (d < 0) {
        if (++a->f2A8 == 1) {
            if (a->f2A4 != -1) {
                if (!(D_80091E58 + 1 < LAP(a)) || D_80184580 == 1) {
                    do {
                        a->f5A0 = 120;
                        t = D_80091E74 - a->f2A4;
                    } while (0);
                    a->f2AC = t;
                    if (D_80184580 == 1) {
                        if (a->f2B0[0] < 0 || t < a->f2B0[0]) {
                            a->f2B0[0] = t;
                            if (t < *D_80093350) {
                                a->f59C = 60;
                                func_8005CFE0(114, a->f560);
                            }
                        }
                        if (a->f2E0 <= 0) {
                            a->f2E0 = 1;
                            a->f2E4 = 1;
                            a->f2E8[0] = -1;
                        }
                    } else {
                        a->f2B0[LAP(a) - 2] = t;
                    }
                    if (a->f568 != 0) {
                        func_8005CCE0(21, 1.0f, 0xD6D8, 64, 0);
                    }
                    if (LAP(a) == 2 && a->f440 >= 6) {
                        a->f2D0 |= 0x20;
                    } else if (LAP(a) == 3 && a->f440 >= 6) {
                        a->f2D0 |= 0x40;
                    }
                    if (D_80184580 - 6U < 3) {
                        k = LAP(a) - 2;
                        if (a->f2B0[k] < *D_80093350) {
                            best_137 = 1;
                            for (i = 0; i < D_80173C28; i++) {
                                r = &D_80170880[i];
                                for (j = 0; j < 3; j++) {
                                    if (D_80170880[i].f2B0[j] == -1) {
                                        continue;
                                    }
                                    if (a->f2B0[k] < D_80170880[i].f2B0[j]) {
                                        continue;
                                    }
                                    if (r != a) {
                                        best_137 = 0;
                                        break;
                                    }
                                    if (k == j) {
                                        continue;
                                    }
                                    best_137 = 0;
                                    break;
                                }
                            }
                            if (best_137) {
                                a->f59C = 60;
                            }
                        }
                    }
                }
            }
            if (a->f2A4 == -1 && D_80184580 == 1 && D_80091E68 == 11) {
                func_801114B0(a, 26);
            }
            a->f2A8 = 0;
            a->f2A4 = D_80091E74;
            if (D_80184580 == 1) {
                D_80170874 = 0;
            }
        } else if (D_80184580 == 1) {
            a->f2A8 = 0;
            D_80170874 = 0;
            a->f2A4 = D_80091E74;
            if (a->f2E0 <= 0) {
                a->f2E0 = D_80184580;
                a->f2E4 = D_80184580;
                a->f2E8[0] = -1;
            }
            func_8005CCE0(21, 1.0f, 0xD6D8, 64, 0);
        }
        return;
    }
    if (D_80184580 == 1) {
        for (tm = D_80091E7C + 1; tm <= D_80091E74; tm++) {
            el = 0;
            if (a->f2A4 >= 0) {
                el = tm - a->f2A4;
            }
            best_191 = *D_80093350;
            if (a->f2B0[0] > 0 && a->f2B0[0] < best_191) {
                best_191 = a->f2B0[0];
            }
            rem = best_191 - el;
            if (rem == 0) {
                func_8005CCE0(9, 1.0f, 0x10000, 64, 0);
            } else {
                for (d = 1; d < 24; d++) {
                    if (rem == d * d) {
                        func_8005CCE0(21, 0.8f, 50000, 64, 0);
                        break;
                    }
                }
            }
        }
    }
}