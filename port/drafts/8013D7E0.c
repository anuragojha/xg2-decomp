/* CC_FLAGS: -fforce-addr */
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 f0, f4, f8, f12, f16, f20; s32 f24, f28, f32, f36; u8 pad[4]; s32 f44; u8 pad2[4]; s32 f52; } CR;
typedef struct { s16 f0, idx, i4, i6; V3 a[2]; V3 b[2]; V3 c[2]; V3 d[2]; f32 f68[4]; f32 f78, f7C; 
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
u16 h82, h80;
#else
u16 h80, h82;
#endif
 s16 h84[2]; } TP;
typedef struct {
    s32 type;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    s32 f18;
    TP trk;
    V3 p;
    V3 c;
    V3 nb;
    V3 v;
    u8 fD4[8];
    u8 r, g, b, pDF;
    V3 fE0;
    f32 fEC;
    u8 padF0[0x10];
    s32 f100;
    TP *P32 f104;
} PK;
typedef struct {
    PK pk[7];
    s32 f738, f73C, f740, f744, f748, f74C, f750, f754, f758, f75C;
} PM;
typedef struct {
    V3 pos;
    u8 padC[0x2CC - 0xC];
    s32 score;
    u8 pad2D0[0x30C - 0x2D0];
    f32 f30C;
    u8 pad310[0x334 - 0x310];
    V3 fwd;
    u8 pad340[0x398 - 0x340];
    V3 f398;
    u8 pad3A4[0x3B0 - 0x3A4];
    TP trk;
    u8 pad438[0x554 - 0x438];
    f32 f554;
    s32 f558;
    u8 pad55C[0x588 - 0x55C];
    s32 f588;
    u8 pad58C[0x668 - 0x58C];
} PL;
typedef struct { V3 pos; u8 padC[0xB0 - 0xC]; s32 rad; u8 padB4[0x1FC - 0xB4]; V3 fwd; } CAM;
extern PM *P32 D_8016BE48;
extern s32 D_8016BE4C, D_8016BE50, D_80091E74;
extern PL D_80170880[];
extern CAM D_80090EA0;
extern V3 D_801602F0, D_801602FC, D_80160308, D_80160314;
extern u8 D_801602A8[];
f32 sqrtf(f32);
f32 func_8007B5A8(f32);
f32 func_80079DB8(f32);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80101CC0(PL *, V3 *, V3 *, V3 *);
void func_80101474(PL *, V3 *, V3 *, V3 *);
void func_8013C178(s32 n);
void func_8005CFE0(s32 a0, s32 a1);
void func_8013C718(s32, PK *, s32);
void func_8013BEC0(s32 n);
s32 func_800F1604(TP *t, Vec3f *p, Vec3f *out);
void func_800FDA98(V3 *, V3 *, s32, CR *);
void func_800EED20(void *);
void func_8013D554(PK *, s32);
void func_8013D0CC(void);
void func_8013C504(s32, PC_DECL_AS(s32, f32), PC_DECL_AS(s32, f32), s32, f32);
void func_8013C8FC(void);

