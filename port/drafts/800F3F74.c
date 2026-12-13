/* CC_FLAGS: -fforce-addr */
typedef struct { s32 f0; u8 pad4[0x48]; f32 f4C; f32 f50; } CF;
typedef struct { f32 f0, f4, f8, fC, f10, f14; u8 pad18[0xC]; f32 f24, f28, f2C, f30; } PRM;
typedef struct { Vec3f n; Vec3f n2; s32 type; s32 flags; s32 f20; s32 f24; s32 f28; u8 pad2C[8]; u8 *P32 mdl; } HIT;
typedef struct { u8 pad[0x558]; s32 f558; } TR;
typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct { f32 m[16]; } MTX;
typedef struct { u16 btn; s8 x; s8 y; } CT;
typedef struct {
    Vec3f f0;
    CF *P32 fC;
    Vec3f f10;
    Vec3f f1C;
    Vec3f f28;
    Vec3f f34;
    Vec3f f40;
    u8 pad4C[0xB8 - 0x4C];
    Vec3f fB8;
    Vec3f fC4;
    Vec3f fD0;
    Vec3f fDC;
    Vec3f fE8;
    Vec3f fF4;
    Vec3f f100;
    f32 f10C;
    f32 f110;
    PRM *P32 f114;
    HIT bk;
    HIT fr;
    u8 pad188[0x298 - 0x188];
    Vec3f f298;
    u8 pad2A4[0x2D0 - 0x2A4];
    s32 f2D0;
    u8 pad2D4[0x2DC - 0x2D4];
    f32 f2DC;
    s32 f2E0;
    s32 f2E4;
    s16 f2E8[6];
    s32 f2F4;
    s32 f2F8;
    u8 pad2FC[0x30C - 0x2FC];
    f32 f30C;
    u8 pad310[0x324 - 0x310];
    s32 f324;
    u8 pad328[0x334 - 0x328];
    Vec3f f334;
    Vec3f f340;
    u8 pad34C[0x390 - 0x34C];
    TR *P32 f390;
    u8 pad394[0x398 - 0x394];
    Vec3f f398;
    Vec3f f3A4;
    TP trk;
    u8 pad438[0x450 - 0x438];
    s32 f450;
    u8 pad454[0x468 - 0x454];
    HIT sfr;
    HIT sbk;
    s32 f4D8;
    s32 f4DC;
    u8 pad4E0[0x4E4 - 0x4E0];
    s32 f4E4;
    s32 f4E8;
    u8 pad4EC[0x518 - 0x4EC];
    Vec3f f518;
    Vec3f f524;
    Vec3f f530;
    Vec3f f53C;
    u8 pad548[0x554 - 0x548];
    f32 f554;
    u8 pad558[0x560 - 0x558];
    s32 f560;
    s32 f564;
    s32 f568;
    s32 f56C;
    s32 f570;
    s32 f574;
    u8 pad578[0x57C - 0x578];
    f32 f57C;
    f32 f580;
    u8 pad584[0x588 - 0x584];
    s32 f588;
    u8 pad58C[0x598 - 0x58C];
    s32 f598;
    u8 pad59C[0x5A8 - 0x59C];
    s32 f5A8;
    u8 pad5AC[0x618 - 0x5AC];
    s32 f618;
    u8 pad61C[0x620 - 0x61C];
    Vec3f f620;
    Vec3f f62C;
    Vec3f f638;
    s32 f644;
    f32 f648;
    s32 f64C;
    s32 f650;
    u8 pad654[0x658 - 0x654];
    s32 f658;
    u8 pad65C[0x660 - 0x65C];
    s32 f660;
    u8 pad664[0x668 - 0x664];
} PR;
typedef struct { Vec3f f0; u8 padC[0x1FC - 0xC]; Vec3f f1FC; u8 pad208[0x228 - 0x208]; } CAM;
typedef struct { s32 f0, f4, f8; } DRV;
typedef struct { u8 pad[0x16F8]; DRV *P32 ptrs[8]; } GG;

extern PR D_80170880[];
extern CAM D_80090EA0[];
extern GG D_80182EA8;
extern s32 D_80092B88, D_8017C958, D_8017C950, D_80173BC8, D_80091E74, D_8017C888, D_80091968, D_80173C28;
extern s32 D_80183A14, D_80091E78, D_8014D6E4, D_801603F8, D_80092808;
extern f32 D_8014D6D4[], D_8014D694[], D_80183A1C;
extern u8 D_80092B38[];
float sqrtf(float);
void func_80056E5C(MTX *, f32, f32, f32);
void func_800576FC(f32 *m, f32 *v, f32 *o);
s16 func_80058940(s16);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);
void func_8005CE14(s32 a0);
void func_8005E004(u8 *a0, s32 a1);
void func_8005E04C(PR *, s32, f32, s32);
void func_800732D8(PR *, s32, s32);
f32 func_80079DB8(f32);
f32 func_8007B5A8(f32);
void func_800AEDFC(PR *);
void func_800F0134(Vec3f *, Vec3f *, Vec3f *);
void func_800F2958(PR *, CT *, s32, s32 *);
void func_800F2C30(s32, s32, Vec3f *);
void func_800F3050(PR *, Vec3f *);
void func_800F30A8(PR *);
void func_800F36D8(PR *, f32);
void func_800F3938(PR *, Vec3f *);
void func_800FD824(Vec3f *, Vec3f *, Vec3f *);
void func_800FDA98(Vec3f *, Vec3f *, s32, HIT *);
s32 func_800FDBFC(Vec3f *, Vec3f *, s32, HIT *);
void func_800FE714(PR *, Vec3f *, f32);
void func_80127154();
void func_801310A8(PR *);
void func_80131BF0(PR *);
void func_8013B354(u8 *, MTX *, MTX *, MTX *, s32);
void func_801415E0(CT *, s32, s32, s32, u16 *, s32);
void func_8014B768(CT *, s32, s32, s32, u16 *, s32);

#define MINF(a, b) ((a) <= (b) ? (a) : (b))
#define CLAMPI(x, lo, m) ((MINF(x, m) <= (lo)) ? (lo) : (s32)MINF(x, m))

