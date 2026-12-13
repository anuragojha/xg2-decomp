/* CC_FLAGS: -fforce-addr */
typedef struct { s32 x, y, z; s16 nx, ny, nz; u16 f12; u16 f14; u16 flags; u16 next; u8 pad1A[0x1E]; } TN;
typedef struct { u8 pad[56]; TN *P32 n; } S2;
typedef struct { u8 pad[8]; S2 *P32 s; } S1;
typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; s16 f84[2]; } TP;
typedef struct {
    Vec3f f0;
    s32 *P32 fC;
    Vec3f f10;
    Vec3f f1C;
    Vec3f f28;
    Vec3f f34;
    Vec3f f40;
    s32 f4C;
    f32 f50;
    u8 pad54[0xD0 - 0x54];
    Vec3f fD0;
    u8 padDC[0x124 - 0xDC];
    Vec3f f124;
    u8 pad130[0x15C - 0x130];
    Vec3f f15C;
    u8 pad168[0x298 - 0x168];
    Vec3f f298;
    u8 pad2A4[0x2DC - 0x2A4];
    f32 f2DC;
    u8 pad2E0[0x3B0 - 0x2E0];
    TP trk;
    u8 pad438[0x450 - 0x438];
    s32 f450;
    u8 pad454[0x560 - 0x454];
    s32 f560;
    u8 pad564[0x574 - 0x564];
    s32 f574;
    u8 pad578[0x580 - 0x578];
    f32 f580;
    u8 pad584[0x5A4 - 0x584];
    s32 f5A4;
} PR;
typedef struct {
    Vec3f eye;
    Vec3f at;
    Vec3f up;
    Vec3f vel;
    u8 pad30[0xC0 - 0x30];
    Vec3f dlt;
    f32 fCC;
    PR *P32 pr;
    u8 fD4[4];
    u8 padD8[4];
    u8 fDC[8];
    s32 fE4[8];
    s32 f104[8];
    u8 f124[0x20];
    f32 f144;
    u8 pad148[4];
    TP trk;
    u8 pad1D4[0x1DC - 0x1D4];
    s32 mode;
    s32 f1E0;
    s32 f1E4;
    Vec3f f1E8;
    f32 f1F4;
    f32 f1F8;
    Vec3f f1FC;
    Vec3f f208;
    s32 f214;
    u8 pad218[4];
    f32 f21C;
} CAM;
typedef struct { u8 pad0[0x140]; Vec3f f140; u8 pad14C[0x258 - 0x14C]; Vec3f f258; u8 pad264[0x298 - 0x264]; Vec3f f298; u8 pad2A4[6]; s16 f2AA; } OB;
typedef struct { u8 pad[0x12]; u16 btn; s8 x; s8 y; } PAD;
typedef struct { u16 btn; s8 x; s8 y; u8 err; u8 pad; } CP;
typedef struct { u8 pad[0x38]; } HIT;
typedef struct { f32 m[16]; } MTX;

extern S1 *P32 D_8017CCB8;
extern OB *P32 D_8018D330;
extern PAD D_80192840;
extern CP D_8017CA08[];
extern s32 D_80174C10, D_80173BC8, D_80091968, D_8017C958, D_80091E5C, D_80091FD0, D_80092B88;
#ifdef TARGET_PC
s32 xg2_look_bits(void); /* port/src/menu.cpp: the look cheats that are Graphics options on PC, as their bits */
#define D_80092B88 (D_80092B88 | xg2_look_bits()) /* (this file only reads it) */
#endif
extern u32 D_80184580;
extern s32 D_8017CC58;
extern f32 D_800B2A4C, D_800B2A50;
extern u8 D_800B2A30[];
#ifdef TARGET_PC
/* port/src/menu.cpp: Advanced > Race Camera: Improved (never in a replay test or while paused here:
   D_80174C10) */
s32 xg2_improved_camera(void);
f32 xg2_cam_extra(s32 player); /* zoom past the N64's farthest, 0..1 (Improved only) */
/* Advanced > Race Camera's sliders: 0 Side Pull, 1 Zoomed-Out Follow (1: as tuned, 0: the N64's, up to 2), 2 Track
   Look-Ahead (1: the N64's, 0: none) */
