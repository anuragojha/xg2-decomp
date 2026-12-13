typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { V3 n; f32 f0C, f10, f14; u32 f18; s32 f1C; u8 pad20[0x38 - 0x20]; } CR;
typedef struct { s16 f0, idx, i4, i6; V3 a[2]; V3 b[2]; V3 c[2]; V3 d[2]; f32 f68[4]; f32 f78, f7C; 
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
u16 h82, h80;
#else
u16 h80, h82;
#endif
 s16 h84[2]; } TP;
typedef struct {
    V3 pos;
    V3 dir;
    V3 up;
    V3 side;
    V3 vel;
    V3 dlt;
    V3 f48;
    V3 f54;
    TP trk;
    V3 hit;
    u8 padF4[0x104 - 0xF4];
    s32 f104;
    u8 pad108[0x120 - 0x108];
    s32 f120;
} SB;
typedef struct PL_ {
    u8 pad0[0xC];
    s32 *P32 fC;
    u8 pad10[0x118 - 0x10];
    CR f118;
    u8 pad150[0x2D0 - 0x150];
    s32 f2D0;
    u8 pad2D4[0x2DC - 0x2D4];
    f32 f2DC;
    s32 f2E0;
    s32 f2E4;
    s16 f2E8[8];
    u8 pad2F8[0x324 - 0x2F8];
    s32 f324;
    u8 pad328[0x390 - 0x328];
    struct PL_ *P32 f390;
    u8 pad394[0x450 - 0x394];
    s32 f450;
    u8 pad454[0x4E4 - 0x454];
    s32 f4E4;
    u8 pad4E8[0x554 - 0x4E8];
    f32 f554;
    s32 f558;
    u8 pad55C[0x560 - 0x55C];
    s32 f560;
    u8 pad564[0x568 - 0x564];
    s32 f568;
    u8 pad56C[0x588 - 0x56C];
    s32 f588;
    u8 pad58C[0x618 - 0x58C];
    s32 f618;
    u8 pad61C[0x650 - 0x61C];
    s32 f650;
    u8 pad654[0x668 - 0x654];
} PL;
typedef struct { u16 btn; s8 sx, sy; } IN;
typedef struct { u32 f0, f4, f8, fC, f10, f14, f18; } BT;
extern PL D_80170880[];
extern SB *P32 D_8016C1C0;
extern s32 D_80184580, D_80091968, D_80091E74, D_80173BC8, D_80173C28, D_80092B88, D_8017C888;
f32 sqrtf(f32);
void func_800FE714(PL *, V3 *, f32);
void func_8005E04C(PL *, s32, f32, s32);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_800FDD50(V3 *, V3 *, s32, V3 *);
s16 func_80058940(s32);
void func_80058138(MT *, V3 *, f32);
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_8005E004(u8 *a0, s32 a1);
void func_800FDA98(V3 *, V3 *, s32, CR *);
void func_800732D8(PL *, s32, s32);
void func_800F24FC(PL *);
void func_8014B404(PL *);
void func_80097F10(s32, s32);
void func_8012A290(PL *, f32, f32, s32);
s32 func_800F1604(TP *t, Vec3f *p, Vec3f *out);
void func_800F2958(PL *, IN *, s32, BT *);
void func_8014B15C(SB *, PL *);
void func_800F3938(PL *, V3 *);

