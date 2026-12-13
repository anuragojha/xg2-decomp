/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { u8 a[8]; u8 l[7][16]; } L7;
typedef struct { L7 lt[2]; s32 pad[6]; } LB;
typedef struct { u8 pad[0x560]; s32 f560; } PS;
typedef struct { f32 x, y, z, ex, ey, ez; u8 pad18[0xB0 - 0x18]; s32 fB0; u8 padB4[0xD0 - 0xB4]; PS *P32 fD0; u8 padD4[0x1DC - 0xD4]; s32 f1DC; } PL;
typedef struct { s32 f0; } FC;
typedef struct { u8 pad[0xC]; FC *P32 fC; u8 pad10[0x668 - 0x10]; } PR;
typedef struct { u8 pad[0x1718]; s32 f1718[4]; } GS;
typedef struct { u8 pad[8]; u8 r, g, b, pB; f32 x, y, z; u8 pad18[0x34 - 0x18]; } LP;
extern s32 D_80184580, D_80091968, D_8016BE30, D_80091E74, D_80091E70, D_8017C118;
extern V3 D_8016B6F0, D_8016B700, D_8016B720;
extern V3 D_8016B7D0[];
extern s32 D_8016B7C0[];
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern u32 D_80093B08, D_8016B830;
extern u32 *P32 D_8016B834;
extern u8 *P32 D_8016B838;
extern u8 *P32 D_8017C7F0;
extern f32 D_80174728;
extern GS D_80182EA8;
extern PR D_80170880[];
extern LP D_8016B850[];
extern u8 D_80093A98[], D_8015BC00[], D_8015BBB0[];
void func_8004E594(LB *);
void func_800EE224(L7 *, f32, f32, f32);
void func_80056850(MT *, f32);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80057884(MT *, void *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
s16 func_80058940(s32);

#define G(p, a, b) { Gfx *_g = (p)++; _g->w0 = (a); _g->w1 = (b); }

void func_8013595C(PL * P32 p) {
    MT m0;
    MT m1;
    MT m2;
    u32 mtx[4];
    f32 pos[3];
    s32 n;
    s32 i, k, al;
    s32 lim;
    f32 dx, dy, dz, t, a, f;
    LB *lb;
    LP *lp;

    if (D_80184580 != 2) {
        n = D_80091968;
    } else {
        n = 1;
    }
    if (p->fD0 == 0 || D_8016BE30 == 0) {
        return;
    }
    dx = p->x - D_8016B6F0.x;
    dy = p->y - D_8016B6F0.y;
    dz = p->z - D_8016B6F0.z;
#ifdef TARGET_PC
    t = p->fB0 + 500;  /* (C fixes no order for (t = ..) * t; the N64 sets t, then squares it. tools/evalorder.py) */
    if (dx * dx + dy * dy + dz * dz > t * t) {
#else
    if (dx * dx + dy * dy + dz * dz > (t = p->fB0 + 500) * t) {
#endif
        return;
    }
    G(D_80173CC0, 0xDE000000, D_80093B08);
    G(D_80173CC0, 0xD9FFFFFF, 0x20000);
    if (D_80091E74 < 660) {
        if (D_80091E74 > 480) {
            t = (D_80091E74 - 480) * 1.7777778f;
        } else {
            t = 0.0f;
        }
        dx = D_8016B6F0.x - D_8016B700.x * 64.0f + D_8016B720.x * t;
        dy = D_8016B6F0.y - D_8016B700.y * 64.0f + D_8016B720.y * t;
        dz = D_8016B6F0.z - D_8016B700.z * 64.0f + D_8016B720.z * t;
        lb = (LB *)D_80178690;
        D_80178690 = (Gfx *)(lb + 1);
        func_8004E594(lb);
        func_800EE224(lb->lt, dx, dy, dz);
        {
            L7 *l = &lb->lt[D_80091E70];
            l->a[0] = l->a[4] = l->a[1] = l->a[5] = l->a[2] = l->a[6] = D_80174728 * 192.0f;
        }
        G(D_80173CC0, 0xDB020000, 168);
        G(D_80173CC0, 0xDC08060A, (u32)lb->lt[D_80091E70].l[0]);
        G(D_80173CC0, 0xDC08090A, (u32)lb->lt[D_80091E70].l[1]);
        G(D_80173CC0, 0xDC080C0A, (u32)lb->lt[D_80091E70].l[2]);
        G(D_80173CC0, 0xDC080F0A, (u32)lb->lt[D_80091E70].l[3]);
        G(D_80173CC0, 0xDC08120A, (u32)lb->lt[D_80091E70].l[4]);
        G(D_80173CC0, 0xDC08150A, (u32)lb->lt[D_80091E70].l[5]);
        G(D_80173CC0, 0xDC08180A, (u32)lb->lt[D_80091E70].l[6]);
        G(D_80173CC0, 0xDC081B0A, (u32)lb->lt[D_80091E70].a);
        func_80058294(&m0, D_8016B700.x, D_8016B700.y, D_8016B700.z, D_8016B720.x, D_8016B720.y, D_8016B720.z);
        func_80056ADC(&m0, &m1, dx - p->x, dy - p->y, dz - p->z);
        func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
        G(D_80173CC0, 0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64));
        G(D_80173CC0, 0xDE000000, D_8016B830);
        G(D_80173CC0, 0xE7000000, 0);

        dx = D_8016B6F0.x - D_8016B700.x * 5200.0f + D_8016B720.x * (t - 128.0f);
        dy = D_8016B6F0.y - D_8016B700.y * 5200.0f + D_8016B720.y * (t - 128.0f);
        dz = D_8016B6F0.z - D_8016B700.z * 5200.0f + D_8016B720.z * (t - 128.0f);
        lb = (LB *)D_80178690;
        D_80178690 = (Gfx *)(lb + 1);
        func_8004E594(lb);
        func_800EE224(lb->lt, dx, dy, dz);
        {
            L7 *l = &lb->lt[D_80091E70];
            l->a[0] = l->a[4] = l->a[1] = l->a[5] = l->a[2] = l->a[6] = D_80174728 * 192.0f;
        }
        G(D_80173CC0, 0xDB020000, 168);
        G(D_80173CC0, 0xDC08060A, (u32)lb->lt[D_80091E70].l[0]);
        G(D_80173CC0, 0xDC08090A, (u32)lb->lt[D_80091E70].l[1]);
        G(D_80173CC0, 0xDC080C0A, (u32)lb->lt[D_80091E70].l[2]);
        G(D_80173CC0, 0xDC080F0A, (u32)lb->lt[D_80091E70].l[3]);
        G(D_80173CC0, 0xDC08120A, (u32)lb->lt[D_80091E70].l[4]);
        G(D_80173CC0, 0xDC08150A, (u32)lb->lt[D_80091E70].l[5]);
        G(D_80173CC0, 0xDC08180A, (u32)lb->lt[D_80091E70].l[6]);
        G(D_80173CC0, 0xDC081B0A, (u32)lb->lt[D_80091E70].a);
        func_80058294(&m0, -D_8016B700.x, -D_8016B700.y, -D_8016B700.z, D_8016B720.x, D_8016B720.y, D_8016B720.z);
        func_80056ADC(&m0, &m1, dx - p->x, dy - p->y, dz - p->z);
        func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
        G(D_80173CC0, 0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64));
        G(D_80173CC0, 0xDE000000, D_8016B830);
        G(D_80173CC0, 0xE7000000, 0);
    }
    G(D_80173CC0, 0xD7000002, 0x80008000);
    G(D_80173CC0, 0xDB060018, (u32)D_80178690);
    G(D_80178690, 0xE7000000, 0);
    G(D_80178690, 0xFC167E0A, 0x23FD7CF8);
    al = 0;
    if (D_80091E74 < 480) {
        i = 0;
        al = func_80058940(24);
        t = 0.0f;
        if (D_80091E74 > 420) {
            if (al < ((D_80091E74 - 420) << 6) / 60) {
                al = ((D_80091E74 - 420) << 6) / 60;
            }

        }
    } else if (D_80091E74 < 540) {
        t = (D_80091E74 - 480) * 0.016666668f;
        i = 0;
        if (t < 0.0625f) {
            al = 64;
        }
    } else if (D_80091E74 < 600) {
        i = 1;
        t = (D_80091E74 - 540) * 0.016666668f;
    } else if (D_80091E74 < 660) {
        i = 2;
        t = (D_80091E74 - 600) * 0.016666668f;
    } else if (D_80091E74 < 780) {
        i = 3;
        t = (D_80091E74 - 660) * 0.008333334f;
    } else {
        i = 3;
        t = 0.0f;
    }
    if (t < 0.0625f) {
        t *= 16.0f;
        t = 1.0f - (1.0f - t) * (1.0f - t);
    } else {
        t = (1.0f - t) * 1.0666667f;
        t *= t;
    }
    a = t * 255.0f;
    { f32 m = al; if (!(a <= m)) m = a; al = m; }
    G(D_80178690, 0xFA000000, al & 0xFF);
    G(D_80178690, 0xFB000000, (u32)a & 0xFF);
    G(D_80178690, 0xFD500000, (u32)(D_8016B838 + (i << 10)));
    G(D_80178690, 0xF5500000, 0x07080200);
    G(D_80178690, 0xE6000000, 0);
    G(D_80178690, 0xF3000000, 0x071FF200);
    G(D_80178690, 0xE7000000, 0);
    G(D_80178690, 0xF5480800, 0x00080200);
    G(D_80178690, 0xF2000000, 0x0007C07C);
    G(D_80178690, 0xFD500000, (u32)(D_8016B838 + 0x1000));
    G(D_80178690, 0xF5500080, (func_80058940(5) & 0xF) | 0x07014050);
    G(D_80178690, 0xE6000000, 0);
    G(D_80178690, 0xF3000000, 0x071FF200);
    G(D_80178690, 0xE7000000, 0);
    G(D_80178690, 0xF5480880, (func_80058940(5) & 0xF) | 0x01014050);
    G(D_80178690, 0xF2000000, 0x0107C07C);
#ifdef TARGET_PC
    /* (two random numbers in one expression: C fixes no order; the N64 draws the left one first. tools/evalorder.py) */
    { u32 s = (func_80058940(256) & 0xFFF) << 12;
      G(D_80178690, 0xF2000000 | s | (func_80058940(256) & 0xFFF), 0x01000000); }
#else
    G(D_80178690, 0xF2000000 | ((func_80058940(256) & 0xFFF) << 12) | (func_80058940(256) & 0xFFF), 0x01000000);
#endif
    G(D_80178690, 0xFD100000, (u32)(D_8016B838 + 0x1400));
    G(D_80178690, 0xE8000000, 0);
    G(D_80178690, 0xF5000100, 0x07000000);
    G(D_80178690, 0xE6000000, 0);
    G(D_80178690, 0xF0000000, 0x073FC000);
    G(D_80178690, 0xE7000000, 0);
    G(D_80178690, 0xDF000000, 0);
    G(D_80173CC0, 0xDB06001C, (u32)D_80178690);
    G(D_80178690, 0xE7000000, 0);
    G(D_80178690, 0xFC127FFF, 0xFFFFF238);
    G(D_80178690, 0xDF000000, 0);
    for (i = 3; i >= 0; i--) {
        mtx[i] = 0;
    }
    for (i = 0; i < n; i++) {
        lb = (LB *)D_80178690;
        D_80178690 = (Gfx *)(lb + 1);
        func_8004E594(lb);
        func_800EE224(lb->lt, D_8016B7D0[i].x, D_8016B7D0[i].y, D_8016B7D0[i].z);
        {
            L7 *l = &lb->lt[D_80091E70];
            l->a[0] = l->a[4] = l->a[1] = l->a[5] = l->a[2] = l->a[6] = D_80174728 * 192.0f;
        }
        G(D_80173CC0, 0xDB020000, 168);
        G(D_80173CC0, 0xDC08060A, (u32)lb->lt[D_80091E70].l[0]);
        G(D_80173CC0, 0xDC08090A, (u32)lb->lt[D_80091E70].l[1]);
        G(D_80173CC0, 0xDC080C0A, (u32)lb->lt[D_80091E70].l[2]);
        G(D_80173CC0, 0xDC080F0A, (u32)lb->lt[D_80091E70].l[3]);
        G(D_80173CC0, 0xDC08120A, (u32)lb->lt[D_80091E70].l[4]);
        G(D_80173CC0, 0xDC08150A, (u32)lb->lt[D_80091E70].l[5]);
        G(D_80173CC0, 0xDC08180A, (u32)lb->lt[D_80091E70].l[6]);
        G(D_80173CC0, 0xDC081B0A, (u32)lb->lt[D_80091E70].a);
        if (D_80091E74 < 660) {
            t = 0.0f;
        } else if (D_80091E74 < 780) {
            t = (D_80091E74 - 660) * 0.008333334f;
        } else {
            t = 1.0f;
        }
        if (t < 0.5f) {
            t = 2.0f * (t * t);
        } else {
            f = 1.0f - t;
            t = 1.0f - 2.0f * (f * f);
        }
        f = 1.0f - t;
        func_80056850(&m0, (f * f - 1.0f) * 80.0f);
        func_80056ADC(&m0, &m1, 10.522918f, 186.67252f, 0.097007997f);
        func_80058294(&m2, -D_8016B700.x, -D_8016B700.y, -D_8016B700.z, D_8016B720.x, D_8016B720.y, D_8016B720.z);
        func_80056EA8(&m1, &m2, &m0);
        if (D_80170880[D_80182EA8.f1718[i]].fC->f0 == 0 && (p->f1DC == 1 || (p->f1DC == 3 && D_8016B7C0[p->fD0->f560] == 1))) {
            func_80056ADC(&m0, &m1, D_8016B7D0[i].x + D_8016B720.x * 32.0f - p->x, D_8016B7D0[i].y + D_8016B720.y * 32.0f - p->y, D_8016B7D0[i].z + D_8016B720.z * 32.0f - p->z);
        } else {
            func_80056ADC(&m0, &m1, D_8016B7D0[i].x - p->x, D_8016B7D0[i].y - p->y, D_8016B7D0[i].z - p->z);
        }
        func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
        G(D_80173CC0, 0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64));
        G(D_80173CC0, 0xDE000000, D_8016B834[0]);
        G(D_80173CC0, 0xE7000000, 0);
        if (D_80170880[D_80182EA8.f1718[i]].fC->f0 != 0) {
            for (k = 0, lim = 660; k < 2; k++) {
                if (mtx[k] == 0) {
                    if (D_80091E74 <= lim) {
                        t = 0.0f;
                    } else if (D_80091E74 >= 720) {
                        t = 1.0f;
                    } else {
                        t = (D_80091E74 - 660) * 0.016666668f;
                    }
                    func_80056980(&m0, -t * 67.0f);
                    if (k == 0) {
                        func_80056E5C(&m1, -1.0f, 1.0f, 1.0f);
                        func_80056EA8(&m0, &m1, &m0);
                        G(D_80173CC0, 0xD9FFFBFF, 0);
                        G(D_80173CC0, 0xD9FFFFFF, 0x200);
                    } else {
                        G(D_80173CC0, 0xD9FFFDFF, 0);
                        G(D_80173CC0, 0xD9FFFFFF, 0x400);
                    }
                    switch (k) {
                    case 0:
                        func_80056ADC(&m0, &m1, 1.907443f, -181.46284f, -1.91187f);
                        break;
                    case 1:
                        func_80056ADC(&m0, &m1, -23.92655f, -181.14732f, -2.664359f);
                        break;
                    }
                    func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
                    mtx[k] = (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64);
                }
                G(D_80173CC0, 0xDA380000, mtx[k]);
                G(D_80173CC0, 0xDE000000, D_8016B834[1]);
                G(D_80173CC0, 0xE7000000, 0);
                G(D_80173CC0, 0xD8380002, 0x40);
            }
        }
    }
    if (D_80091E74 < 660) {
        G(D_80173CC0, 0xDE000000, (u32)D_80093A98);
        G(D_80173CC0, 0xDE000000, (u32)D_8015BC00);
        for (i = 0; i < 8; i++) {
            s32 cr, cg, cb;
            s32 mx;
            pos[0] = D_8016B850[i].x;
            pos[1] = D_8016B850[i].y;
            pos[2] = D_8016B850[i].z;
            cr = D_8016B850[i].r;
            cg = D_8016B850[i].g;
            cb = D_8016B850[i].b;
            mx = cr;
            if (mx < cg) {
                mx = cg;
            }
            if (mx < cb) {
                mx = cb;
            }
            al = mx * 3 / 4;
            if (cg < cr && cb < cr) {
                cr = 255;
                cg = cb = 0;
            } else {
                cb = 255;
                cr = cg = 0;
            }
            t = (i < 6) ? 12.0f : 8.0f;
            func_80056E5C(&m0, t, t, t);
            func_80058294(&m1, p->x - p->ex, p->y - p->ey, p->z - p->ez, pos[0] - p->x, pos[1] - p->y, pos[2] - p->z);
            func_80056EA8(&m0, &m1, &m2);
            func_80056ADC(&m2, &m1, pos[0] - p->x, pos[1] - p->y, pos[2] - p->z);
            func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
            G(D_80173CC0, 0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64));
            G(D_80173CC0, 0xFA000000, (cr << 24) | (cg << 16) | (cb << 8) | (al & 0xFF));
            G(D_80173CC0, 0xFB000000, ((((u32)cr >> 1) | 0x80) << 24) | ((((u32)cg >> 1) | 0x80) << 16) | ((((u32)cb >> 1) | 0x80) << 8) | (al & 0xFF));
            G(D_80173CC0, 0xDE000000, (u32)D_8015BBB0);
            G(D_80173CC0, 0xE7000000, 0);
        }
    }
}