f32 xg2_cam_tune(s32 which);
#define XG2_IMPROVED (D_80174C10 == 0 && xg2_improved_camera())
#endif
float sqrtf(float);
float fabsf(float);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_8007A9C8(MTX *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_8007B178(MTX *, f32, f32, f32, f32);
f32 func_8007B5A8(f32);
void func_80097AC0(CAM *);
s32 func_80097DF4(CAM *);
s32 func_800AE614(s32);
s32 func_800F1604(TP *t, Vec3f *p, Vec3f *out);
void func_800F1D3C(CAM *, TP *);
void func_800FDA98(Vec3f *, Vec3f *, s32, HIT *);
void func_80132C60(CAM *, void *, s32);
void func_80137228(CAM *);

#define MINF(a, b) ((a) <= (b) ? (a) : (b))

void func_80097F10(CAM * P32 cam, void * P32 init) {  /* (every caller passes these two) */
    s32 k141_3;
    Vec3f pad;
    Vec3f old;
    Vec3f p;
    Vec3f d;
    Vec3f s;
    Vec3f w;
    Vec3f r;
    Vec3f u;
    Vec3f f;
    HIT hit;
    Vec3f neg;
    Vec3f fr;
    Vec3f bk;
    MTX mt;
    f32 tx;
    PR *pr;
    TN *nodes;
    s32 i, j, a, nx, cnt, flip, lim, mode, fl;
    f32 k, g, h, ax, ay, az, dist, l;
    f32 kk, hh, ex, ey, ez;

    f32 q_696;
    Vec3f * vp;
    flip = 0;
    lim = 500;
    if (D_80174C10 == 0) {
        cam->f214 = 0;
    }
    pr = cam->pr;
    mode = cam->mode;
    fr.x = (pr->f28.x + pr->f10.x) * 0.5f;
    fr.y = (pr->f28.y + pr->f10.y) * 0.5f;
    fr.z = (pr->f28.z + pr->f10.z) * 0.5f;
    bk.x = (pr->f34.x + pr->f1C.x) * 0.5f;
    bk.y = (pr->f34.y + pr->f1C.y) * 0.5f;
    bk.z = (pr->f34.z + pr->f1C.z) * 0.5f;
    if (D_80173BC8 == 0) {
        k141_3 = 300;
        for (i = 0; i < D_80091968; i++) {
            if (cam->fDC[i] != 0 || (cam->fD4[i] != 0 && cam->fE4[i] > 0)) {
                cam->fE4[i]++;
                cam->f104[i] = 0;
                if (D_8017C958 != 0) {
                    cam->f124[i] = (192 - cam->f124[i] >= 16) ? cam->f124[i] + 16 : 192;
                } else if (cam->fE4[i] < 150) {
                    cam->f124[i] = (192 - cam->f124[i] >= 16) ? cam->f124[i] + 16 : 192;
                } else {
                    cam->f124[i] = (cam->f124[i] >= 16) ? cam->f124[i] - 16 : 0;
                }
            } else if (cam->f104[i] < k141_3) {
                cam->f104[i]++;
                if (cam->fE4[i] > 0 && cam->fE4[i] < 150) {
                    cam->fE4[i]--;
                }
                cam->f124[i] = (cam->f124[i] >= 16) ? cam->f124[i] - 16 : 0;
            } else {
                cam->f104[i]++;
                cam->fE4[i] = 0;
                cam->f124[i] = 0;
            }
        }
    }
    if (pr->f450 != 0 && pr->f5A4 == 0) {
        cam->dlt.x = 0.0f;
        cam->dlt.y = 0.0f;
        cam->dlt.z = 0.0f;
        return;
    }
    neg.x = -cam->eye.x;
    neg.y = -cam->eye.y;
    neg.z = -cam->eye.z;
    if (pr->f574 != 0) {
        mode = 2;
    }
    cam->f1E4 = 0;
    switch (mode) {
    case 0:
        if (D_80174C10 != 0 && cam->f214 == 0) {
            break;
        }
        old.x = cam->eye.x;
        old.y = cam->eye.y;
        old.z = cam->eye.z;
        d.x = fr.x - bk.x;
        d.y = fr.y - bk.y;
        d.z = fr.z - bk.z;
        p.x = pr->f40.x;
        p.y = pr->f40.y;
        p.z = pr->f40.z;
        func_80057B74(&d, &p, &r);
        d.x = cam->at.x - cam->eye.x;
        d.y = cam->at.y - cam->eye.y;
        d.z = cam->at.z - cam->eye.z;
        func_80057B74(&r, &d, &f);
        func_80056788(&f.x, &f.y, &f.z);
        if (init != 0) {
            cam->up.x = f.x - pr->f298.x * 4.0f;
            cam->up.y = f.y - pr->f298.y * 4.0f;
            cam->up.z = f.z - pr->f298.z * 4.0f;
        } else {
            cam->up.x += (f.x - pr->f298.x * 4.0f - cam->up.x) * 0.06f;
            cam->up.y += (f.y - pr->f298.y * 4.0f - cam->up.y) * 0.06f;
            cam->up.z += (f.z - pr->f298.z * 4.0f - cam->up.z) * 0.06f;
        }
        r.x = cam->up.x;
        r.y = cam->up.y;
        r.z = cam->up.z;
        func_80056788(&r.x, &r.y, &r.z);
        func_80057B74(&d, &r, &u);
        func_80056788(&u.x, &u.y, &u.z);
        g = u.x * f.x + u.y * f.y + u.z * f.z;
        cam->at.x = ((fr.x - bk.x) * 0.5f + bk.x + r.x * 70.0f) - u.x * g * 8.0f;
        cam->at.y = ((fr.y - bk.y) * 0.5f + bk.y + r.y * 70.0f) - u.y * g * 8.0f;
        cam->at.z = ((fr.z - bk.z) * 0.5f + bk.z + r.z * 70.0f) - u.z * g * 8.0f;
        u.x = fr.x - bk.x;
        u.y = fr.y - bk.y;
        u.z = fr.z - bk.z;
        func_80056788(&u.x, &u.y, &u.z);
        a = pr->trk.n[pr->trk.idx];
        nodes = D_8017CCB8->s->n;
        cnt = 0;
        d.x = 0.0f;
        d.y = 0.0f;
        d.z = 0.0f;
        if (D_8017C958 == 0 && cam->f1E0 == 0 && D_800B2A30[pr->f560 + D_80091E5C * 4] == 0) {
            fl = D_80091FD0;
            for (j = 0; j < 24; j++) {
                nx = nodes[a].next;
                if (nx != a) {
                    if (((s16)(nodes[a].flags & nodes[nx].flags) >> 2) & fl) {
                        break;
                    }
                    if ((nodes[a].flags >> 2) == 0 && (fl & 1)) {
                        a = nx;
                    }
                }
                nx = nodes[a + 1].next;
                if (nx & 0x8000) {
                    a = nx & 0x7FFF;
                    if (a == 0) {
                        break;
                    }
                } else {
                    a++;
                }
                d.x += nodes[a].x;
                cnt++;
                d.y += nodes[a].y;
                d.z += nodes[a].z;
            }
            lim = func_80097DF4(cam);
        }
        if (cnt > 0) {
            d.x = d.x / cnt;
            d.y = d.y / cnt;
            d.z = d.z / cnt;
            d.x = d.x - (fr.x + bk.x) * 0.5f;
            d.y = d.y - (fr.y + bk.y) * 0.5f;
            d.z = d.z - (fr.z + bk.z) * 0.5f;
            func_80056788(&d.x, &d.y, &d.z);
            if (init != 0) {
                cam->f1E8 = d;
            } else if (D_80174C10 == 0) {
                cam->f1E8.x = cam->f1E8.x * 0.95f + d.x * 0.05f;
                cam->f1E8.y = cam->f1E8.y * 0.95f + d.y * 0.05f;
                cam->f1E8.z = cam->f1E8.z * 0.95f + d.z * 0.05f;
                cam->f21C = cam->f21C * 0.8f + lim * 0.2f;
            }
            if (D_80184580 == 14) {
                do {
                    g = 0.03125f;
                } while (0);
                g = cnt * (cam->f1F8 * g);
            } else {
                g = 0.015625f;
                g = cnt * (cam->f1F8 * g);
            }
            if (D_80174C10 == 0) {
                if (!(cam->f1F4 < g)) {
                    cam->f1F4 = g;
                } else if (init == 0) {
                    cam->f1F4 = MINF(cam->f1F4 + 0.01f, g);
                } else {
                    cam->f1F4 = g;
                }
            }
            g = u.x * pr->trk.c[pr->trk.idx].x + u.y * pr->trk.c[pr->trk.idx].y + u.z * pr->trk.c[pr->trk.idx].z;
            if (g > 0.0f) {
                g = g * cam->f1F4;
#ifdef TARGET_PC
                if (xg2_improved_camera()) {
                    g *= xg2_cam_tune(2);
                }
#endif
                h = 1.0f - g;
                u.x = u.x * h + cam->f1E8.x * g;
                do {
                    u.y = u.y * h + cam->f1E8.y * g;
                    u.z = u.z * h + cam->f1E8.z * g;
                    func_80056788(&u.x, &u.y, &u.z);
                } while (0);
            }
        } else {
            cam->f1E8.x = 0.0f;
            cam->f1E8.y = 0.0f;
            cam->f1E8.z = 0.0f;
            cam->f1F4 = 0.0f;
        }
        d.x = cam->up.x;
        d.y = cam->up.y;
        d.z = cam->up.z;
        func_80057B74(&d, &u, &r);
        func_80057B74(&r, &u, &f);
        func_80056788(&f.x, &f.y, &f.z);
        kk = -14.0f - cam->f1F8 * 120.0f;
        hh = -280.0f - cam->f1F8 * 160.0f;
#ifdef TARGET_PC
        if (xg2_improved_camera()) { /* past the N64's farthest: further back and a little higher (paused too) */
            f32 xz = xg2_cam_extra(pr->f560);
            kk -= xz * 110.0f;
            hh -= xz * 320.0f;
        }
#endif
        if ((D_80092B88 & 0x400) && *pr->fC != 0) {
            if (D_8017C958 == 0) {
                hh *= 1.4f;
                kk *= 1.1f;
            }
        }
        switch (D_800B2A30[pr->f560 + D_80091E5C * 4]) {
        case 0:
            break;
        case 1:
        case 3:
            kk *= 0.25f;
        case 2:
            hh *= 1.33f;
            break;
        }
        if (kk < 180.0f - cam->f21C) {
            kk = 180.0f - cam->f21C;
        }
        ax = f.x * kk + u.x * hh;
        ay = f.y * kk + u.y * hh;
        pad.x = cam->eye.x;
        pad.y = cam->eye.y;
        pad.z = cam->eye.z;
        d.x = cam->at.x - cam->eye.x;
        d.y = cam->at.y - cam->eye.y;
        az = f.z * kk + u.z * hh;
        d.z = cam->at.z - cam->eye.z;
        func_80056788(&d.x, &d.y, &d.z);
        p.x = cam->at.x + ax - cam->eye.x;
        p.y = cam->at.y + ay - cam->eye.y;
        p.z = cam->at.z + az - cam->eye.z;
        if (D_80174C10 != 0) {
            if (init != 0 || cam->f1E0 != 0) {
                cam->f208.x = 0.0f;
                cam->f208.y = 0.0f;
                cam->f208.z = 0.0f;
            }
            cam->eye.x = cam->eye.x * 0.9f + (cam->at.x + ax + cam->f208.x) * 0.1f;
            cam->eye.y = cam->eye.y * 0.9f + (cam->at.y + ay + cam->f208.y) * 0.1f;
            cam->eye.z = cam->eye.z * 0.9f + (cam->at.z + az + cam->f208.z) * 0.1f;
        } else {
            cam->vel.x += p.x * 0.043f;
            cam->vel.y += p.y * 0.043f;
            cam->vel.z += p.z * 0.043f;
            cam->eye.x += cam->vel.x;
            cam->eye.y += cam->vel.y;
            cam->eye.z += cam->vel.z;
            cam->vel.x *= 0.8f;
            cam->vel.y *= 0.8f;
            cam->vel.z *= 0.8f;
            cam->vel.x += (cam->pr->fD0.x - cam->vel.x * 0.85f) * 0.44f;
            cam->vel.y += (cam->pr->fD0.y - cam->vel.y * 0.85f) * 0.44f;
            cam->vel.z += (cam->pr->fD0.z - cam->vel.z * 0.85f) * 0.44f;
            cam->f208.x = cam->eye.x - cam->at.x - ax;
            cam->f208.y = cam->eye.y - cam->at.y - ay;
            cam->f208.z = cam->eye.z - cam->at.z - az;
        }
#ifdef TARGET_PC
        if (XG2_IMPROVED && init == 0 && cam->f1E0 == 0) {
            /* Improved: the spring above as ever (its smoothing, up and down too), then the part of its lag
               that is sideways to the bike's heading pulled back each tick, so it doesn't hang off to the
               side, and the lag behind trimmed the farther out it is zoomed. ks / kb: how much of each is kept */
            f32 z = cam->f1F8 + xg2_cam_extra(pr->f560);
            f32 ks, kb, e, n;
            Vec3f s, w;
            if (z < 0.0f) {
                z = 0.0f;
            }
            ks = 1.0f - (0.12f + z * 0.08f) * xg2_cam_tune(0);
            kb = 1.0f - z * 0.04f * xg2_cam_tune(1);
            s = r;
            n = sqrtf(s.x * s.x + s.y * s.y + s.z * s.z);
            w = u;
            e = sqrtf(w.x * w.x + w.y * w.y + w.z * w.z);
            if (n > 0.0001f && e > 0.0001f) {
                s.x /= n;
                s.y /= n;
                s.z /= n;
                w.x /= e;
                w.y /= e;
                w.z /= e;
                e = (cam->eye.x - cam->at.x - ax) * s.x + (cam->eye.y - cam->at.y - ay) * s.y +
                    (cam->eye.z - cam->at.z - az) * s.z;
                cam->eye.x -= s.x * e * (1.0f - ks);
                cam->eye.y -= s.y * e * (1.0f - ks);
                cam->eye.z -= s.z * e * (1.0f - ks);
                e = cam->vel.x * s.x + cam->vel.y * s.y + cam->vel.z * s.z;
                cam->vel.x -= s.x * e * (1.0f - ks);
                cam->vel.y -= s.y * e * (1.0f - ks);
                cam->vel.z -= s.z * e * (1.0f - ks);
                e = (cam->eye.x - cam->at.x - ax) * w.x + (cam->eye.y - cam->at.y - ay) * w.y +
                    (cam->eye.z - cam->at.z - az) * w.z;
                cam->eye.x -= w.x * e * (1.0f - kb);
                cam->eye.y -= w.y * e * (1.0f - kb);
                cam->eye.z -= w.z * e * (1.0f - kb);
                cam->f208.x = cam->eye.x - cam->at.x - ax;
                cam->f208.y = cam->eye.y - cam->at.y - ay;
                cam->f208.z = cam->eye.z - cam->at.z - az;
            }
        }
#endif
        if (init != 0 || cam->f1E0 != 0) {
            cam->eye.x = cam->at.x + ax;
            cam->eye.y = cam->at.y + ay;
            cam->eye.z = cam->at.z + az;
            cam->vel.x = cam->pr->fD0.x;
            cam->vel.y = cam->pr->fD0.y;
            cam->vel.z = cam->pr->fD0.z;
        }
        d.x = cam->eye.x - cam->at.x;
        d.y = cam->eye.y - cam->at.y;
        d.z = cam->eye.z - cam->at.z;
        dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        d.x = d.x / dist;
        d.y = d.y / dist;
        d.z = d.z / dist;
        if (dist < 300.0f) {
            f32 l_b;
            l_b = 1.0f - dist * 0.0033333334f;
            dist = dist + l_b * l_b * 256.0f;
            cam->eye.x = cam->at.x + d.x * dist;
            cam->eye.y = cam->at.y + d.y * dist;
            cam->eye.z = cam->at.z + d.z * dist;
        }
        p.x = cam->eye.x;
        p.y = cam->eye.y;
        p.z = cam->eye.z;
        func_800F1604(&cam->trk, &p, &d);
        if (cam->trk.f84[cam->trk.idx] != pr->trk.f84[pr->trk.idx]) {
            s32 i_b;
            s32 j_b;
            i_b = cam->trk.f84[cam->trk.idx ^ 1];
            j_b = pr->trk.f84[pr->trk.idx ^ 1];
            if (cam->trk.n[cam->trk.idx ^ 1] == -1) {
                i_b = -1;
            }
            if (pr->trk.n[pr->trk.idx ^ 1] == -1) {
                j_b = -2;
            }
            flip = 0;
            if (cam->trk.f84[cam->trk.idx] != j_b && i_b != pr->trk.f84[pr->trk.idx]) {
                flip = 1;
                if (i_b == j_b) {
                    flip = 0;
                } else {
                    cam->eye.x = cam->at.x + ax;
                    cam->eye.y = cam->at.y + ay;
                    cam->eye.z = cam->at.z + az;
                    cam->trk = pr->trk;
                }
            }
        }
        func_800F1D3C(cam, &cam->trk);
        p.x = pr->f0.x - cam->eye.x;
        p.y = pr->f0.y - cam->eye.y;
        p.z = pr->f0.z - cam->eye.z;
        dist = sqrtf(p.x * p.x + p.y * p.y + p.z * p.z);
        if (init == 0 && cam->f1E0 == 0 && flip == 0 && dist < 900.0f) {
            p.x = cam->eye.x;
            p.y = cam->eye.y;
            p.z = cam->eye.z;
            func_800FDA98(&old, &p, 50, &hit);
            p.x = p.x - cam->eye.x;
            p.y = p.y - cam->eye.y;
            p.z = p.z - cam->eye.z;
            if (sqrtf(p.x * p.x + p.y * p.y + p.z * p.z) < 100.0f) {
                if (D_80174C10 == 0) {
                    cam->vel.x += p.x;
                    cam->vel.y += p.y;
                    cam->vel.z += p.z;
                }
                cam->eye.x += p.x;
                cam->eye.y += p.y;
                cam->eye.z += p.z;
            }
        }
        goto done;
    case 1:
        if (D_80174C10 != 0 && cam->f214 == 0) {
            break;
        }
        if (D_8017C958 != 0) {
            f32 ax_b;
            f32 ay_b;
            f32 az_b;
            f = pr->f40;
            f.y += 1.5f;
            func_800567DC(&f.x, &f.y, &f.z);
            cam->up.x += (f.x - cam->up.x) * 0.25f;
            cam->up.y += (f.y - cam->up.y) * 0.25f;
            cam->up.z += (f.z - cam->up.z) * 0.25f;
            ax_b = fr.x - bk.x;
            ay_b = fr.y - bk.y;
            az_b = fr.z - bk.z;
            d.x = ax_b;
            d.y = ay_b;
            d.z = az_b;
            if (*pr->fC == 0) {
                f32 k_b;
                f32 g_b;
                k_b = func_8007B5A8(pr->f50 * 3.1415927f / func_800AE614(pr->f4C) * 0.0078125f) * pr->f580 * 0.0125f + 100.0f;
                g_b = 100.0f - k_b;
                p.x = 2.0f * fr.x * 0.33333334f + bk.x * 0.33333334f + f.x * k_b;
                p.y = 2.0f * fr.y * 0.33333334f + bk.y * 0.33333334f + f.y * k_b;
                p.z = 2.0f * fr.z * 0.33333334f + bk.z * 0.33333334f + f.z * k_b;
                d.x = p.x + d.x + f.x * g_b;
                d.y = p.y + d.y + f.y * g_b;
                d.z = p.z + d.z + f.z * g_b;
            } else {
                p.x = 2.0f * fr.x * 0.33333334f + bk.x * 0.33333334f + f.x * 60.0f;
                p.y = 2.0f * fr.y * 0.33333334f + bk.y * 0.33333334f + f.y * 60.0f;
                p.z = 2.0f * fr.z * 0.33333334f + bk.z * 0.33333334f + f.z * 60.0f;
                tx = f.x * 10.0f;
                d.x = p.x + ax_b - tx;
                d.y = p.y + ay_b - tx;
                d.z = p.z + az_b - tx;
            }
            if (init != 0) {
                cam->eye.x = p.x;
                cam->eye.y = p.y;
                cam->eye.z = p.z;
                cam->at.x = d.x;
                cam->at.y = d.y;
                cam->at.z = d.z;
            } else {
                cam->at.x -= cam->eye.x;
                cam->at.y -= cam->eye.y;
                cam->at.z -= cam->eye.z;
                d.x = d.x - p.x;
                d.y = d.y - p.y;
                d.z -= p.z;
                r.x = p.x - cam->eye.x;
                r.y = p.y - cam->eye.y;
                r.z = p.z - cam->eye.z;
                g = r.x * f.x + r.y * f.y + r.z * f.z;
                r.x = r.x - f.x * g;
                r.y = r.y - f.y * g;
                r.z = r.z - f.z * g;
                cam->eye.x += r.x * 0.5f;
                cam->eye.y += r.y * 0.5f;
                cam->eye.z += r.z * 0.5f;
                cam->eye.x += f.x * g * 0.1f;
                cam->eye.y += f.y * g * 0.1f;
                cam->eye.z += f.z * g * 0.1f;
                r.x = d.x - cam->at.x;
                r.y = d.y - cam->at.y;
                r.z = d.z - cam->at.z;
                g = r.x * f.x + r.y * f.y + r.z * f.z;
                r.x = r.x - f.x * g;
                r.y = r.y - f.y * g;
                r.z = r.z - f.z * g;
                cam->at.x += r.x * 0.25f;
                cam->at.y += r.y * 0.25f;
                cam->at.z += r.z * 0.25f;
                cam->at.x += f.x * g * 0.05f;
                cam->at.y += f.y * g * 0.05f;
                cam->at.z += f.z * g * 0.05f;
                cam->at.x += cam->eye.x;
                cam->at.y += cam->eye.y;
                cam->at.z += cam->eye.z;
                d.x = d.x + p.x;
                d.y += p.y;
                d.z += p.z;
            }
            func_800F1604(&cam->trk, &p, &d);
            func_800F1D3C(cam, &cam->trk);
            goto done;
        } else {
            f32 ax_b;
            f32 ay_b;
            f32 az_b;
            f32 l_b;
            d.x = pr->f10.x - pr->f1C.x;
            d.y = pr->f10.y - pr->f1C.y;
            d.z = pr->f10.z - pr->f1C.z;
            p.x = pr->f40.x;
            p.y = pr->f40.y;
            p.z = pr->f40.z;
            func_80057B74(&d, &p, &r);
            d.x = cam->at.x - cam->eye.x;
            d.y = cam->at.y - cam->eye.y;
            d.z = cam->at.z - cam->eye.z;
            func_80057B74(&r, &d, &f);
            func_80056788(&f.x, &f.y, &f.z);
            cam->up.x += (f.x - cam->up.x) * 0.6f;
            cam->up.y += (f.y - cam->up.y) * 0.6f;
            cam->up.z += (f.z - cam->up.z) * 0.6f;
            ax_b = pr->f10.x - pr->f1C.x;
            d.x = ax_b;
            ay_b = pr->f10.y - pr->f1C.y;
            d.y = ay_b;
            az_b = pr->f10.z - pr->f1C.z;
            d.z = az_b;
            if (*pr->fC == 0) {
                f32 k_b;
                f32 g_b;
                k_b = func_8007B5A8(pr->f50 * 3.1415927f / func_800AE614(pr->f4C) * 0.0078125f) * pr->f580 * 0.05f + 100.0f;
                g_b = 90.0f - k_b;
                p.x = 2.0f * fr.x * 0.33333334f + bk.x * 0.33333334f + f.x * k_b;
                p.y = 2.0f * fr.y * 0.33333334f + bk.y * 0.33333334f + f.y * k_b;
                p.z = 2.0f * fr.z * 0.33333334f + bk.z * 0.33333334f + f.z * k_b;
                d.x = p.x + d.x + f.x * g_b;
                d.y = p.y + d.y + f.y * g_b;
                d.z = p.z + d.z + f.z * g_b;
            } else {
                p.x = 2.0f * fr.x * 0.33333334f + bk.x * 0.33333334f + f.x * 60.0f;
                p.y = 2.0f * fr.y * 0.33333334f + bk.y * 0.33333334f + f.y * 60.0f;
                p.z = 2.0f * fr.z * 0.33333334f + bk.z * 0.33333334f + f.z * 60.0f;
                d.x = (p.x + ax_b) - f.x * 10.0f;
                d.y = (p.y + ay_b) - f.y * 10.0f;
                d.z = (p.z + az_b) - f.z * 10.0f;
            }
            w.x = pr->f124.x + pr->f15C.x;
            w.y = pr->f124.y + pr->f15C.y;
            w.z = pr->f124.z + pr->f15C.z;
            r.x = p.x - cam->eye.x;
            r.y = p.y - cam->eye.y;
            r.z = p.z - cam->eye.z;
            l_b = sqrtf(w.x * w.x + w.y * w.y + w.z * w.z);
            if (l_b > 0.0f) {
                func_80056788(&w.x, &w.y, &w.z);
            } else {
                r.x = r.x - r.x * 0.6f;
                r.y = r.y - r.y * 0.6f;
                r.z = r.z - r.z * 0.6f;
            }
            g = r.x * w.x + r.y * w.y + r.z * w.z;
            r.x = r.x - w.x * g * 0.6f;
            r.y -= w.y * g * 0.6f;
            r.z -= w.z * g * 0.6f;
            cam->eye.x += r.x;
            cam->eye.y += r.y;
            cam->eye.z += r.z;
            r.x = d.x - cam->at.x;
            r.y = d.y - cam->at.y;
            r.z = d.z - cam->at.z;
            if (l_b == 0.0f) {
                r.x = r.x - r.x * 0.7f;
                r.y = r.y - r.y * 0.7f;
                r.z = r.z - r.z * 0.7f;
            }
            g = r.x * w.x + r.y * w.y + r.z * w.z;
            r.x = r.x - w.x * g * 0.7f;
            r.y -= w.y * g * 0.7f;
            r.z -= w.z * g * 0.7f;
            cam->at.x += r.x;
            cam->at.y += r.y;
            cam->at.z += r.z;
            if (init != 0) {
                cam->eye.x = p.x;
                cam->eye.y = p.y;
                cam->eye.z = p.z;
                cam->at.x = d.x;
                cam->at.y = d.y;
                cam->at.z = d.z;
            }
            func_800F1604(&cam->trk, &p, &d);
            func_800F1D3C(cam, &cam->trk);
            goto done;
        }
    case 2:
        p = cam->trk.a[cam->trk.idx];
        func_800F1604(&cam->trk, &p, &d);
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 7:
        cam->f1E4 = 1;
        if (D_8017C958 != 0) {
            p.x = fr.x * 7.0f - bk.x * 6.0f;
            p.y = fr.y * 7.0f - bk.y * 6.0f;
            p.z = fr.z * 7.0f - bk.z * 6.0f;
        } else {
            p.x = 2.0f * fr.x - bk.x;
            p.y = 2.0f * fr.y - bk.y;
            p.z = 2.0f * fr.z - bk.z;
        }
        func_800F1604(&cam->trk, &p, &d);
        func_80056788(&d.x, &d.y, &d.z);
        cam->up.x = pr->f40.x;
        cam->up.y = pr->f40.y;
        cam->up.z = pr->f40.z;
        func_80056788(&cam->up.x, &cam->up.y, &cam->up.z);
        cam->up.x -= 2.0f * d.x;
        cam->up.y -= 2.0f * d.y;
        cam->up.z -= 2.0f * d.z;
        func_80056788(&cam->up.x, &cam->up.y, &cam->up.z);
        if (D_8017C958 != 0) {
            cam->eye.x = p.x + cam->up.x * 96.0f;
            cam->eye.y = p.y + cam->up.y * 96.0f;
            cam->eye.z = p.z + cam->up.z * 96.0f;
            g = 92.0f;
            cam->at.x = (p.x + cam->up.x * g) - (fr.x - bk.x);
            cam->at.y = (p.y + cam->up.y * g) - (fr.y - bk.y);
            cam->at.z = (p.z + cam->up.z * g) - (fr.z - bk.z);
        } else {
            cam->eye.x = p.x + cam->up.x * 112.0f;
            cam->eye.y = p.y + cam->up.y * 112.0f;
            cam->eye.z = p.z + cam->up.z * 112.0f;
            g = 88.0f;
            cam->at.x = (p.x + cam->up.x * g) - (fr.x - bk.x);
            cam->at.y = (p.y + cam->up.y * g) - (fr.y - bk.y);
            cam->at.z = (p.z + cam->up.z * g) - (fr.z - bk.z);
        }
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 8:
    case 9:
    case 10:
        if (D_8018D330 == 0) {
            goto done;
        }
        p = D_8018D330->f298;
        func_800F1604(&cam->trk, &p, &d);
        func_80056788(&d.x, &d.y, &d.z);
        cam->up.x = -d.x;
        cam->up.y = -d.y;
        cam->up.z = -d.z;
        switch (D_8018D330->f2AA) {
        case 23:
            k = -200.0f;
            g = 69.9f;
            h = 70.0f;
            d = D_8018D330->f140;
            break;
        case 12:
        case 13:
            h = 200.0f;
            p = cam->trk.a[cam->trk.idx];
            g = 199.9f;
            k = -1536.0f;
            d = cam->trk.c[cam->trk.idx];
            d.x = -d.x;
            d.y = -d.y;
            d.z = -d.z;
            break;
        case 17:
            k = -1024.0f;
            d.x = -D_8018D330->f258.x;
            d.y = -D_8018D330->f258.y;
            g = 1535.0f;
            h = 1536.0f;
            d.z = -D_8018D330->f258.z;
            break;
        default:
            h = 0.0f;
            k = 0.0f;
            g = 0.0f;
            break;
        }
        func_800567DC(&d.x, &d.y, &d.z);
        cam->eye.x = p.x + d.x * k + cam->up.x * h;
        cam->eye.y = p.y + d.y * k + cam->up.y * h;
        {
            q_696 = k + 1.0f;
            cam->eye.z = p.z + d.z * k + cam->up.z * h;
            cam->at.x = p.x + d.x * q_696 + cam->up.x * g;
            cam->at.y = p.y + d.y * q_696 + cam->up.y * g;
            cam->at.z = p.z + d.z * q_696 + cam->up.z * g;
        }
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 11:
        if (D_8018D330 == 0 || init == 0) {
            goto done;
        }
        cam->f1E4 = 1;
        p = D_8018D330->f298;
        func_800F1604(&cam->trk, &p, &d);
        func_80056788(&d.x, &d.y, &d.z);
        cam->up.x = -d.x;
        cam->up.y = -d.y;
        cam->up.z = -d.z;
        p = cam->trk.a[cam->trk.idx];
        d = cam->trk.c[cam->trk.idx];
        cam->eye.x = p.x + d.x * 3072.0f + cam->up.x * 512.0f;
        cam->eye.y = p.y + d.y * 3072.0f + cam->up.y * 512.0f;
        cam->eye.z = p.z + d.z * 3072.0f + cam->up.z * 512.0f;
        cam->at.x = (p.x + d.x * 1024.0f) - cam->up.x * 128.0f;
        cam->at.y = (p.y + d.y * 1024.0f) - cam->up.y * 128.0f;
        cam->at.z = (p.z + d.z * 1024.0f) - cam->up.z * 128.0f;
        func_80097AC0(cam);
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 12:
        if (D_8018D330 == 0 || init == 0) {
            goto done;
        }
        cam->f1E4 = 1;
        p = D_8018D330->f298;
        func_800F1604(&cam->trk, &p, &d);
        func_80056788(&d.x, &d.y, &d.z);
        cam->up.x = -d.x;
        cam->up.y = -d.y;
        cam->up.z = -d.z;
        d = cam->trk.c[cam->trk.idx];
        cam->eye.x = p.x + d.x * 1024.0f + cam->up.x * 256.0f;
        cam->eye.y = p.y + d.y * 1024.0f + cam->up.y * 256.0f;
        cam->eye.z = p.z + d.z * 1024.0f + cam->up.z * 256.0f;
        cam->at.x = p.x + cam->up.x * 200.0f;
        cam->at.y = p.y + cam->up.y * 200.0f;
        cam->at.z = p.z + cam->up.z * 200.0f;
        func_80097AC0(cam);
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 13:
        if (D_8018D330 == 0 || init == 0) {
            goto done;
        }
        cam->f1E4 = 1;
        p = D_8018D330->f298;
        func_800F1604(&cam->trk, &p, &d);
        func_80056788(&d.x, &d.y, &d.z);
        cam->up.x = -d.x;
        cam->up.y = -d.y;
        cam->up.z = -d.z;
        p = cam->trk.a[cam->trk.idx];
        d = cam->trk.c[cam->trk.idx];
        cam->eye.x = p.x + d.x * 2048.0f + cam->up.x * 1024.0f;
        cam->eye.y = p.y + d.y * 2048.0f + cam->up.y * 1024.0f;
        cam->eye.z = p.z + d.z * 2048.0f + cam->up.z * 1024.0f;
        cam->at.x = p.x - cam->up.x * 64.0f;
        cam->at.y = p.y - cam->up.y * 64.0f;
        cam->at.z = p.z - cam->up.z * 64.0f;
        func_80097AC0(cam);
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 3:
        func_80137228(cam);
        p.x = cam->eye.x;
        p.y = cam->eye.y;
        p.z = cam->eye.z;
        func_800F1604(&cam->trk, &p, &d);
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 4:
        if (D_80174C10 != 0) {
            break;
        }
        func_80132C60(cam, init, 0);  /* (its third argument is never read) */
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 5:
        if (D_80092B88 & 8) {
            D_800B2A4C = 768.0f;
            D_800B2A50 = 2048.0f;
        } else {
            if (D_8017CA08[pr->f560].btn & 0x200) {
                D_800B2A4C += D_8017CC58 * 5;
            }
            if (D_8017CA08[pr->f560].btn & 0x100) {
                D_800B2A4C -= D_8017CC58 * 5;
            }
            if (D_8017CA08[pr->f560].btn & 0x800) {
                D_800B2A50 += D_8017CC58 * 4;
            }
            if (D_8017CA08[pr->f560].btn & 0x400) {
                D_800B2A50 -= D_8017CC58 * 4;
            }
        }
        p.x = (fr.x + bk.x) * 0.5f;
        p.y = (fr.y + bk.y) * 0.5f;
        p.z = (fr.z + bk.z) * 0.5f;
        s.x = -pr->trk.b[pr->trk.idx].x;
        s.y = -pr->trk.b[pr->trk.idx].y;
        s.z = -pr->trk.b[pr->trk.idx].z;
        func_80056788(&s.x, &s.y, &s.z);
        d.x = bk.x - fr.x;
        d.y = bk.y - fr.y;
        d.z = bk.z - fr.z;
        func_80056788(&d.x, &d.y, &d.z);
        cam->at.x = p.x + s.x * 64.0f;
        cam->at.y = p.y + s.y * 64.0f;
        cam->at.z = p.z + s.z * 64.0f;
        p.x = p.x + d.x * D_800B2A4C;
        p.y = p.y + d.y * D_800B2A4C;
        p.z = p.z + d.z * D_800B2A4C;
        p.x = p.x + s.x * D_800B2A50;
        p.y = p.y + s.y * D_800B2A50;
        p.z = p.z + s.z * D_800B2A50;
        cam->eye.x = p.x;
        cam->eye.y = p.y;
        cam->eye.z = p.z;
        cam->up.x = s.x;
        cam->up.y = s.y;
        cam->up.z = s.z;
        func_800F1604(&cam->trk, &p, &d);
        func_800F1D3C(cam, &cam->trk);
        goto done;
    case 6:
        p.x = cam->eye.x;
        p.y = cam->eye.y;
        p.z = cam->eye.z;
        d.x = cam->at.x - cam->eye.x;
        d.y = cam->at.y - cam->eye.y;
        d.z = cam->at.z - cam->eye.z;
        func_80056788(&d.x, &d.y, &d.z);
        s.x = cam->up.x;
        s.y = cam->up.y;
        s.z = cam->up.z;
        func_80056788(&s.x, &s.y, &s.z);
        func_80057B74(&d, &s, &w);
        func_80056788(&w.x, &w.y, &w.z);
        func_80057B74(&w, &d, &s);
        func_80056788(&s.x, &s.y, &s.z);
        g = D_80192840.y;
        g = g * g * 0.0078125f;
        if (!(D_80192840.y >= 0.0f)) {
            g = -g;
        }
        if (1.0f < fabsf(g)) {
            p.x += d.x * g * D_8017CC58;
            p.y += d.y * g * D_8017CC58;
            p.z += d.z * g * D_8017CC58;
        }
        g = D_80192840.x;
        g = g * g * 0.00048828125f;
        if (!(D_80192840.x >= 0.0f)) {
            g = -g;
        }
        if (0.1f < fabsf(g)) {
            func_8007B178(&mt, -g * D_8017CC58, s.x, s.y, s.z);
            func_8007A9C8(&mt, d.x, d.y, d.z, &d.x, &d.y, &d.z);
            func_8007A9C8(&mt, w.x, w.y, w.z, &w.x, &w.y, &w.z);
        }
        if (D_80192840.btn & 0x200) {
            func_8007B178(&mt, D_8017CC58, d.x, d.y, d.z);
            func_8007A9C8(&mt, w.x, w.y, w.z, &w.x, &w.y, &w.z);
            func_8007A9C8(&mt, s.x, s.y, s.z, &s.x, &s.y, &s.z);
        }
        if (D_80192840.btn & 0x100) {
            func_8007B178(&mt, 0 - D_8017CC58, d.x, d.y, d.z);
            func_8007A9C8(&mt, w.x, w.y, w.z, &w.x, &w.y, &w.z);
            func_8007A9C8(&mt, s.x, s.y, s.z, &s.x, &s.y, &s.z);
        }
        if (D_80192840.btn & 0x800) {
            func_8007B178(&mt, 0 - D_8017CC58, w.x, w.y, w.z);
            func_8007A9C8(&mt, d.x, d.y, d.z, &d.x, &d.y, &d.z);
            func_8007A9C8(&mt, s.x, s.y, s.z, &s.x, &s.y, &s.z);
        }
        if (D_80192840.btn & 0x400) {
            func_8007B178(&mt, D_8017CC58, w.x, w.y, w.z);
            func_8007A9C8(&mt, d.x, d.y, d.z, &d.x, &d.y, &d.z);
            func_8007A9C8(&mt, s.x, s.y, s.z, &s.x, &s.y, &s.z);
        }
        if (D_80192840.btn & 2) {
            p.x -= w.x * 16.0f;
            p.y -= w.y * 16.0f;
            p.z -= w.z * 16.0f;
        }
        if (D_80192840.btn & 1) {
            p.x += w.x * 16.0f;
            p.y += w.y * 16.0f;
            p.z += w.z * 16.0f;
        }
        if (D_80192840.btn & 8) {
            p.x += s.x * 16.0f;
            p.y += s.y * 16.0f;
            p.z += s.z * 16.0f;
        }
        if (D_80192840.btn & 4) {
            p.x -= s.x * 16.0f;
            p.y -= s.y * 16.0f;
            p.z -= s.z * 16.0f;
        }
        cam->eye.x = p.x;
        cam->eye.y = p.y;
        cam->eye.z = p.z;
        cam->at.x = p.x + d.x;
        cam->at.y = p.y + d.y;
        cam->at.z = p.z + d.z;
        cam->up.x = s.x;
        cam->up.y = s.y;
        cam->up.z = s.z;
        func_800F1604(&cam->trk, &p, &d);
        func_800F1D3C(cam, &cam->trk);
        goto done;
    default:
    done:
        cam->dlt.x = neg.x + cam->eye.x;
        cam->dlt.y = neg.y + cam->eye.y;
        cam->dlt.z = neg.z + cam->eye.z;
        r.x = cam->at.x - cam->eye.x;
        r.y = cam->at.y - cam->eye.y;
        r.z = cam->at.z - cam->eye.z;
        func_80056788(&r.x, &r.y, &r.z);
        {
            vp = &cam->dlt;
            cam->fCC += r.x * vp->x + r.y * vp->y + r.z * vp->z;
        }
        cam->f1FC = r;
        cam->f144 = cam->f144 * 0.92f + pr->f2DC * 0.08f;
        break;
    }
}