void func_8014B768(IN * P32 in, s32 n, s32 a2, s32 prev, BT * P32 bt, s32 force) {
    CR res;
    V3 old;
    V3 nrm;
    V3 f;
    V3 d;
    V3 c;
    MT m;
    s32 press;
    s32 flags;
    PL *pl;
    SB *o;
    PL *q;
    V3 *dp;
    s32 i, k;
    s32 v;
    f32 dist, dot, s, t, w, r;

    SB * p;
    V3 * v3;
    pl = &D_80170880[n];
    pl->f650++;
    press = (in->btn ^ prev) & in->btn;
    o = &D_8016C1C0[n];
    if (pl->f568 != 0) {
        force = 1;
    }
    old = o->pos;
    if (D_80184580 != 2) {
        for (i = n + 1; i < D_80091968; i++) {
            if (*(&D_80170880[i])->fC != 0) {
                p = &D_8016C1C0[i];
                d.x = o->pos.x - p->pos.x;
                d.y = o->pos.y - p->pos.y;
                d.z = o->pos.z - p->pos.z;
                dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
                if (dist < 96.0f && dist > 0.0f) {
                    d.x /= dist;
                    d.y /= dist;
                    d.z /= dist;
                    c.x = o->vel.x - p->vel.x;
                    c.y = o->vel.y - p->vel.y;
                    c.z = o->vel.z - p->vel.z;
                    dot = c.x * d.x + c.y * d.y + c.z * d.z;
                    if (dot < 0.0f) {
                        c.x = d.x * dot;
                        c.y = d.y * dot;
                        c.z = d.z * dot;
                        if (pl->f324 != 14 || pl->f390->f558 != 2) {
                            o->vel.x -= c.x;
                            o->vel.y -= c.y;
                            o->vel.z -= c.z;
                            func_800FE714(pl, &c, 0.0f);
                        }
                        if ((&D_80170880[i])->f324 != 14 || (&D_80170880[i])->f390->f558 != 2) {
                            p = &D_8016C1C0[i];
                            p->vel.x += c.x;
                            p->vel.y += c.y;
                            p->vel.z += c.z;
                            c.x = -c.x;
                            c.y = -c.y;
                            c.z = -c.z;
                            func_800FE714((&D_80170880[i]), &c, 0.0f);
                        }
                        if (pl->f4E4 < D_80091E74 - 15) {
                            s = (96.0f - dist) * 4096.0f;
                            if (!(s <= 65536.0f)) {
                                s = 65536.0f;
                            }
                            v = 0;
                            if (!(s <= 0.0f)) {
                                f32 s_b;
                                s_b = (96.0f - dist) * 4096.0f;
                                if (!(s_b <= 65536.0f)) {
                                    s_b = 65536.0f;
                                    v = s_b;
                                } else {
                                    v = s_b;
                                }
                            } else {
                            }
                            func_8005E04C(pl, 29, 1.0f, v);
                            pl->f4E4 = D_80091E74;
                        }
                    }
                }
            }
        }
    }
    nrm = o->trk.b[o->trk.idx];
    t = sqrtf(nrm.x * nrm.x + nrm.y * nrm.y + nrm.z * nrm.z);
    func_80057B74(&o->trk.b[o->trk.idx], &o->trk.c[o->trk.idx], &c);
    func_80057B74(&o->trk.c[o->trk.idx], &c, &nrm);
    nrm.x *= t;
    nrm.y *= t;
    nrm.z *= t;
    o->f54.x = o->f54.x * 0.5f + nrm.x * 0.5f;
    o->f54.y = o->f54.y * 0.5f + nrm.y * 0.5f;
    o->f54.z = o->f54.z * 0.5f + nrm.z * 0.5f;
    if (D_80173BC8 == 0) {
        o->vel.x += o->f54.x * 1.25f;
        o->vel.y += o->f54.y * 1.25f;
        o->vel.z += o->f54.z * 1.25f;
    }
    d.x = old.x + o->f54.x * 512.0f;
    d.y = old.y + o->f54.y * 512.0f;
    d.z = old.z + o->f54.z * 512.0f;
    if (force != 0 || o->f120 == 0) {
        func_800FDD50(&old, &d, 32, &o->hit);
        o->f120 = 1;
    }
    flags = o->f104;
    if ((flags & 0xFFFF7FFF) && (o->hit.x != 0.0f || o->hit.y != 0.0f || o->hit.z != 0.0f)) {
        f32 s_b;
        f32 dist_b;
        f32 t_b;
        d.x -= old.x;
        d.y -= old.y;
        d.z -= old.z;
        dist_b = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        s_b = (512.0f - dist_b) * 0.001953125f;
        if (!(s_b <= 0.5f)) {
            s_b = 0.5f;
        }
        do {
            do {
                w = 0.05f;
                if (!(s_b <= 0.05f)) {
                    w = (512.0f - dist_b) * 0.001953125f;
                    if (!(w <= 0.5f)) {
                        w = 0.5f;
                    }
                }
            } while (0);
        } while (0);
        t_b = 1.0f - w;
        o->f48.x = o->f48.x * t_b + o->f54.x * w;
        o->f48.y = o->f48.y * t_b + o->f54.y * w;
        o->f48.z = o->f48.z * t_b + o->f54.z * w;
        if (0.001f < dist_b) {
            r = 8.0f / sqrtf(dist_b);
            if (!(r <= 8.0f)) {
                r = 8.0f;
            }
        } else {
            r = 8.0f;
        }
        if (D_80173BC8 == 0) {
            o->vel.x -= o->f48.x * r;
            o->vel.y -= o->f48.y * r;
            o->vel.z -= o->f48.z * r;
            goto steer;
        }
    } else {
        w = 0.025f;
        o->f48.x = o->f48.x * 0.975f + o->f54.x * w;
        o->f48.y = o->f48.y * 0.975f + o->f54.y * w;
        o->f48.z = o->f48.z * 0.975f + o->f54.z * w;
    steer:
        if (D_80173BC8 == 0) {
            r = in->sx;
            if (pl->f554 != 0.0f) {
                r = r * (1.0f - 2.0f * pl->f554 * 0.004166667f);
                r = r + (func_80058940(100) - 50);
            }
            if (r < -70.0f) {
                r = -70.0f;
            }
            if (70.0f < r) {
                r = 70.0f;
            }
            r = r * 0.014285714f;
            if (pl->f588 == 0) {
                r = r * r * r * 0.5f + r * 0.5f;
            }
            if (in->btn & bt->f4) {
                r *= 2.0f;
            }
            func_80058138(&m, &o->f54, r * 0.020833334f);
            func_800576FC(&m, &o->dir, &d);
            func_800567DC(&d.x, &d.y, &d.z);
            o->dir = d;
        }
    }
    f.x = -o->f54.x;
    f.y = -o->f54.y;
    f.z = -o->f54.z;
    func_800567DC(&f.x, &f.y, &f.z);
    r = in->sy;
    if (r < -70.0f) {
        r = -70.0f;
    }
    if (70.0f < r) {
        r = 70.0f;
    }
    r = r * 0.014285714f;
    f.x += o->dir.x * r * 0.2f;
    f.y += o->dir.y * r * 0.2f;
    f.z += o->dir.z * r * 0.2f;
    func_800567DC(&f.x, &f.y, &f.z);
    t = 1.0f - w;
    o->up.x = o->up.x * t + f.x * w;
    o->up.y = o->up.y * t + f.y * w;
    o->up.z = o->up.z * t + f.z * w;
    func_800567DC(&o->up.x, &o->up.y, &o->up.z);
    func_80057B74(&o->up, &o->dir, &c);
    func_80057B74(&c, &o->up, &o->dir);
    func_800567DC(&o->dir.x, &o->dir.y, &o->dir.z);
    func_80057B74(&o->up, &o->dir, &c);
    func_800567DC(&c.x, &c.y, &c.z);
    { V3 *v3 = &o->vel; s = -(v3->x * c.x + v3->y * c.y + v3->z * c.z) * 0.03f; }
    f.x = o->up.x + c.x * s;
    f.y = o->up.y + c.y * s;
    f.z = o->up.z + c.z * s;
    func_800567DC(&f.x, &f.y, &f.z);
    func_80057B74(&f, &o->dir, &c);
    func_80057B74(&o->dir, &c, &o->side);
    if ((press & bt->f14) && pl->f2E0 != 0) {
        if (pl->f2DC < 0.1f && pl->f450 == 0) {
            pl->f2DC += 1.2f;
            if (!(D_80092B88 & 0x20)) {
                pl->f2E0--;
                pl->f2E8[pl->f2E0] = 360;
            }
            pl->f2D0 |= 1;
            func_8005E004(pl, 50);
        }
    }
    if (pl->f2DC > 0.0f) {
        f32 s_b;
        s_b = 0.0f;
        s_b = pl->f2DC - 0.0033333336f;
        pl->f2DC = s_b;
    } else {
        s = 0.0f;
        pl->f2DC = s;
    }
    for (i = 0; i < pl->f2E4; i++) {
        if (pl->f2E8[i] != -1) {
            if (--pl->f2E8[i] == 0) {
                if (--pl->f2E4 < 0) {
                    pl->f2E4 = 0;
                }
            }
        }
    }
    if ((in->btn & bt->f0) && D_80173BC8 == 0) {
        f32 dist_b;
        f32 t_b;
        dist_b = sqrtf(o->vel.x * o->vel.x + o->vel.y * o->vel.y + o->vel.z * o->vel.z);
        if (n < D_80173C28) {
            r = 256.0f;
        } else {
            r = (n & 3) * 21.333334f + 232.0f;
        }
        t_b = dist_b / r;
        s = 1.0f - t_b;
        if (!(s <= 1.0f)) {
            s = 1.0f;
        }
        if (!(s <= 0.0f)) {
            r = 1.0f - t_b;
            if (!(r <= 1.0f)) {
                r = 1.0f;
            }
        } else {
            r = 0.0f;
        }
        if (in->btn & bt->f4) {
            r *= 0.8f;
        }
        r = pl->f2DC * r + r;
        o->vel.x += o->dir.x * r;
        o->vel.y += o->dir.y * r;
        o->vel.z += o->dir.z * r;
        pl->f618 = 1;
    } else {
        if ((in->btn & bt->f18) && D_80091E74 < 420 && D_8017C888 == 0) {
            D_8017C888 = 4;
        }
        pl->f618 = 0;
    }
    if (in->btn & bt->f10) {
        if (D_80173BC8 == 0) {
            { V3 *v3 = &o->vel; V3 *d3 = &o->dir; s = (v3->x * d3->x + v3->y * d3->y + v3->z * d3->z) * 0.015f; }
            o->vel.x -= o->dir.x * s;
            o->vel.y -= o->dir.y * s;
            o->vel.z -= o->dir.z * s;
            func_80057B74(&o->up, &o->dir, &c);
            func_800567DC(&c.x, &c.y, &c.z);
            { V3 *v3 = &o->vel; s = (v3->x * c.x + v3->y * c.y + v3->z * c.z) * 0.075f; }
            o->vel.x -= c.x * s;
            o->vel.y -= c.y * s;
            o->vel.z -= c.z * s;
        }
    }
    pl->f650 = 1;
    o->pos.x += o->vel.x;
    o->pos.y += o->vel.y * pl->f650;
    o->pos.z += o->vel.z * pl->f650;
    func_800FDA98(&old, &o->pos, 32, &res);
    d = res.n;
    func_800567DC(&d.x, &d.y, &d.z);
    { V3 *v3 = &o->vel; s = v3->x * d.x + v3->y * d.y + v3->z * d.z; }
    o->vel.x -= d.x * s;
    o->vel.y -= d.y * s;
    o->vel.z -= d.z * s;
    if (res.f18 == 1) {
        r = pl->f650 * 0.05f;
    } else if (res.f18 == 14) {
        r = pl->f650 * 0.15f;
    } else {
        r = 0.0f;
    }
    if (r > 0.0f) {
        d.x = o->vel.x * r;
        d.y = o->vel.y * r;
        d.z = o->vel.z * r;
        { V3 *u3 = &o->up; s = d.x * u3->x + d.y * u3->y + d.z * u3->z; }
        d.x -= o->up.x * s;
        d.y -= o->up.y * s;
        d.z -= o->up.z * s;
        o->vel.x -= d.x;
        o->vel.y -= d.y;
        o->vel.z -= d.z;
    }
    if (pl->f568 != 0 && (res.f18 < 2 || res.f18 == 14)) {
        dist = sqrtf(res.n.x * res.n.x + res.n.y * res.n.y + res.n.z * res.n.z);
        if (64.0f < dist) {
            dist = 64.0f;
        }
        if (pl->f4E4 < D_80091E74 - 20) {
            s32 v_b;
            f32 s_b;
            f32 t_b;
            s_b = (dist - 8.0f) * 8192.0f;
            if (!(s_b <= 65536.0f)) {
                s_b = 65536.0f;
            }
            v_b = 0;
            if (!(s_b <= 0.0f)) {
                s_b = (dist - 8.0f) * 8192.0f;
                if (!(s_b <= 65536.0f)) {
                    s_b = 65536.0f;
                }
                v_b = s_b;
            }
            t_b = func_80058940(256) * 0.00078125f + 0.9f;
            if (16.0f < dist) {
                func_8005E04C(pl, 29, t_b, v_b);
            } else if (4.0f < dist) {
                func_8005E04C(pl, 30, t_b, v_b);
            }
            pl->f4E4 = D_80091E74;
        }
        if (pl->f560 < D_80173C28) {
            if (16.0f < dist) {
                s32 k_b;
                s32 v_b;
                f32 s_b;
                s_b = dist;
                if (!(dist <= 32.0f)) {
                    s_b = 32.0f;
                }
                k_b = 1;
                if (!(s_b <= 1.0f)) {
                    f32 s_b_b;
                    s_b_b = dist;
                    if (!(s_b_b <= 32.0f)) {
                        s_b_b = 32.0f;
                    }
                    k_b = s_b_b;
                }
                v_b = 0;
                func_800732D8(pl, k_b, v_b);
            } else {
                k = 2;
                v = 2;
                func_800732D8(pl, k, v);
            }
        }
    }
    pl->f118 = res;
    pl->f118.f1C |= flags & 0xC;
    d.x = o->pos.x - o->trk.a[o->trk.idx].x;
    d.y = o->pos.y - o->trk.a[o->trk.idx].y;
    d.z = o->pos.z - o->trk.a[o->trk.idx].z;
    if (16000000.0f < d.x * d.x + d.y * d.y + d.z * d.z || (res.f1C & 0x8000)) {
        func_800F24FC(pl);
        func_8014B404(pl);
        if (pl->f568 != 0) {
            func_80097F10(pl->f568, 1);
        }
        func_8012A290(pl, 1.0f, 1.0f, 3);
        func_8005E004(pl, 9);
    }
    func_800F1604(&o->trk, &o->pos, &nrm);
    if (flags & 0x3000) {
        if (pl->f2DC < 1.2f) {
            if (pl->f2DC < 0.8f) {
                func_8005E004(pl, 50);
            }
            pl->f2DC = 1.2f;
        }
    }
    f = o->up;
    dp = &o->dir;
    func_80057B74(dp, &f, &c);
    {
        v3 = &o->vel;
        dot = v3->x * c.x + v3->y * c.y + v3->z * c.z;
        s = (v3->x * dp->x + v3->y * dp->y + v3->z * dp->z) * 0.01f;
        t = (v3->x * f.x + v3->y * f.y + v3->z * f.z) * 0.075f;
    }
    if (in->btn & bt->f4) {
        r = dot * 0.01f;
    } else {
        f32 w_b;
        w_b = 0.025f;
        if (prev & bt->f4) {
            w_b = 0.15f;
        }
        r = dot * w_b;
    }
    o->vel.x -= o->dir.x * s;
    o->vel.y -= o->dir.y * s;
    o->vel.z -= o->dir.z * s;
    o->vel.x -= f.x * t;
    o->vel.y -= f.y * t;
    o->vel.z -= f.z * t;
    o->vel.x -= c.x * r;
    o->vel.y -= c.y * r;
    o->vel.z -= c.z * r;
    o->dlt.x = o->pos.x - old.x;
    o->dlt.y = o->pos.y - old.y;
    o->dlt.z = o->pos.z - old.z;
    func_800F2958(pl, in, prev, bt);
    func_8014B15C(o, pl);
    func_800F3938(pl, &nrm);
    if (force != 0) {
        pl->f650 = 0;
    }
}