void func_8013D7E0(void) {
    s32 k93_11;
    s32 k91_6;
    CR res;
    V3 old;
    V3 cur;
    V3 d;
    V3 g;
    V3 e;
    V3 n3;
    V3 tmp;
    PK *pk;
    PM *m;
    CAM *cam;
    PL *p0;
    V3 *cf;
    s32 n, ret, on, sel, x;
    s32 x_442;
    f32 amp, off, w, h, a, lim, k, q, t, s, dd, f;

    p0 = D_80170880;
    k91_6 = 255;
    k93_11 = 60;
    for (n = 0; n < 7; n++) {
        pk = &D_8016BE48->pk[n];
        if (pk->type == 0) {
            continue;
        }
        if ((p0[n + 1].f30C < pk->f4 || p0[n + 1].f554 > 0.0f) && pk->type != 11 && pk->type != 12) {
            s32 ret_b;
            ret_b = 0;
            tmp.x = -pk->nb.x;
            tmp.y = -pk->nb.y;
            tmp.z = -pk->nb.z;
            if (pk->type == 10) {
                func_80101CC0(p0, &pk->p, &pk->c, &pk->nb);  /* the N64 code passes c, not tmp */
                ret_b = 2;
                D_8016BE50 = k91_6;
                p0->score += D_8016BE48->f758;
            } else {
                func_80101474(p0, &pk->p, &pk->c, &pk->nb);
                p0->score += 100;
                if (D_8016BE48->f744 == 1 && D_8016BE48->f748 == 0) {
                    ret_b = 1;
                    p0->score += 500;
                    D_8016BE4C = k91_6;
                }
            }
            D_8016BE48->f744--;
            switch (ret_b) {
            case 0:
                func_8013C178(n);
                break;
            case 1:
                func_8005CFE0(134, 0);
                func_8013C718(11, pk, n);
                break;
            case 2:
                func_8005CFE0(135, 0);
                func_8013C718(12, pk, n);
                break;
            }
            if (ret_b == 0) {
                continue;
            }
        }
        d.x = pk->p.x - p0->pos.x;
        d.y = pk->p.y - p0->pos.y;
        d.z = pk->p.z - p0->pos.z;
        if ((f32)(D_80090EA0.rad * D_80090EA0.rad * 2) < d.x * d.x + d.y * d.y + d.z * d.z) {
            if (pk->type != 11 && pk->type != 12) {
                D_8016BE48->f744--;
                D_8016BE48->f748++;
            }
            func_8013C178(n);
            continue;
        }
        cur = pk->p;
        old = cur;
        if (pk->trk.i4 >= 0 && pk->trk.i6 >= 0) {
            if (p0->trk.i4 >= 0 && pk->trk.h84[0] == p0->trk.h84[0]) {
                sel = 0;
                on = 1;
            } else if (!(p0->trk.i6 >= 0 && pk->trk.h84[1] == p0->trk.h84[1])) {
                sel = 0;
                if (pk->trk.h84[0] >= pk->trk.h84[1]) {
                    sel = 1;
                    on = 0;
                } else {
                    on = 0;
                }
            } else {
                sel = 1;
                on = 1;
            }
        } else {
            sel = pk->trk.idx;
            on = 1;
            if (p0->trk.i4 >= 0 && pk->trk.h84[sel] == p0->trk.h84[0]) {
            } else if (!(p0->trk.i6 >= 0 && pk->trk.h84[sel] == p0->trk.h84[1])) {
                on = 0;
            } else {
            }
        }
        if (pk->type == 11 || pk->type == 12) {
            g.x = pk->p.x - D_80090EA0.pos.x;
            g.y = pk->p.y - D_80090EA0.pos.y;
            g.z = pk->p.z - D_80090EA0.pos.z;
            cf = &(&D_80090EA0)->fwd;
            if (g.x * cf->x + g.y * cf->y + g.z * cf->z < -1024.0f) {
                func_8013C178(n);
                continue;
            }
        } else if (pk->fC >= 0.0f) {
            if (16.0f < D_80170880[0].f398.x * D_80170880[0].trk.c[D_80170880[0].trk.idx].x + D_80170880[0].f398.y * D_80170880[0].trk.c[D_80170880[0].trk.idx].y + D_80170880[0].f398.z * D_80170880[0].trk.c[D_80170880[0].trk.idx].z
                && D_80170880[0].f398.x * D_80170880[0].fwd.x + D_80170880[0].f398.y * D_80170880[0].fwd.y + D_80170880[0].f398.z * D_80170880[0].fwd.z > 0.0f) {
                f32 dd_b;
                cf = &(&D_80090EA0)->fwd;
                g.x = pk->p.x - D_80090EA0.pos.x;
                g.y = pk->p.y - D_80090EA0.pos.y;
                g.z = pk->p.z - D_80090EA0.pos.z;
                dd_b = g.x * cf->x + g.y * cf->y + g.z * cf->z;
                if ((dd_b < 0.0f && on == 0) || dd_b < -4096.0f) {
                    pk->p = D_801602F0;
                    pk->c = D_801602FC;
                    pk->nb = D_80160308;
                    pk->v = D_80160314;
                    func_8013BEC0(n);
                    p0[n + 1].f588 = 3;
                    p0[n + 1].f558 = k91_6;
                    pk->f14 = 0.0f;
                    pk->trk = p0->trk;
                    pk->c = pk->trk.c[pk->trk.idx];
                    pk->p = pk->trk.a[pk->trk.idx];
                    pk->nb = pk->trk.b[pk->trk.idx];
                    pk->nb.x = -pk->nb.x;
                    pk->nb.y = -pk->nb.y;
                    pk->nb.z = -pk->nb.z;
                    func_80056788(&pk->nb.x, &pk->nb.y, &pk->nb.z);
                    func_800F1604(&pk->trk, &pk->p, &n3);
                    pk->v = D_80160314;
                    cur = pk->p;
                    old = cur;
                    d.x = pk->p.x - p0->pos.x;
                    d.y = pk->p.y - p0->pos.y;
                    d.z = pk->p.z - p0->pos.z;
                    pk->f18 = k93_11;
                }
            }
        }
        n3 = pk->trk.b[sel];
        func_80056788(&n3.x, &n3.y, &n3.z);
        h = a = 256.0f;
        lim = 1280.0f;
        if (pk->fC >= 0.0f && pk->f18 == 0) {
            t = pk->fC * 0.00027777778f;
            w = 1.0f - t * t;
            if (!(w >= 0.0f)) {
                w = 0.0f;
            }
        } else {
            w = 1.0f;
        }
        switch (pk->type) {
        case 1:
        case 4:
            amp = pk->f8;
            off = 64.0f;
            break;
        case 2:
            off = 64.0f;
            amp = func_8007B5A8(D_80091E74 * 0.015625f + pk->f8);
            break;
        case 3:
        case 5:
        case 7:
            off = 64.0f;
            amp = func_8007B5A8(D_80091E74 * 0.03125f + pk->f8);
            break;
        case 6:
            amp = pk->f8;
            off = func_8007B5A8(D_80091E74 * 0.0625f) * 64.0f + 128.0f;
            break;
        case 8:
            f = 0.020833334f;
            amp = func_8007B5A8(D_80091E74 * f + pk->f8);
            off = func_80079DB8(D_80091E74 * f + pk->f8) * 80.0f + 144.0f;
            break;
        case 9:
            amp = func_8007B5A8(D_80091E74 * 0.0625f + pk->f8);
            if (func_8007B5A8(D_80091E74 * 0.0625f + pk->f8) >= 0.0f) {
                off = func_8007B5A8(D_80091E74 * 0.0625f + pk->f8) * 64.0f + 64.0f;
            } else {
                off = -func_8007B5A8(D_80091E74 * 0.0625f + pk->f8) * 64.0f + 64.0f;
            }
            lim = 2048.0f;
            break;
        case 10:
            amp = func_8007B5A8(pk->f8);
            w = 0.0f;
            lim = func_8007B5A8(D_80091E74 * 0.025f) * 512.0f + 2048.0f;
            off = func_8007B5A8(D_80091E74 * 0.041666668f) * 80.0f + 176.0f;
            if (pk->fC < 1200.0f) {
                w = 1.0f;
            }
            pk->f8 += (func_8007B5A8(D_80091E74 * 0.02f) + 1.0f) * 0.020833334f;
            break;
        case 11:
        case 12:
            a = 1024.0f;
            amp = 0.0f;
            off = 80.0f;
            w = amp;
            h = w;
            break;
        default:
            continue;
        }
        if (pk->fC < 120.0f || pk->f18 != 0) {
            if (!(!(pk->fC <= 0.0f) && pk->f18 == 0)) {
                k = 1.0f;
            } else {
                k = (120.0f - pk->fC) * 0.008333334f;
            }
            s = k * 256.0f;
            q = 1.0f - k;
            /* as on the N64: amp is scaled down and w blended up (the draft had the two the other way round) */
            amp *= q;
            h = h * q + s;
            a = a * q + s;
            lim = lim * q - k * 1024.0f;
            w = w * q + k;
        }
        if (pk->type != 11 && pk->type != 12) {
            k = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) * 0.0013020834f;
            if (k < 1.0f) {
                off = off * k + (1.0f - k) * 384.0f;
            }
        }
        if (on != 0 && D_8016BE48->f748 == 0) {
            dd = lim - (d.x * pk->trk.c[sel].x + d.y * pk->trk.c[sel].y + d.z * pk->trk.c[sel].z);
            if (pk->fC >= 0.0f && pk->f18 == 0) {
                if (dd < 32.0f) {
                    dd = 32.0f;
                }
                if (128.0f < dd) {
                    dd = 128.0f;
                }
            }
            h = h * (1.0f - w) + dd * w;
        }
        if (!(pk->fC >= 0.0f)) {
            pk->f14 = h;
        } else if (pk->f18 == 0) {
            pk->f14 = pk->f14 * 0.99f + h * 0.01f;
        } else {
            pk->f14 = h;
        }
        d = pk->trk.a[sel];
        d.x += pk->trk.c[sel].x * a;
        d.y += pk->trk.c[sel].y * a;
        d.z += pk->trk.c[sel].z * a;
        if (amp < 0.0f) {
            f = pk->trk.f7C;
        } else {
            f = pk->trk.f78;
        }
        amp = amp * f * 0.8f;
        do {
            d.x = d.x + pk->trk.d[sel].x * amp - n3.x * off;
            d.y = d.y + pk->trk.d[sel].y * amp - n3.y * off;
        } while (0);
        d.z = d.z + pk->trk.d[sel].z * amp - n3.z * off;
        e.x = d.x - cur.x;
        e.y = d.y - cur.y;
        e.z = d.z - cur.z;
        func_80056788(&e.x, &e.y, &e.z);
        d.x = e.x * pk->f14;
        d.y = e.y * pk->f14;
        d.z = e.z * pk->f14;
        if (pk->fC >= 0.0f && pk->f18 == 0) {
            d.x = pk->v.x * 0.95f + d.x * 0.05f;
            d.y = pk->v.y * 0.95f + d.y * 0.05f;
            d.z = pk->v.z * 0.95f + d.z * 0.05f;
        }
        cur.x += d.x;
        cur.y += d.y;
        cur.z += d.z;
        func_800FDA98(&old, &cur, 64, &res);
        pk->p = cur;
        func_800F1604(&pk->trk, &cur, &n3);
        n3.x = -n3.x;
        n3.y = -n3.y;
        n3.z = -n3.z;
        func_80056788(&n3.x, &n3.y, &n3.z);
        dd = e.x * n3.x + e.y * n3.y + e.z * n3.z;
        e.x -= n3.x * dd;
        e.y -= n3.y * dd;
        e.z -= n3.z * dd;
        pk->c = e;
        dd = (e.x * pk->trk.d[sel].x + e.y * pk->trk.d[sel].y + e.z * pk->trk.d[sel].z) * -2.0f;
        n3.x += pk->trk.d[sel].x * dd;
        n3.y += pk->trk.d[sel].y * dd;
        n3.z += pk->trk.d[sel].z * dd;
        func_80056788(&n3.x, &n3.y, &n3.z);
        pk->nb.x = n3.x;
        pk->nb.y = n3.y;
        pk->nb.z = n3.z;
        pk->v.x = pk->p.x - old.x;
        pk->v.y = pk->p.y - old.y;
        pk->v.z = pk->p.z - old.z;
        if (pk->f18 != 0) {
            pk->f18--;
        } else if (pk->fC < 0.0f) {
            if (p0->fwd.x * p0->trk.c[p0->trk.idx].x + p0->fwd.y * p0->trk.c[p0->trk.idx].y + p0->fwd.z * p0->trk.c[p0->trk.idx].z > 0.0f) {
                pk->fC += 1.0f;
            }
        } else {
            pk->fC += pk->f10;
        }
        if (pk->fC > 0.0f && pk->f18 == 0 && pk->type != 11 && pk->type != 12) {
            func_8013BEC0(n);
            pk->f104 = &pk->trk;
            if (pk->type == 10) {
                pk->g = 96;
                pk->r = 0;
                pk->b = k91_6;
                pk->fEC = 1000000.0f;
            } else {
                pk->r = D_801602A8[(D_8016BE48->f738 * 3) % 18];
                pk->g = D_801602A8[(D_8016BE48->f738 * 3 + 1) % 18];
                pk->b = D_801602A8[(D_8016BE48->f738 * 3 + 2) % 18];
                pk->fEC = 250000.0f;
            }
            pk->fE0 = pk->p;
            pk->f100 = 0;
            func_800EED20(pk->fD4);
        }
    }
    for (n = 0; n < 7; n++) {
        pk = &D_8016BE48->pk[n];
        if (pk->type != 0 && pk->type != 11 && pk->type != 12 && pk->fC > 0.0f && pk->f18 == 0) {
            func_8013D554(pk, n + 1);
        }
    }
    do {
        func_8013D0CC();
        m = D_8016BE48;
        if (m->f744 <= 0 && D_80091E74 >= 781) {
            if (m->f74C != 0) {
                if (m->f750 == 0) {
                    if (m->f748 != 0) {
                        m->f740 = 0;
                    } else {
                        m->f73C++;
                        m->f740++;
                    }
                }
                if (D_8016BE48->f754 > 0) {
                    func_8013C504(10, PC_ARG_AS(s32, f32, D_8016BE48->f75C), PC_ARG_AS(s32, f32, 0), -60, 1.0f);
                    D_8016BE48->f750 = 1;
                    D_8016BE48->f748 = 0;
                    D_8016BE48->f754--;
                } else {
                    D_8016BE48->f74C = 0;
                }
            }
            if (D_8016BE48->f744 <= 0) {
                if (16.0f < D_80170880[0].f398.x * D_80170880[0].trk.c[D_80170880[0].trk.idx].x + D_80170880[0].f398.y * D_80170880[0].trk.c[D_80170880[0].trk.idx].y + D_80170880[0].f398.z * D_80170880[0].trk.c[D_80170880[0].trk.idx].z
                    && D_80170880[0].f398.x * D_80170880[0].fwd.x + D_80170880[0].f398.y * D_80170880[0].fwd.y + D_80170880[0].f398.z * D_80170880[0].fwd.z > 0.0f) {
                    func_8013C8FC();
                }
            }
        }
        x_442 = D_8016BE4C - 2;
        if (x_442 < 0) {
            x_442 = 0;
        }
        D_8016BE4C = x_442;
        x = D_8016BE50 - 2;
        if (x < 0) {
            x = 0;
        }
        D_8016BE50 = x;
    } while (0);
}