void func_800F3F74(CT * P32 pad, s32 idx, s32 unused, s32 prev, s32 * P32 map, s32 ai, s32 n) {
    f32 k387_11;
    Vec3f a;
    Vec3f b;
    Vec3f c;
    Vec3f e;
    Vec3f t;
    Vec3f u;
    Vec3f w;
    Vec3f dp;
    Vec3f g1;
    Vec3f up;
    Vec3f gv;
    CT pc;
    Vec3f pad2;
    Vec3f fr0;
    Vec3f bk0;
    MTX m0;
    MTX m1;
    MTX m2;
    Vec3f v0;
    Vec3f v1;
    PR *p;
    PR *q;
    s32 i, press, snd, vol, fl;
    f32 bx, by, bz;
    f32 spd, sx, sy, thr, k, d, h, f, g, x, y, z, l, s, r, fa, fb;

    f32 q_469;
    f32 q_749;
    f32 q_892;
    f32 q_1152;
    if (D_80170880[idx].f64C == 1) {
        func_801415E0(pad, idx, unused, prev, map, ai);
        return;
    }
    if ((D_80092B88 & 0x400) && D_80170880[idx].fC->f0 != 0 && D_8017C958 == 0) {
        func_8014B768(pad, idx, unused, prev, map, ai);
        return;
    }
    pc.btn = map[4] | (pad->btn & (map[10] | (map[9] | (map[2] | map[3]))));
    pc.x = 0;
    pc.y = 0;
    p = &D_80170880[idx];
    if (ai == 0 && p->f568 == 0) {
        for (i = 0; i < D_8017C950; i++) {
            x = D_80090EA0[i].f0.x - p->f0.x;
            y = D_80090EA0[i].f0.y - p->f0.y;
            z = D_80090EA0[i].f0.z - p->f0.z;
            d = sqrtf(x * x + y * y + z * z);
            if (d < 800.0f) {
                Vec3f *vp = &D_80090EA0[i].f1FC;
                d = vp->x * x + vp->y * y + vp->z * z;
                if (d < 0.0f) {
                    break;
                }
            }
        }
        if (i == D_8017C950) {
            p->f650++;
            return;
        }
    }
    p->f650++;
    if (p->f588 == 4) {
        pad->x = pad->x / 2;
        pad->y = pad->y / 2;
        pad->btn = map[0] | map[1];
    }
    p->f618 = (pad->btn & map[0]) != 0;
    if (D_80173BC8 != 0) {
        if (pad->btn & map[0]) {
            f = 110.0f - p->f110;
            if (f < 0.0f) {
                f = 0.0f;
            }
            if (2.0f < f) {
                f = 2.0f;
            } else {
                f = f * 0.1f;
            }
            p->f110 = p->f110 + f * p->f650;
        } else {
            f = p->f110;
            if (f < 0.0f) {
                f = 0.0f;
            }
            if (1.0f < f) {
                f = 1.0f;
            } else {
                f = f * 0.1f;
            }
            p->f110 = p->f110 - f * p->f650;
        }
        if ((pad->btn & map[6]) && D_80091E74 < 420 && D_8017C888 == 0) {
            D_8017C888 = 4;
        }
        pad = &pc;
    } else {
        if (p->f564 == 0) {
            if (p->f588 == 1) {
                p->f110 = func_80058940(70) + 50;
            }
            if (p->f110 < 100.0f) {
                p->fB8.x = p->fF4.x * p->f110 * 0.33333334f;
                p->fB8.y = p->fF4.y * p->f110 * 0.33333334f;
                p->fB8.z = p->fF4.z * p->f110 * 0.33333334f;
                p->fC4.x = p->fF4.x * p->f110 * 0.33333334f;
                p->fC4.y = p->fF4.y * p->f110 * 0.33333334f;
                p->fC4.z = p->fF4.z * p->f110 * 0.33333334f;
            }
        }
        p->f564 = 1;
    }
    if (p->f450 != 0) {
        p->f5A8 = 1;
    }
    dp.x = -p->f10.x;
    dp.y = -p->f10.y;
    dp.z = -p->f10.z;
    p->f3A4 = p->f34;
    v0 = p->fB8;
    v1 = p->fC4;
    g1.x = -p->f298.x;
    g1.y = -p->f298.y;
    g1.z = -p->f298.z;
    gv.x = p->f298.x;
    gv.y = p->f298.y;
    gv.z = p->f298.z;
    t.x = p->f0.x;
    t.y = p->f0.y;
    t.z = p->f0.z;
    func_800F3938(p, &up);
    spd = sqrtf(p->fB8.x * p->fB8.x + p->fB8.y * p->fB8.y + p->fB8.z * p->fB8.z);
    l = sqrtf(up.x * up.x + up.y * up.y + up.z * up.z);
    up.x /= l;
    up.y /= l;
    up.z /= l;
    if (0.7f < l) {
        if (spd < 20.0f) {
            l = 0.7f;
        } else if (spd < 50.0f) {
            l = (l - 0.7f) * (spd - 20.0f) * 0.033333335f + 0.7f;
        }
    }
    p->f298.x = up.x * l;
    p->f298.y = up.y * l;
    p->f298.z = up.z * l;
    up.x = -up.x;
    up.y = -up.y;
    up.z = -up.z;
    {
    f32 q = 1.0f / sqrtf(g1.x * g1.x + g1.y * g1.y + g1.z * g1.z);
    g1.x *= q;
    g1.y *= q;
    g1.z *= q;
    }
    {
    f32 q = 1.0f / sqrtf(up.x * up.x + up.y * up.y + up.z * up.z);
    up.x *= q;
    up.y *= q;
    up.z *= q;
    }
    g1.x -= up.x;
    g1.y -= up.y;
    g1.z -= up.z;
    sx = pad->x;
    sy = pad->y;
    press = (pad->btn ^ prev) & pad->btn;
    if (p->f554 != 0.0f) {
        sx = sx * (1.0f - 2.0f * p->f554 * 0.004166667f) + (func_80058940(100) - 50);
    }
    if (sx < -70.0f) {
        sx = -70.0f;
    }
    if (70.0f < sx) {
        sx = 70.0f;
    }
    sx *= 0.014285714f;
    if (sy < -70.0f) {
        sy = -70.0f;
    }
    if (70.0f < sy) {
        sy = 70.0f;
    }
    sy *= 0.014285714f;
    if (p->f588 == 0) {
        sx = sx * sx * sx * 0.5f + sx * 0.5f;
    }
    if (p->f2F4 != 0) {
        p->f2F4 -= p->f650;
        if (p->f2F4 < 0) {
            p->f2F4 = 0;
        }
    }
    func_800F2958(p, pad, prev, map);
    fr0 = p->f10;
    bk0 = p->f1C;
    f = pad->y;
    if (f < -70.0f) {
        f = -70.0f;
    }
    if (70.0f < f) {
        f = 70.0f;
    }
    f = f * 0.014285714f;
    x = p->f298.x;
    y = p->f298.y;
    z = p->f298.z;
    fa = f * 0.4f + 1.0f;
    bx = x * fa;
    by = y * fa;
    bz = z * fa;
    fb = f * 0.3f + 1.0f;
    x *= fb;
    y *= fb;
    z *= fb;
    for (i = 0; i < p->f650; i++) {
        if (D_80173BC8 == 0) {
            p->fB8.x += bx;
            p->fB8.y += by;
            p->fB8.z += bz;
            p->f10.x += p->fB8.x;
            p->f10.y += p->fB8.y;
            p->f10.z += p->fB8.z;
            p->fC4.x += x;
            p->fC4.y += y;
            p->fC4.z += z;
            p->f1C.x += p->fC4.x;
            p->f1C.y += p->fC4.y;
            p->f1C.z += p->fC4.z;
        } else {
            p->fB8.x = 0.0f;
            p->fB8.y = 0.0f;
            p->fB8.z = 0.0f;
            p->fC4.x = 0.0f;
            p->fC4.y = 0.0f;
            p->fC4.z = 0.0f;
        }
    }
    thr = 1.0f;
    spd = sqrtf(p->fB8.x * p->fB8.x + p->fB8.y * p->fB8.y + p->fB8.z * p->fB8.z);
    k387_11 = 30.0f;
    for (i = idx + 1; i < D_80091968; i++) {
        if ((&D_80170880[i]) == p) {
            continue;
        }
        x = p->f0.x - (&D_80170880[i])->f0.x;
        y = p->f0.y - (&D_80170880[i])->f0.y;
        z = p->f0.z - (&D_80170880[i])->f0.z;
        d = sqrtf(x * x + y * y + z * z);
        r = p->f10C * 0.4f + (&D_80170880[i])->f10C * 0.4f;
        if (d < r && 0.0f < d) {
            if ((&D_80170880[i])->f56C == 0 && p->f56C == 0 && 0.0f < d) {
                u.x = p->fB8.x - (&D_80170880[i])->fB8.x;
                x = x / d;
                u.y = p->fB8.y - (&D_80170880[i])->fB8.y;
                y = y / d;
                u.z = p->fB8.z - (&D_80170880[i])->fB8.z;
                z = z / d;
                k = u.x * x + u.y * y + u.z * z;
                if (k < 0.0f) {
                    u.x = x * k;
                    u.y = y * k;
                    u.z = z * k;
                    h = 2.0f * (p->f114->f24 / (p->f114->f24 + (&D_80170880[i])->f114->f24));
                    if (p->f324 != 14 || p->f390->f558 != 2) {
                        f32 g_b;
                        g_b = 2.0f - h;
                        p->fB8.x -= u.x * g_b;
                        p->fB8.y -= u.y * g_b;
                        p->fB8.z -= u.z * g_b;
                        p->fC4.x -= u.x * g_b;
                        p->fC4.y -= u.y * g_b;
                        p->fC4.z -= u.z * g_b;
                        p->fD0.x -= u.x * g_b;
                        p->fD0.y -= u.y * g_b;
                        p->fD0.z -= u.z * g_b;
                        p->fDC.x -= u.x * g_b;
                        p->fDC.y -= u.y * g_b;
                        p->fDC.z -= u.z * g_b;
                        g_b *= 20.0f;
                        p->f2F4 = g_b;
                        func_800FE714(p, &u, 0.0f);
                    }
                    if ((&D_80170880[i])->f324 != 14 || (&D_80170880[i])->f390->f558 != 2) {
                        (&D_80170880[i])->fB8.x += u.x * h;
                        (&D_80170880[i])->fB8.y += u.y * h;
                        (&D_80170880[i])->fB8.z += u.z * h;
                        (&D_80170880[i])->fC4.x += u.x * h;
                        (&D_80170880[i])->fC4.y += u.y * h;
                        (&D_80170880[i])->fC4.z += u.z * h;
                        (&D_80170880[i])->fD0.x += u.x * h;
                        (&D_80170880[i])->fD0.y += u.y * h;
                        (&D_80170880[i])->fD0.z += u.z * h;
                        (&D_80170880[i])->fDC.x += u.x * h;
                        (&D_80170880[i])->fDC.y += u.y * h;
                        (&D_80170880[i])->fDC.z += u.z * h;
                        (&D_80170880[i])->f2F4 = h * 20.0f;
                        t.x = -x;
                        t.y = -y;
                        t.z = -z;
                        func_800FE714((&D_80170880[i]), &t, 0.0f);
                    }
                    if (p->f4E4 < D_80091E74 - 15) {
                        func_8005E04C(p, 0x1D, 1.0f, CLAMPI((r - d) * 4096.0f, 0, 65536.0f));
                        p->f4E4 = D_80091E74;
                    }
                }
                p->f570 = 1;
                (&D_80170880[i])->f570 = 1;
            }
        } else {
            do {
                u = (&D_80170880[i])->f398;
                if ((u.x != 0.0f || u.y != 0.0f || u.z != 0.0f) && 0.0f < d) {
                    f32 k_b;
                    f32 l_b;
                    l_b = 1.0f / sqrtf(u.x * u.x + u.y * u.y + u.z * u.z);
                    u.x = u.x * l_b;
                    u.y = u.y * l_b;
                    u.z = u.z * l_b;
                    k_b = u.x * (x / d) + u.y * (y / d) + u.z * (z / d);
                    if (0.0f < k_b) {
                        k_b = 0.0f;
                    }
                    thr -= k_b / d * k387_11;
                }
            } while (0);
        }
    }
    if (p->f644 != 0) {
        f32 d_b;
        x = p->f62C.x - p->f620.x;
        {
            q_469 = p->f62C.y - p->f620.y;
            {
                f32 q_480 = p->f62C.z - p->f620.z;
                l = sqrtf(x * x + q_469 * q_469 + q_480 * q_480) * 0.5f;
            }
        }
        x = p->f10.x - p->f620.x;
        y = p->f10.y - p->f620.y;
        z = p->f10.z - p->f620.z;
        fa = 0.0f;
        d_b = sqrtf(x * x + y * y + z * z);
        fb = 0.0f;
        if (d_b < l) {
            f = 1.0f;
            if (x * p->f638.x + y * p->f638.y + z * p->f638.z < 0.0f) {
                f = -1.0f;
            }
            fa = f * (1.0f - d_b / l);
        }
        x = p->f10.x - p->f62C.x;
        y = p->f10.y - p->f62C.y;
        z = p->f10.z - p->f62C.z;
        d_b = sqrtf(x * x + y * y + z * z);
        if (d_b < l) {
            f = 1.0f;
            if (x * p->f638.x + y * p->f638.y + z * p->f638.z < 0.0f) {
                f = -1.0f;
            }
            fb = f * (1.0f - d_b / l);
        }
        if (fa != 0.0f || fb != 0.0f) {
            x = p->f398.x;
            y = p->f398.y;
            z = p->f398.z;
            k = (x * x + y * y + z * z) * 0.01f;
            p->f2F4 = 1;
            if (k < 1.0f) {
                k = 1.0f;
            }
            sx = sx - k * fa - k * fb;
            if (sx < -1.0f) {
                sx = -1.0f;
            }
            if (1.0f < sx) {
                sx = 1.0f;
            }
            f = (fa + fb) * k;
            p->fD0.x -= p->f638.x * f;
            p->fD0.y -= p->f638.y * f;
            p->fD0.z -= p->f638.z * f;
            f *= 0.5f;
            p->fDC.x -= p->f638.x * f;
            p->fDC.y -= p->f638.y * f;
            p->fDC.z -= p->f638.z * f;
        }
    }
    if (p->f588 == 1) {
        thr *= D_8014D6D4[D_80183A14];
    }
    if (p->fr.type == -1 || p->bk.type == -1) {
        if (D_8017C958 == 0) {
            f32 f_b;
            x = p->f10.x - p->f1C.x;
            y = p->f10.y - p->f1C.y;
            z = p->f10.z - p->f1C.z;
            l = sqrtf(x * x + y * y + z * z);
            func_800F0134(&p->trk.c[p->trk.idx], &p->trk.d[p->trk.idx], &w);
            f_b = 0.0f;
            d = w.x * x + w.y * y + w.z * z;
            if (p->f588 == 1) {
                if (d < l * -0.1f) {
                    f_b = d + l * 0.1f;
                }
                g = 0.1f;
            } else {
                if (d < l * -0.3f) {
                    f_b = d + l * 0.3f;
                }
                g = 0.3f;
            }
            if (l * g < d) {
                f_b = d - l * g;
            }
            p->f10.x -= w.x * f_b;
            p->f10.y -= w.y * f_b;
            p->f10.z -= w.z * f_b;
            p->f28.x -= w.x * f_b;
            p->f28.y -= w.y * f_b;
            p->f28.z -= w.z * f_b;
        }
    }
    func_800F3050(p, &t);
    w = p->f10;
    if (ai != 0 && ((D_80091E78 & 3) == (idx & 3) || p->f568 != 0)) {
        D_8014D6E4 = 1;
        func_800FDA98(&p->f518, &p->f10, p->fC->f4C, &p->fr);
        D_8014D6E4 = 0;
        p->f518 = p->f10;
        p->f530 = p->f10;
    } else {
        D_801603F8 = 1;
        if (func_800FDBFC(&p->f530, &p->f10, p->fC->f4C, &p->fr) != 0) {
            p->f518 = p->f10;
        }
        p->f530 = p->f10;
        D_801603F8 = 0;
    }
    if (p->fr.f24 != 0 && p->f30C < 100.0f) {
        func_800F2C30(p->fr.f24, p->fr.f28, &p->f10);
    }
    x = p->fr.n.x;
    y = p->fr.n.y;
    z = p->fr.n.z;
    l = sqrtf(x * x + y * y + z * z);
    if (l > 0.0f) {
        k = -(p->fB8.x * x + p->fB8.y * y + p->fB8.z * z) / (l * l);
        x = x * k;
        y = y * k;
        z = z * k;
        p->f28.x += p->fr.n.x - x;
        p->f28.y += p->fr.n.y - y;
        p->f28.z += p->fr.n.z - z;
        p->fr.n.x = x;
        p->fr.n.y = y;
        p->fr.n.z = z;
        p->fB8.x += x;
        p->fB8.y += y;
        p->fB8.z += z;
    }
    w.x -= p->f10.x;
    w.y -= p->f10.y;
    w.z -= p->f10.z;
    u = p->f1C;
    k = w.x * t.x + w.y * t.y + w.z * t.z;
    p->f1C.x -= t.x * k;
    p->f1C.y -= t.y * k;
    p->f1C.z -= t.z * k;
    x = p->f10.x - p->f1C.x;
    y = p->f10.y - p->f1C.y;
    z = p->f10.z - p->f1C.z;
    l = p->f10C / sqrtf(x * x + y * y + z * z);
    p->f1C.x = p->f10.x - x * l;
    p->f1C.y = p->f10.y - y * l;
    p->f1C.z = p->f10.z - z * l;
    p->fC4.x += (p->f1C.x - u.x) / p->f650 * 0.5f;
    p->fC4.y += (p->f1C.y - u.y) / p->f650 * 0.5f;
    p->fC4.z += (p->f1C.z - u.z) / p->f650 * 0.5f;
    p->fB8.x -= (p->f1C.x - u.x) / p->f650 * 0.5f;
    p->fB8.y -= (p->f1C.y - u.y) / p->f650 * 0.5f;
    p->fB8.z -= (p->f1C.z - u.z) / p->f650 * 0.5f;
    u = p->f1C;
    if (ai != 0 && ((D_80091E78 & 3) == (idx & 3) || p->f568 != 0)) {
        D_8014D6E4 = 1;
        func_800FDA98(&p->f524, &p->f1C, p->fC->f50, &p->bk);
        u.x = u.x - p->f1C.x;
        u.y = u.y - p->f1C.y;
        u.z = u.z - p->f1C.z;
        D_8014D6E4 = 0;
        if (p->f10C * 3.0f < sqrtf(u.x * u.x + u.y * u.y + u.z * u.z)) {
            p->f1C.x = p->f10.x - p->trk.c[p->trk.idx].x * p->f10C;
            p->f1C.y = p->f10.y - p->trk.c[p->trk.idx].y * p->f10C;
            p->f1C.z = p->f10.z - p->trk.c[p->trk.idx].z * p->f10C;
        }
        p->f524 = p->f1C;
    } else {
        if (func_800FDBFC(&p->f53C, &p->f1C, p->fC->f50, &p->bk) != 0) {
            p->f524 = p->f1C;
            u.x = u.x - p->f1C.x;
            u.y = u.y - p->f1C.y;
            u.z = u.z - p->f1C.z;
        } else {
            u.x = u.x - p->f1C.x;
            u.y = u.y - p->f1C.y;
            u.z = u.z - p->f1C.z;
        }
        if (p->f10C * 3.0f < sqrtf(u.x * u.x + u.y * u.y + u.z * u.z)) {
            p->f1C.x = p->f10.x - p->trk.c[p->trk.idx].x * p->f10C;
            p->f1C.y = p->f10.y - p->trk.c[p->trk.idx].y * p->f10C;
            p->f1C.z = p->f10.z - p->trk.c[p->trk.idx].z * p->f10C;
        }
    }
    p->f53C = p->f1C;
    x = p->bk.n.x;
    y = p->bk.n.y;
    z = p->bk.n.z;
    l = sqrtf(x * x + y * y + z * z);
    if (l > 0.0f) {
        k = -(p->fC4.x * x + p->fC4.y * y + p->fC4.z * z) / (l * l);
        x = x * k;
        y = y * k;
        z = z * k;
        p->f34.x += p->bk.n.x - x;
        p->f34.y += p->bk.n.y - y;
        p->f34.z += p->bk.n.z - z;
        p->bk.n.x = x;
        p->bk.n.y = y;
        p->bk.n.z = z;
        p->fC4.x += x;
        p->fC4.y += y;
        p->fC4.z += z;
    }
    if ((D_80091E74 & 3) == (idx & 3) || p->f658 != 0) {
        u = p->f10;
        w = p->f1C;
        func_800FD824(&u, &w, &t);
        if (t.x != 0.0f || t.y != 0.0f || t.z != 0.0f) {
            {
                Vec3f *vp = &p->fF4;
                k = (t.x * vp->x + t.y * vp->y + t.z * vp->z) / sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
            }
            if (0.001f < k || k < -0.001f) {
                t.x += p->fF4.x;
                t.y += p->fF4.y;
                t.z += p->fF4.z;
            } else {
                t.x += p->f40.x * 8.0f;
                t.y += p->f40.y * 8.0f;
                t.z += p->f40.z * 8.0f;
            }
            p->fB8.x += t.x;
            p->fB8.y += t.y;
            p->fB8.z += t.z;
            p->fC4.x += t.x;
            p->fC4.y += t.y;
            p->fC4.z += t.z;
            p->fD0.x += t.x;
            p->fD0.y += t.y;
            p->fD0.z += t.z;
            p->fDC.x += t.x;
            p->fDC.y += t.y;
            p->fDC.z += t.z;
            p->f658 = 10;
            p->f660++;
            if (p->f660 >= 361 && p->f598 == 0) {
                p->f574 = 1;
                p->f598 = 1;
                func_80127154(p);
            }
        } else {
            if (p->f658 != 0) {
                p->f658--;
            }
            p->f660 = 0;
        }
    }
    f = pad->y;
    if (f < -70.0f) {
        f = -70.0f;
    }
    if (70.0f < f) {
        f = 70.0f;
    }
    t.x = p->f298.x;
    t.y = p->f298.y;
    t.z = p->f298.z;
    f = f * 0.014285714f;
    if (p->fr.type == -1 && p->bk.type == -1) {
        if (690.0f < spd * 7.0f) {
            k = 690.0f / (spd * 7.0f);
            f = k + (1.0f - k) * 0.9f;
            p->fD0.x *= f;
            p->fD0.y *= f;
            p->fD0.z *= f;
            p->fDC.x *= f;
            p->fDC.y *= f;
            p->fDC.z *= f;
            p->fB8.x *= f;
            p->fB8.y *= f;
            p->fB8.z *= f;
            p->fC4.x *= f;
            p->fC4.y *= f;
            p->fC4.z *= f;
        }
    }
    if (D_80173BC8 == 0) {
        if (p->f650 == 1) {
            f32 fa_b;
            f32 fb_b;
            fa_b = f * 0.4f + 1.0f;
            p->fD0.x += t.x * fa_b;
            p->fD0.y += t.y * fa_b;
            p->fD0.z += t.z * fa_b;
            fb_b = f * 0.3f + 1.0f;
            p->fDC.x += t.x * fb_b;
            p->fDC.y += t.y * fb_b;
            p->fDC.z += t.z * fb_b;
            func_801310A8(p);
        } else {
            {
                do {
                    q_749 = f * 0.4f + 1.0f;
                    p->fD0.x += t.x * q_749 * p->f650;
                    p->fD0.y += t.y * q_749 * p->f650;
                    fb = f * 0.3f + 1.0f;
                    p->fD0.z += t.z * q_749 * p->f650;
                } while (0);
            }
            p->fDC.x += t.x * fb * p->f650;
            p->fDC.y += t.y * fb * p->f650;
            p->fDC.z += t.z * fb * p->f650;
            func_80131BF0(p);
        }
    }
    if ((press & map[5]) && p->f2E0 != 0) {
        if (p->f2DC < 0.1f && p->f450 == 0) {
            p->f2DC += 1.2f;
            if (!(D_80092B88 & 0x20)) {
                p->f2E0--;
                p->f2E8[p->f2E0] = 360;
            }
            p->f2D0 |= 1;
            if (p->fC->f0 == 0) {
                if (D_80092B38[D_80182EA8.ptrs[p->f560]->f8 % 13] != 0) {
                    func_8005E004(p, 0x30);
                } else {
                    func_8005E004(p, 0x31);
                }
            } else {
                func_8005E004(p, 0x32);
            }
        }
    }
    if (p->f568 != 0) {
        func_800F30A8(p);
    }
    if (p->bk.n.x == 0.0f && p->bk.n.y == 0.0f && p->bk.n.z == 0.0f) {
        if (p->f4DC != 0) {
            snd = p->bk.flags;
            p->sbk.f20 = p->bk.f20;
            p->bk = p->sbk;
            p->bk.flags = snd;
            p->f4DC -= p->f650;
            if (p->f4DC < 0) {
                p->f4DC = 0;
            }
        } else {
            p->sbk = p->bk;
        }
    } else {
        p->sbk = p->bk;
        p->f4DC = 20;
    }
    if (p->fr.n.x == 0.0f && p->fr.n.y == 0.0f && p->fr.n.z == 0.0f) {
        if (p->f4D8 != 0) {
            snd = p->fr.flags;
            p->sfr.f20 = p->fr.f20;
            p->fr = p->sfr;
            p->fr.flags = snd;
            p->f4D8 -= p->f650;
            if (p->f4D8 < 0) {
                p->f4D8 = 0;
            }
        } else {
            p->sfr = p->fr;
        }
    } else {
        p->sfr = p->fr;
        p->f4D8 = 20;
    }
    if (p->f2DC > 0.0f) {
        if (p->f560 < D_80173C28 && D_80182EA8.ptrs[p->f560]->f8 >= 10 && p->f2E4 > 0 && p->f2E8[p->f2E4 - 1] != -1) {
            if (p->f2F8 != 0 || p->bk.type > 0 || p->fr.type > 0) {
                p->f2DC = 0.0f;
                for (i = 0; i < p->f2E4; i++) {
                    if (p->f2E8[i] != -1) {
                        p->f2E8[i] = 0;
                        p->f2E4--;
                    }
                }
            } else {
                for (i = 0; i < p->f2E4; i++) {
                    if (p->f2E8[i] < -1) {
                        p->f2E8[i] = 360;
                    }
                }
            }
        } else {
            p->f2DC -= p->f650 * 0.0033333336f;
        }
        if (p->f560 < D_80173C28 && D_80091E74 == D_80091E74 / 3 * 3) {
            func_800732D8(p, 1, 2);
        }
    } else {
        p->f2DC = 0.0f;
    }
    for (i = 0; i < p->f2E4; i++) {
        if (p->f2E8[i] != -1) {
            p->f2E8[i]--;
            if (p->f2E8[i] == 0) {
                p->f2E4 -= p->f650;
                if (p->f2E4 < 0) {
                    p->f2E4 = 0;
                }
            }
        }
    }
    fl = 1;
    if (p->fr.n2.x == 0.0f && p->fr.n2.y == 0.0f) {
        fl = 0;
        if (p->fr.n2.z != 0.0f) {
            fl = 1;
        }
    }
    if (p->bk.flags & 0x3000) {
        if (p->f2DC < 1.2f) {
            if (p->f2DC < 0.8f) {
                if (p->fC->f0 == 0) {
                    if (D_80092B38[D_80182EA8.ptrs[p->f560]->f8 % 13] != 0) {
                        func_8005E004(p, 0x30);
                    } else {
                        func_8005E004(p, 0x31);
                    }
                } else {
                    func_8005E004(p, 0x32);
                }
            }
            p->f2DC = 1.2f;
        }
    }
    if (fl != 0) {
        for (i = 0; i < p->f650; i++) {
            t.x = p->f10.x - p->f1C.x;
            t.y = p->f10.y - p->f1C.y;
            t.z = p->f10.z - p->f1C.z;
            func_800F0134(&t, &p->fr.n2, &c);
            func_800F0134(&p->fr.n2, &c, &e);
            func_800F0134(&c, &t, &a);
            spd = sqrtf(p->fB8.x * p->fB8.x + p->fB8.y * p->fB8.y + p->fB8.z * p->fB8.z);
            if (p->fr.type >= 0 && p->bk.type >= 0 && p->f2F4 == 0) {
                f = spd;
                if (p->f114->f10 < f) {
                    f = p->f114->f10;
                }
                {
                    q_892 = p->f114->fC / (p->f114->f8 + 1.0f - 1.0f);
                    k = (f + p->f114->fC + q_892) / (f + q_892) - 1.0f;
                }
                if (f < 30.0f) {
                    if (3.0f < f) {
                        k += k * (30.0f - f) * 0.08f;
                    } else {
                        k += k * 2.1599998f;
                    }
                }
                f = 2.0f * (k * sx);
                h = func_80079DB8(f);
                g = func_8007B5A8(f);
                p->fF4.x = h * e.x + g * c.x;
                p->fF4.y = h * e.y + g * c.y;
                p->fF4.z = h * e.z + g * c.z;
                if (p->fF4.x != 0.0f || p->fF4.y != 0.0f || p->fF4.z != 0.0f) {
                    {
                        f32 q = 1.0f / sqrtf(p->fF4.x * p->fF4.x + p->fF4.y * p->fF4.y + p->fF4.z * p->fF4.z);
                        p->fF4.x *= q;
                        p->fF4.y *= q;
                        p->fF4.z *= q;
                    }
                    func_800F0134(&p->fF4, &p->fr.n2, &b);
                } else {
                    goto nob;
                }
            } else {
            nob:
                b = c;
            }
            k = D_8014D694[p->fr.type] * p->f114->f4;
            if (pad->btn & map[4]) {
                if (!(20.0f < spd)) {
                    r = (50.0f - spd) * 0.5f + 3.0f;
                } else {
                    goto gr9;
                }
                goto grm;
            }
            if (p->fF4.x * p->fB8.x + p->fF4.y * p->fB8.y + p->fF4.z * p->fB8.z < 0.0f) {
            gr9:
                r = 9.0f;
            grm:
                k *= r;
            }
            if (p->fr.type >= 0) {
                d = (p->fF4.x * p->fB8.x + p->fF4.y * p->fB8.y + p->fF4.z * p->fB8.z) * 0.225f;
                d *= k;
                p->fB8.x -= p->fF4.x * d;
                p->fB8.y -= p->fF4.y * d;
                p->fB8.z -= p->fF4.z * d;
                p->fC4.x -= p->fF4.x * d;
                p->fC4.y -= p->fF4.y * d;
                p->fC4.z -= p->fF4.z * d;
            }
            if (p->bk.type >= 0) {
                d = (e.x * p->fC4.x + e.y * p->fC4.y + e.z * p->fC4.z) * 0.225f;
                d *= k;
                p->fC4.x -= e.x * d;
                p->fC4.y -= e.y * d;
                p->fC4.z -= e.z * d;
                p->fB8.x -= e.x * d;
                p->fB8.y -= e.y * d;
                p->fB8.z -= e.z * d;
            }
            if ((pad->btn & map[0]) && p->f598 != 1) {
                thr *= D_80183A1C;
                if (D_80092B88 & 0x800) {
                    thr += thr;
                }
                f = spd;
                if (f < 1.0f) {
                    f = 1.0f;
                }
                f = (f + p->f114->f28) / (f + p->f114->f2C) - ((p->f114->f30 + p->f114->f28) / (p->f114->f30 + p->f114->f2C) - 1.0f);
                if (4.0f < f) {
                    f = 4.0f;
                }
                thr *= f;
                if (p->f110 - spd < 30.0f) {
                    f = p->f114->f0 * (p->f2DC + 1.0f) * 0.7f;
                    f = thr * f;
                } else {
                    f = p->f114->f0 * (p->f2DC + 1.0f) * 0.7f;
                    f = thr * f * 0.5f;
                }
                p->fB8.x += f * p->fF4.x;
                p->fB8.y += f * p->fF4.y;
                p->fB8.z += f * p->fF4.z;
                p->fC4.x += f * e.x;
                p->fC4.y += f * e.y;
                p->fC4.z += f * e.z;
            }
        }
        func_80056E5C(&m0, 1.0f, 1.0f, 1.0f);
        func_8013B354(p->fr.mdl, &m0, &m1, &m2, n - 1);
        func_800576FC(&m0, &p->f10, &t);
        func_800576FC((MTX *)(p->fr.mdl + 0xA0), &t, &u);
        k = b.y * p->fr.n.y;
        k = b.x * p->fr.n.x + k + b.z * p->fr.n.z;
        u.x = u.x - p->f10.x;
        u.y = u.y - p->f10.y;
        u.z = u.z - p->f10.z;
        f = p->f114->f14;
        u.x = u.x - b.x * k;
        u.y = u.y - b.y * k;
        u.z = u.z - b.z * k;
        d = (p->fB8.x - u.x) * b.x + (p->fB8.y - u.y) * b.y + (p->fB8.z - u.z) * b.z;
        if (p->fr.flags == 0x4000) {
            f = 0.0f;
        }
        if (p->bk.type < 0 || p->bk.flags == 0x4000) {
            f = 0.0f;
        }
        if (p->bk.type < 0 || p->bk.type == 14) {
            f = 0.0f;
        }
        if (p->f2F4 == 0) {
            if (pad->btn & map[1]) {
                f *= 0.7f;
            }
            f = d * f;
            p->fB8.x -= b.x * f;
            p->fB8.y -= b.y * f;
            p->fB8.z -= b.z * f;
        }
        f = sx;
        if (pad->btn & map[1]) {
            f *= 2.0f;
        }
        if (p->fC->f0 == 0) {
            f *= 0.25f;
            x = a.x + c.x * f;
            y = a.y + c.y * f;
        } else {
            x = a.x + c.x * f;
            y = a.y + c.y * f;
        }
        z = a.z + c.z * f;
        l = sqrtf(x * x + y * y + z * z);
        x = x / l - up.x;
        y = y / l - up.y;
        z = z / l - up.z;
        p->fE8.x += (x - p->fE8.x) * 0.1f;
        p->fE8.y += (y - p->fE8.y) * 0.1f;
        p->fE8.z += (z - p->fE8.z) * 0.1f;
        l = 1.0f / sqrtf(p->f40.x * p->f40.x + p->f40.y * p->f40.y + p->f40.z * p->f40.z);
        p->f40.x *= l;
        p->f40.y *= l;
        p->f40.z *= l;
        if (p->fr.type == 14) {
            if (p->f560 < D_80173C28) {
                func_800732D8(p, 2, 2);
            }
        } else if (p->fr.type == 1 && p->f560 < D_80173C28) {
            func_800732D8(p, 2, 4);
        }
        if (p->f568 != 0 && p->f588 < 4 && p->fC->f0 != 0) {
            func_800F36D8(p, d);
        } else if (p->f4E8 != 0) {
            func_8005CE14(p->f4E8);
            p->f4E8 = 0;
        }
    } else {
        p->fr.type = -1;
        if (p->f4E8 != 0) {
            func_8005CE14(p->f4E8);
            p->f4E8 = 0;
        }
    }
    x = up.x + p->fE8.x;
    y = up.y + p->fE8.y;
    z = up.z + p->fE8.z;
    l = sqrtf(x * x + y * y + z * z);
    p->f40.x = x / l;
    p->f40.y = y / l;
    p->f40.z = z / l;
    if (p->bk.n2.x != 0.0f || p->bk.n2.y != 0.0f || p->bk.n2.z != 0.0f) {
        t.x = p->f10.x - p->f1C.x;
        t.y = p->f10.y - p->f1C.y;
        t.z = p->f10.z - p->f1C.z;
        func_800F0134(&t, &p->bk.n2, &b);
        func_80056E5C(&m0, 1.0f, 1.0f, 1.0f);
        func_8013B354(p->bk.mdl, &m0, &m1, &m2, n - 1);
        func_800576FC(&m0, &p->f1C, &t);
        func_800576FC((MTX *)(p->bk.mdl + 0xA0), &t, &u);
        u.x = u.x - p->f1C.x;
        u.y = u.y - p->f1C.y;
        u.z = u.z - p->f1C.z;
        k = b.x * p->bk.n.x + b.y * p->bk.n.y + b.z * p->bk.n.z;
        u.x = u.x - b.x * k;
        u.y = u.y - b.y * k;
        u.z = u.z - b.z * k;
        d = b.x * (p->fC4.x - u.x) + b.y * (p->fC4.y - u.y) + b.z * (p->fC4.z - u.z);
        f = p->f114->f14;
        if (p->bk.flags == 0x4000) {
            f = 0.0f;
        }
        if (p->fr.type < 0 || p->fr.flags == 0x4000) {
            f = 0.0f;
        }
        if (p->f2F4 == 0) {
            if (pad->btn & map[1]) {
                f *= 0.5f;
            }
            if (sy < 0.0f) {
                f *= 1.0f - -sy * 0.1f;
            }
            d = d * f;
            p->fC4.x -= b.x * d;
            p->fC4.y -= b.y * d;
            p->fC4.z -= b.z * d;
        }
    } else {
        p->bk.type = -1;
    }
    if (p->f4DC != 20) {
        if ((pad->btn & map[0]) && p->f598 != 1) {
            f = 110.0f - p->f110;
            if (f < 0.0f) {
                f = 0.0f;
            }
            p->f110 = p->f110 + f * 0.01f;
        } else {
            p->f110 = p->f110 * 0.99f;
        }
        p->f580 = p->f110;
    } else {
        f = p->f110 - spd;
        if (f < 1.0f && -1.0f < f) {
            p->f110 = spd;
        } else {
            if (20.0f < f) {
                g = spd - p->f110;
            } else {
                g = spd - p->f110;
            }
            p->f110 = p->f110 + g * 0.1f;
        }
        p->f580 = p->fF4.x * p->f398.x + p->fF4.y * p->f398.y + p->fF4.z * p->f398.z;
    }
    p->f57C = p->f57C + p->f580;
    if (65536.0f < p->f57C) {
        p->f57C = p->f57C - 65536.0f;
    }
    p->f0.x = (p->f1C.x + p->f10.x) * 0.5f;
    p->f0.y = (p->f1C.y + p->f10.y) * 0.5f;
    p->f0.z = (p->f1C.z + p->f10.z) * 0.5f;
    z = (p->f10.z - p->f40.z * p->fC->f4C) - (p->f1C.z - p->f40.z * p->fC->f50);
    x = (p->f10.x - p->f40.x * p->fC->f4C) - (p->f1C.x - p->f40.x * p->fC->f50);
    y = (p->f10.y - p->f40.y * p->fC->f4C) - (p->f1C.y - p->f40.y * p->fC->f50);
    l = sqrtf(x * x + y * y + z * z);
    p->f340.x = x / l;
    p->f340.y = y / l;
    p->f340.z = z / l;
    x = p->f10.x - p->f1C.x;
    y = p->f10.y - p->f1C.y;
    z = p->f10.z - p->f1C.z;
    l = sqrtf(x * x + y * y + z * z);
    p->f334.x = x / l;
    p->f334.y = y / l;
    p->f334.z = z / l;
    {
        q_1152 = 1.0f / sqrtf(p->f334.x * p->f334.x + p->f334.y * p->f334.y + p->f334.z * p->f334.z);
        p->f334.x *= q_1152;
        p->f334.y *= q_1152;
        p->f334.z *= q_1152;
    }
    func_800F0134(&p->f334, &p->f40, &p->f100);
    if (p->f554 != 0.0f) {
        p->f554 -= 1.0f;
    }
    if (D_8017C958 == 0) {
        t.x = p->f10.x - p->trk.a[p->trk.idx].x;
        t.y = p->f10.y - p->trk.a[p->trk.idx].y;
        t.z = p->f10.z - p->trk.a[p->trk.idx].z;
        if (6000.0f < sqrtf(t.x * t.x + t.y * t.y + t.z * t.z) && p->f598 == 0) {
            p->f574 = 1;
            p->f598 = 1;
            func_80127154(p);
        }
    }
    dp.x += p->f10.x;
    dp.y += p->f10.y;
    dp.z += p->f10.z;
    dp.x = dp.x / p->f650;
    dp.y = dp.y / p->f650;
    dp.z = dp.z / p->f650;
    if (p->f598 != 1) {
        p->f398 = dp;
        p->f3A4.x = (p->f34.x - p->f3A4.x) / p->f650;
        p->f3A4.y = (p->f34.y - p->f3A4.y) / p->f650;
        p->f3A4.z = (p->f34.z - p->f3A4.z) / p->f650;
    } else {
        p->f3A4 = p->f398;
    }
    switch (p->f598) {
    case 0:
        if ((p->bk.flags & 0x8000) || (p->fr.flags & 0x8000)) {
            p->f574 = 1;
            p->f598 = 1;
            func_80127154(p);
            if (p->f568 != 0) {
                func_8005E04C(p, 0x41, 1.0f, 60000);
            }
        }
        break;
    case 1:
        p->f618 = 0;
        break;
    case 2:
        p->f574 = 0;
        p->f598 = 0;
        break;
    case 3:
        p->f574 = 1;
        p->f598 = 1;
        func_80127154(p);
        break;
    }
    if (p->fC->f0 == 0) {
        func_800AEDFC(p);
    }
    if (p->f560 < D_80173C28 && p->f450 == 0) {
        f32 h_b;
        f32 f_b;
        f32 g_b;
        g_b = 740.0f;
        f_b = sqrtf(p->f398.x * p->f398.x + p->f398.y * p->f398.y + p->f398.z * p->f398.z) * 7.0f;
        h_b = p->f648;
        if (h_b > 0.0f) {
            g_b = 600.0f;
        }
        if (g_b < f_b) {
            p->f648 = h_b * 1.02f + 0.01f;
            if (1.0f <= p->f648) {
                p->f648 = 1.0f;
            }
            if (0.2f < p->f648 && h_b <= 0.2f) {
                func_8005CCE0(0x4D, 1.2f, 0x10000, 0x40, 0);
                func_8005CCE0(0x4D, 0.9f, 0x10000, 0x40, 0);
                func_8005CCE0(0xB, 1.5f, 0x10000, 0x40, 0);
            }
            p->f2D0 |= 0x80;
        } else {
            if (h_b == 1.0f) {
                func_8005CCE0(0x4D, 1.0f, 0x10000, 0x40, 0);
                func_8005CCE0(0xB, 2.0f, 0x10000, 0x40, 0);
            }
            p->f648 = p->f648 * 0.99f - 0.01f;
            if (p->f648 < 0.001f) {
                p->f648 = 0.0f;
            }
        }
    } else {
        p->f648 = p->f648 * 0.99f - 0.01f;
        if (p->f648 < 0.001f) {
            p->f648 = 0.0f;
        }
    }
    if (D_80173C28 == 1 && p->f560 == 0) {
        D_80092808 = CLAMPI(256.0f - p->f648 * 256.0f, 0, 256.0f);
    }
    p->f650 = 0;
}
