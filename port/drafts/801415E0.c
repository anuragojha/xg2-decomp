/* CC_FLAGS: -fforce-addr */
typedef struct { u8 pad0[0x58]; f32 f58; f32 f5C; f32 f60; f32 f64; } BP;
typedef struct {
    Vec3f p[6];
    u8 pad48[0x18];
    Vec3f n;
    BP *P32 prm;
    f32 f70, f74, f78, f7C;
    Vec3f v[6];
    Vec3f c;
} BD;
typedef struct { Vec3f n; u8 padC[0xC]; s32 type; s32 hit; u8 pad20[0x18]; } HIT;
typedef struct { s32 f0; s32 f4; s32 f8; } DRV;
typedef struct {
    u8 pad0[0xC];
    s32 *P32 fC;
    u8 pad10[0x2D0 - 0x10];
    s32 f2D0;
    u8 pad2D4[0x2DC - 0x2D4];
    f32 f2DC;
    s32 f2E0;
    u8 pad2E4[0x2E8 - 0x2E4];
    s16 f2E8[4];
    u8 pad2F0[0x398 - 0x2F0];
    Vec3f vel;
    u8 pad3A4[0x450 - 0x3A4];
    s32 f450;
    u8 pad454[0x4E4 - 0x454];
    s32 f4E4;
    s32 f4E8;
    s32 f4EC;
    f32 f4F0;
    u8 pad4F4[0x560 - 0x4F4];
    s32 f560;
    u8 pad564[0x588 - 0x564];
    s32 f588;
    u8 pad58C[0x618 - 0x58C];
    s32 f618;
    u8 pad61C[0x668 - 0x61C];
} PR;
typedef struct { u8 pad[0x16F8]; DRV *P32 ptrs[8]; } GG;
typedef struct { u16 btn; s8 x; s8 y; } CT;

extern PR D_80170880[];
extern BD D_8016BE58[];
extern GG D_80182EA8;
extern s32 D_80091968, D_80091E74, D_80092B88, D_801603F8;
extern u8 D_80092B38[];
extern f32 D_80160390[], D_801603C4[];
float sqrtf(float);
float fabsf(float);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
s16 func_80058940(s16);
void func_8005CE14(s32 a0);
void func_8005E004(u8 *a0, s32 a1);
void func_8005E04C(PR *, s32, f32, s32);
void func_8005E09C(PR *, s32, f32, s32, s32 *);
void func_800732D8(PR *, s32, s32);
void func_800AEDFC(PR *);
void func_800F2958(PR *, CT *, s32, s32 *);
void func_800FDA98(Vec3f *, Vec3f *, s32, HIT *);
void func_800FE714(PR *, Vec3f *, f32);
void func_80131E08(BD *, f32);
void func_801412E8(BD *, PR *, s32);

#define MINF(a, b) ((a) <= (b) ? (a) : (b))
#define CLAMPI(x, lo, m) ((MINF(x, m) <= (lo)) ? (lo) : (s32)MINF(x, m))
#define SND(p) ((*(p)->fC == 0) ? ((D_80092B38[D_80182EA8.ptrs[(p)->f560]->f8 % 13] != 0) ? 1 : 0) : 0)

void func_801415E0(CT * P32 pad, s32 idx, s32 unused, s32 prev, s32 * P32 map) {
    u8 *gp77;
    f32 k142_2;
    f32 k140_4;
    Vec3f a;
    Vec3f b;
    Vec3f c;
    Vec3f m0;
    Vec3f m1;
    Vec3f m2;
    Vec3f m3;
    Vec3f o0;
    Vec3f o1;
    Vec3f o2;
    Vec3f o3;
    Vec3f fw;
    Vec3f up;
    Vec3f sd;
    Vec3f t;
    Vec3f q0;
    Vec3f q1;
    Vec3f q2;
    Vec3f q3;
    Vec3f qc;
    Vec3f oc;
    Vec3f ctr;
    Vec3f mf;
    Vec3f mb;
    HIT h0;
    HIT h1;
    HIT h2;
    HIT h3;
    HIT hc;
    f32 imp;
    s32 press;
    s32 ch;
    PR *p;
    BD *bd;
    PR *op;
    BD *ob;
    s32 i, flags, snd, vol;
    f32 d, f, g, s, k, dx, dy, dz, sy, sx, spd, fr, dmp;
    DRV *dv;

    p = &D_80170880[idx];
    dv = D_80182EA8.ptrs[p->f560];
    bd = &D_8016BE58[idx];
    ch = dv->f8 % 13;
    mf.x = (bd->p[0].x + bd->p[1].x) * 0.5f;
    mf.y = (bd->p[0].y + bd->p[1].y) * 0.5f;
    mf.z = (bd->p[0].z + bd->p[1].z) * 0.5f;
    mb.x = (bd->p[2].x + bd->p[3].x) * 0.5f;
    mb.y = (bd->p[2].y + bd->p[3].y) * 0.5f;
    mb.z = (bd->p[2].z + bd->p[3].z) * 0.5f;
    ctr.x = (bd->p[2].x + bd->p[3].x + bd->p[0].x + bd->p[1].x) * 0.25f;
    ctr.y = (bd->p[2].y + bd->p[3].y + bd->p[0].y + bd->p[1].y) * 0.25f;
    ctr.z = (bd->p[2].z + bd->p[3].z + bd->p[0].z + bd->p[1].z) * 0.25f;
    press = (pad->btn ^ prev) & pad->btn;
    q0 = bd->p[0];
    q1 = bd->p[2];
    q2 = bd->p[1];
    q3 = bd->p[3];
    qc = bd->c;
    sd.x = bd->p[2].x - bd->p[0].x;
    sd.y = bd->p[2].y - bd->p[0].y;
    sd.z = bd->p[2].z - bd->p[0].z;
    func_80056788(&sd.x, &sd.y, &sd.z);
    fw.x = bd->p[0].x - bd->p[1].x;
    imp = 0.0f;
    fw.y = bd->p[0].y - bd->p[1].y;
    fw.z = bd->p[0].z - bd->p[1].z;
    func_80056788(&fw.x, &fw.y, &fw.z);
    flags = 0;
    k140_4 = 12.0f;
    k142_2 = 100.0f;
    for (i = idx; i < D_80091968; i++) {
        ob = &D_8016BE58[i];
        b.x = (bd->p[0].x + bd->p[3].x + bd->p[1].x + bd->p[2].x) * 0.25f;
        b.y = (bd->p[0].y + bd->p[3].y + bd->p[1].y + bd->p[2].y) * 0.25f;
        b.z = (bd->p[0].z + bd->p[3].z + bd->p[1].z + bd->p[2].z) * 0.25f;
        c.x = (ob->p[0].x + ob->p[3].x + ob->p[1].x + ob->p[2].x) * 0.25f;
        c.y = (ob->p[0].y + ob->p[3].y + ob->p[1].y + ob->p[2].y) * 0.25f;
        c.z = (ob->p[0].z + ob->p[3].z + ob->p[1].z + ob->p[2].z) * 0.25f;
        dx = b.x - c.x;
        dy = b.y - c.y;
        dz = b.z - c.z;
        d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d < k142_2 && d > 0.0f) {
            f32 f_b;
            f32 g_b;
            f32 k_b;
            k_b = k142_2 - d;
            dx = dx / d * k_b * 0.5f;
            dy = dy / d * k_b * 0.5f;
            dz = dz / d * k_b * 0.5f;
            bd->v[1].x += dx;
            bd->v[1].y += dy;
            bd->v[1].z += dz;
            bd->v[0].x += dx;
            bd->v[0].y += dy;
            bd->v[0].z += dz;
            bd->v[2].x += dx;
            bd->v[2].y += dy;
            bd->v[2].z += dz;
            bd->v[3].x += dx;
            bd->v[3].y += dy;
            bd->v[3].z += dz;
            bd->v[4].x += dx;
            bd->v[4].y += dy;
            bd->v[4].z += dz;
            bd->v[5].x += dx;
            bd->v[5].y += dy;
            bd->v[5].z += dz;
            bd->p[0].x += dx;
            bd->p[0].y += dy;
            bd->p[0].z += dz;
            bd->p[2].x += dx;
            bd->p[2].y += dy;
            bd->p[2].z += dz;
            bd->p[1].x += dx;
            bd->p[1].y += dy;
            bd->p[1].z += dz;
            bd->p[3].x += dx;
            bd->p[3].y += dy;
            bd->p[3].z += dz;
            bd->p[4].x += dx;
            bd->p[4].y += dy;
            bd->p[4].z += dz;
            bd->p[5].x += dx;
            bd->p[5].y += dy;
            bd->p[5].z += dz;
            ob->v[0].x -= dx;
            ob->v[0].y -= dy;
            ob->v[0].z -= dz;
            ob->v[1].x -= dx;
            ob->v[1].y -= dy;
            ob->v[1].z -= dz;
            ob->v[2].x -= dx;
            ob->v[2].y -= dy;
            ob->v[2].z -= dz;
            ob->v[3].x -= dx;
            ob->v[3].y -= dy;
            ob->v[3].z -= dz;
            ob->v[4].x -= dx;
            ob->v[4].y -= dy;
            ob->v[4].z -= dz;
            ob->v[5].x -= dx;
            ob->v[5].y -= dy;
            ob->v[5].z -= dz;
            ob->p[0].x -= dx;
            ob->p[0].y -= dy;
            ob->p[0].z -= dz;
            ob->p[2].x -= dx;
            ob->p[2].y -= dy;
            ob->p[2].z -= dz;
            ob->p[1].x -= dx;
            ob->p[1].y -= dy;
            ob->p[1].z -= dz;
            ob->p[3].x -= dx;
            ob->p[3].y -= dy;
            ob->p[3].z -= dz;
            ob->p[4].x -= dx;
            ob->p[4].y -= dy;
            ob->p[4].z -= dz;
            ob->p[5].x -= dx;
            ob->p[5].y -= dy;
            ob->p[5].z -= dz;
            f_b = MINF(k_b * k140_4, 32.0f);
            if (f_b <= 0.0f) {
                s = 0.0f;
            } else {
                s = MINF(k_b * k140_4, 32.0f);
            }
            do {
                gp77 = D_80092B38;
                if (s - 20.0f < 0.0f) {
                    s = 0.0f;
                }
                fw.x = 0.0f;
                fw.y = 0.0f;
                fw.z = 0.0f;
                g_b = s * 0.005f;
                func_800FE714(&D_80170880[idx], &fw, g_b);
                fw.x = 0.0f;
                fw.y = 0.0f;
                fw.z = 0.0f;
                func_800FE714((&D_80170880[i]), &fw, g_b);
                func_800732D8(&D_80170880[idx], s, 0);
                func_800732D8((&D_80170880[i]), s, 0);
                if (p->f4E4 < D_80091E74 - 15) {
                    if (*p->fC == 0) {
                        if (gp77[D_80182EA8.ptrs[p->f560]->f8 % 13] != 0) {
                            func_8005E04C(p, 0x2A, 1.0f, s * 2048.0f);
                        } else {
                            func_8005E04C(p, 0x2B, 1.0f, s * 2048.0f);
                        }
                    } else {
                        func_8005E04C(p, 0x1D, 1.0f, s * 2048.0f);
                    }
                    p->f4E4 = D_80091E74;
                }
            } while (0);
        }
    }
    sy = pad->y * 0.014285714f;
    if (1.0f < sy) {
        sy = 1.0f;
    }
    if (sy < -1.0f) {
        sy = -1.0f;
    }
    if (sy > 0.0f) {
        sy = sy - 0.2f;
        if (sy < 0.0f) {
            sy = 0.0f;
        }
    } else {
        sy = sy + 0.2f;
        if (sy > 0.0f) {
            sy = 0.0f;
        }
    }
    sx = pad->x * 0.014285714f;
    if (1.0f < sx) {
        sx = 1.0f;
    }
    if (sx < -1.0f) {
        sx = -1.0f;
    }
    if (sx > 0.0f) {
        sx = sx - 0.2f;
        if (sx < 0.0f) {
            sx = 0.0f;
        }
    } else {
        sx = sx + 0.2f;
        if (sx > 0.0f) {
            sx = 0.0f;
        }
    }
    f = sx * (D_80160390[ch] * -0.192f);
    if (pad->btn & map[1]) {
        f *= 1.6f;
    }
    bd->v[0].x += sd.x * f * 1.4f + fw.x * f * 1.4f;
    bd->v[0].y += sd.y * f * 1.4f + fw.y * f * 1.4f;
    bd->v[0].z += sd.z * f * 1.4f + fw.z * f * 1.4f;
    bd->v[1].x += sd.x * f * 1.4f + fw.x * f * -1.4f;
    bd->v[1].y += sd.y * f * 1.4f + fw.y * f * -1.4f;
    bd->v[1].z += sd.z * f * 1.4f + fw.z * f * -1.4f;
    bd->v[3].x += sd.x * f * -1.4f + fw.x * f * -1.4f;
    bd->v[3].y += sd.y * f * -1.4f + fw.y * f * -1.4f;
    bd->v[3].z += sd.z * f * -1.4f + fw.z * f * -1.4f;
    bd->v[2].x += sd.x * f * -1.4f + fw.x * f * 1.4f;
    bd->v[2].y += sd.y * f * -1.4f + fw.y * f * 1.4f;
    bd->v[2].z += sd.z * f * -1.4f + fw.z * f * 1.4f;
    bd->p[0].x += bd->v[0].x;
    bd->p[0].y += bd->v[0].y;
    bd->p[0].z += bd->v[0].z;
    bd->p[2].x += bd->v[1].x;
    bd->p[2].y += bd->v[1].y;
    bd->p[2].z += bd->v[1].z;
    bd->p[1].x += bd->v[2].x;
    bd->p[1].y += bd->v[2].y;
    bd->p[1].z += bd->v[2].z;
    bd->p[3].x += bd->v[3].x;
    bd->p[3].y += bd->v[3].y;
    bd->p[3].z += bd->v[3].z;
    o0 = bd->p[0];
    o1 = bd->p[2];
    o2 = bd->p[1];
    o3 = bd->p[3];
    m1.x = (bd->p[0].x + bd->p[1].x) * 0.5f;
    m1.y = (bd->p[0].y + bd->p[1].y) * 0.5f;
    m1.z = (bd->p[0].z + bd->p[1].z) * 0.5f;
    m0.x = (bd->p[2].x + bd->p[3].x) * 0.5f;
    m0.y = (bd->p[2].y + bd->p[3].y) * 0.5f;
    m0.z = (bd->p[2].z + bd->p[3].z) * 0.5f;
    m2.x = (bd->p[0].x + bd->p[2].x) * 0.5f;
    m2.y = (bd->p[0].y + bd->p[2].y) * 0.5f;
    m2.z = (bd->p[0].z + bd->p[2].z) * 0.5f;
    m3.x = (bd->p[1].x + bd->p[3].x) * 0.5f;
    m3.y = (bd->p[1].y + bd->p[3].y) * 0.5f;
    m3.z = (bd->p[1].z + bd->p[3].z) * 0.5f;
    sd.x = m0.x - m1.x;
    sd.y = m0.y - m1.y;
    sd.z = m0.z - m1.z;
    fw.x = m2.x - m3.x;
    fw.y = m2.y - m3.y;
    fw.z = m2.z - m3.z;
    func_80057B74(&sd, &fw, &up);
    func_80057B74(&fw, &up, &t);
    func_80056788(&sd.x, &sd.y, &sd.z);
    func_80056788(&t.x, &t.y, &t.z);
    sd.x = (t.x + sd.x) * 0.5f;
    sd.y = (t.y + sd.y) * 0.5f;
    sd.z = (t.z + sd.z) * 0.5f;
    func_80057B74(&up, &sd, &fw);
    func_80056788(&sd.x, &sd.y, &sd.z);
    func_80056788(&up.x, &up.y, &up.z);
    func_80056788(&fw.x, &fw.y, &fw.z);
    a.x = (m1.x + m0.x) * 0.5f;
    a.y = (m1.y + m0.y) * 0.5f;
    a.z = (m1.z + m0.z) * 0.5f;
    m1.x = a.x - sd.x * bd->prm->f64 * 0.5f;
    m1.y = a.y - sd.y * bd->prm->f64 * 0.5f;
    m1.z = a.z - sd.z * bd->prm->f64 * 0.5f;
    m0.x = a.x + sd.x * bd->prm->f64 * 0.5f;
    m0.y = a.y + sd.y * bd->prm->f64 * 0.5f;
    m0.z = a.z + sd.z * bd->prm->f64 * 0.5f;
    b.x = m1.x + fw.x * bd->prm->f58 * 0.5f;
    b.y = m1.y + fw.y * bd->prm->f58 * 0.5f;
    b.z = m1.z + fw.z * bd->prm->f58 * 0.5f;
    bd->p[0].x -= bd->p[0].x - b.x;
    bd->p[0].y -= bd->p[0].y - b.y;
    bd->p[0].z -= bd->p[0].z - b.z;
    b.x = m1.x - fw.x * bd->prm->f58 * 0.5f;
    b.y = m1.y - fw.y * bd->prm->f58 * 0.5f;
    b.z = m1.z - fw.z * bd->prm->f58 * 0.5f;
    bd->p[1].x -= bd->p[1].x - b.x;
    bd->p[1].y -= bd->p[1].y - b.y;
    bd->p[1].z -= bd->p[1].z - b.z;
    b.x = m0.x + fw.x * bd->prm->f58 * 0.5f;
    b.y = m0.y + fw.y * bd->prm->f58 * 0.5f;
    b.z = m0.z + fw.z * bd->prm->f58 * 0.5f;
    bd->p[2].x -= bd->p[2].x - b.x;
    bd->p[2].y -= bd->p[2].y - b.y;
    bd->p[2].z -= bd->p[2].z - b.z;
    b.x = m0.x - fw.x * bd->prm->f58 * 0.5f;
    b.y = m0.y - fw.y * bd->prm->f58 * 0.5f;
    b.z = m0.z - fw.z * bd->prm->f58 * 0.5f;
    bd->p[3].x -= bd->p[3].x - b.x;
    bd->p[3].y -= bd->p[3].y - b.y;
    bd->p[3].z -= bd->p[3].z - b.z;
    bd->c.x = a.x - bd->prm->f64 * up.x;
    bd->c.y = a.y - bd->prm->f64 * up.y;
    bd->c.z = a.z - bd->prm->f64 * up.z;
    D_801603F8 = 0;
    func_800FDA98(&q0, &bd->p[0], bd->prm->f60, &h0);
    D_801603F8 = 0;
    if (h0.hit != 0) {
        flags |= 1;
    }
    func_800FDA98(&q1, &bd->p[2], bd->prm->f60, &h1);
    if (h1.hit != 0) {
        flags |= 4;
    }
    func_800FDA98(&q2, &bd->p[1], bd->prm->f5C, &h2);
    if (h2.hit != 0) {
        flags |= 2;
    }
    func_800FDA98(&q3, &bd->p[3], bd->prm->f5C, &h3);
    if (h3.hit != 0) {
        flags |= 8;
    }
    g = 0.0f;
    i = 0;
    if (h0.type < 2 || h0.type == 14) {
        f32 d_b;
        d_b = h0.n.x * h0.n.x + h0.n.y * h0.n.y + h0.n.z * h0.n.z;
        if (d_b > 0.0f) {
            i = h0.type;
            g = d_b;
        }
    }
    if (h1.type < 2 || h1.type == 14) {
        f32 d_b;
        d_b = h1.n.x * h1.n.x + h1.n.y * h1.n.y + h1.n.z * h1.n.z;
        if (g < d_b) {
            i = h1.type;
            g = d_b;
        }
    }
    if (h2.type < 2 || h2.type == 14) {
        f32 d_b;
        d_b = h2.n.x * h2.n.x + h2.n.y * h2.n.y + h2.n.z * h2.n.z;
        if (g < d_b) {
            i = h2.type;
            g = d_b;
        }
    }
    if (h3.type < 2 || h3.type == 14) {
        f32 d_b;
        d_b = h3.n.x * h3.n.x + h3.n.y * h3.n.y + h3.n.z * h3.n.z;
        if (g < d_b) {
            i = h3.type;
            g = d_b;
        }
    }
    g = sqrtf(g);
    if (64.0f < g) {
        g = 64.0f;
    }
    if (16.0f < g) {
        func_800732D8(p, CLAMPI(g * 0.5f, 1, 32.0f), 0);
    }
    if (i == 0) {
        vol = CLAMPI((g - 8.0f) * 8192.0f, 0, 65536.0f);
        f = func_80058940(256) * 0.00078125f + 0.9f;
        if (*p->fC == 0) {
            if (16.0f < g && p->f4E4 < D_80091E74 - 20) {
                if (D_80092B38[D_80182EA8.ptrs[p->f560]->f8 % 13] != 0) {
                    func_8005E04C(p, 0x2E, f, vol);
                    p->f4E4 = D_80091E74;
                } else {
                    func_8005E04C(p, 0x2F, f, vol);
                    p->f4E4 = D_80091E74;
                }
            }
        } else if (8.0f < g) {
            if (p->f4E4 < D_80091E74 - 15) {
                if (32.0f < g) {
                    func_8005E04C(p, 0xC, f, vol);
                    p->f4E4 = D_80091E74;
                } else {
                    func_8005E04C(p, 0xD, f, vol);
                    p->f4E4 = D_80091E74;
                }
            }
        }
    } else {
        vol = CLAMPI((g - 8.0f) * 8192.0f, 0, 65536.0f);
        f = func_80058940(256) * 0.00078125f + 0.9f;
        if (*p->fC == 0) {
            if (16.0f < g && p->f4E4 < D_80091E74 - 20) {
                if (D_80092B38[D_80182EA8.ptrs[p->f560]->f8 % 13] != 0) {
                    func_8005E04C(p, 0x2A, f, vol);
                    p->f4E4 = D_80091E74;
                } else {
                    func_8005E04C(p, 0x2B, f, vol);
                    p->f4E4 = D_80091E74;
                }
            }
        } else if (8.0f < g) {
            if (p->f4E4 < D_80091E74 - 15) {
                if (40.0f < g) {
                    func_8005E04C(p, 0x1D, f, vol);
                    p->f4E4 = D_80091E74;
                } else {
                    func_8005E04C(p, 0x1E, f, vol);
                    p->f4E4 = D_80091E74;
                }
            }
        }
    }
    oc = bd->c;
    func_800FDA98(&qc, &bd->c, bd->prm->f5C, &hc);
    if (hc.hit != 0) {
        f32 d_b;
        f32 g_b;
        b.x = bd->p[0].x - oc.x;
        b.y = bd->p[0].y - oc.y;
        b.z = bd->p[0].z - oc.z;
        func_80056788(&b.x, &b.y, &b.z);
        d_b = 2.0f * (hc.n.x * b.x + hc.n.y * b.y + hc.n.z * b.z);
        bd->v[0].x += b.x * d_b;
        bd->v[0].y += b.y * d_b;
        bd->v[0].z += b.z * d_b;
        b.x = bd->p[1].x - oc.x;
        b.y = bd->p[1].y - oc.y;
        b.z = bd->p[1].z - oc.z;
        func_80056788(&b.x, &b.y, &b.z);
        d_b = 2.0f * (hc.n.x * b.x + hc.n.y * b.y + hc.n.z * b.z);
        bd->v[2].x += b.x * d_b;
        bd->v[2].y += b.y * d_b;
        bd->v[2].z += b.z * d_b;
        b.x = bd->p[2].x - oc.x;
        b.y = bd->p[2].y - oc.y;
        b.z = bd->p[2].z - oc.z;
        func_80056788(&b.x, &b.y, &b.z);
        d_b = 2.0f * (hc.n.x * b.x + hc.n.y * b.y + hc.n.z * b.z);
        bd->v[1].x += b.x * d_b;
        bd->v[1].y += b.y * d_b;
        bd->v[1].z += b.z * d_b;
        b.x = bd->p[3].x - oc.x;
        b.y = bd->p[3].y - oc.y;
        b.z = bd->p[3].z - oc.z;
        func_80056788(&b.x, &b.y, &b.z);
        d_b = 2.0f * (hc.n.x * b.x + hc.n.y * b.y + hc.n.z * b.z);
        bd->v[3].x += b.x * d_b;
        bd->v[3].y += b.y * d_b;
        bd->v[3].z += b.z * d_b;
        g_b = sqrtf(hc.n.x * hc.n.x + hc.n.y * hc.n.y + hc.n.z * hc.n.z);
        if (16.0f < g_b) {
            if (p->f4E4 < D_80091E74 - 15) {
                s32 vol_b;
                f32 f_b;
                if (64.0f < g_b) {
                    g_b = 64.0f;
                }
                func_800732D8(p, CLAMPI(g_b * 0.5f, 1, 32.0f), 0);
                vol_b = CLAMPI((g_b - 12.0f) * 8192.0f, 0, 65536.0f);
                f_b = func_80058940(256) * 0.00078125f + 0.9f;
                if (*p->fC == 0) {
                    if (D_80092B38[D_80182EA8.ptrs[p->f560]->f8 % 13] != 0) {
                        func_8005E04C(p, 0x28, f_b, vol_b);
                    } else {
                        func_8005E04C(p, 0x29, f_b, vol_b);
                    }
                } else if (32.0f < g_b) {
                    func_8005E04C(p, 0x1D, f_b, vol_b);
                } else {
                    func_8005E04C(p, 0x1E, f_b, vol_b);
                }
                p->f4E4 = D_80091E74;
            }
        }
    }
    func_800FDA98(&a, &bd->c, 2, &hc);
    if (hc.hit != 0) {
        bd->v[0].x += hc.n.x * 4.0f;
        bd->v[0].y += hc.n.y * 4.0f;
        bd->v[0].z += hc.n.z * 4.0f;
        bd->v[2].x += hc.n.x * 4.0f;
        bd->v[2].y += hc.n.y * 4.0f;
        bd->v[2].z += hc.n.z * 4.0f;
        bd->v[1].x += hc.n.x * 4.0f;
        bd->v[1].y += hc.n.y * 4.0f;
        bd->v[1].z += hc.n.z * 4.0f;
        bd->v[3].x += hc.n.x * 4.0f;
        bd->v[3].y += hc.n.y * 4.0f;
        bd->v[3].z += hc.n.z * 4.0f;
    }
    if ((press & map[5]) && p->f2E0 != 0) {
        if (p->f2DC < 0.1f && p->f450 == 0) {
            p->f2DC += 1.2f;
            if (!(D_80092B88 & 0x20)) {
                p->f2E0--;
                p->f2E8[p->f2E0] = 360;
            }
            p->f2D0 |= 1;
            if (*p->fC == 0) {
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
    if (p->f2DC > 0.0f) {
        p->f2DC -= 0.0033333336f;
        if (D_80091E74 == D_80091E74 / 3 * 3) {
            func_800732D8(p, 1, 2);
        }
    }
    bd->v[0].x += bd->p[0].x - o0.x;
    bd->v[0].y += bd->p[0].y - o0.y;
    bd->v[0].z += bd->p[0].z - o0.z;
    bd->v[1].x += bd->p[2].x - o1.x;
    bd->v[1].y += bd->p[2].y - o1.y;
    bd->v[1].z += bd->p[2].z - o1.z;
    bd->v[2].x += bd->p[1].x - o2.x;
    bd->v[2].y += bd->p[1].y - o2.y;
    bd->v[2].z += bd->p[1].z - o2.z;
    bd->v[3].x += bd->p[3].x - o3.x;
    bd->v[3].y += bd->p[3].y - o3.y;
    bd->v[3].z += bd->p[3].z - o3.z;
    bd->n.x = -up.x;
    bd->n.y = -up.y;
    bd->n.z = -up.z;
    func_80131E08(bd, -sy);
    if (flags != 0) {
        a.x = (bd->v[0].x + bd->v[1].x + bd->v[2].x + bd->v[3].x) * 0.25f;
        a.y = (bd->v[0].y + bd->v[1].y + bd->v[2].y + bd->v[3].y) * 0.25f;
        a.z = (bd->v[0].z + bd->v[1].z + bd->v[2].z + bd->v[3].z) * 0.25f;
        spd = sqrtf(a.x * a.x + a.y * a.y + a.z * a.z);
        fr = sx;
        if (sx < 0.0f) {
            fr = -fr;
        }
        if (pad->btn & map[1]) {
            fr = fr * -0.120000005f + 0.2f;
        } else {
            fr = fr * -0.40000004f + 0.6f;
        }
        if (~prev & pad->btn & map[0]) {
            fr = 1.0f;
        }
        dmp = 0.0f;
        if (pad->btn & map[4]) {
            dmp = 0.06f;
        }
        if (flags & 1) {
            d = sd.x * bd->v[0].x + sd.y * bd->v[0].y + sd.z * bd->v[0].z;
            bd->v[0].x -= sd.x * d * fr;
            bd->v[0].z -= sd.z * d * fr;
            bd->v[0].y -= sd.y * d * fr;
            imp += d;
            if (spd > 0.0f) {
                d = a.x * bd->v[0].x + a.y * bd->v[0].y + a.z * bd->v[0].z;
                bd->v[0].x -= a.x * d * dmp / (spd * spd);
                bd->v[0].y -= a.y * d * dmp / (spd * spd);
                bd->v[0].z -= a.z * d * dmp / (spd * spd);
            }
            bd->v[0].x *= 0.998f;
            bd->v[0].y *= 0.998f;
            bd->v[0].z *= 0.998f;
        }
        if (flags & 2) {
            d = sd.x * bd->v[2].x + sd.y * bd->v[2].y + sd.z * bd->v[2].z;
            bd->v[2].x -= sd.x * d * fr;
            bd->v[2].z -= sd.z * d * fr;
            bd->v[2].y -= sd.y * d * fr;
            imp += d;
            if (spd > 0.0f) {
                d = a.x * bd->v[2].x + a.y * bd->v[2].y + a.z * bd->v[2].z;
                bd->v[2].x -= a.x * d * dmp / (spd * spd);
                bd->v[2].y -= a.y * d * dmp / (spd * spd);
                bd->v[2].z -= a.z * d * dmp / (spd * spd);
            }
            bd->v[2].x *= 0.998f;
            bd->v[2].y *= 0.998f;
            bd->v[2].z *= 0.998f;
        }
        if (flags & 4) {
            d = sd.x * bd->v[1].x + sd.y * bd->v[1].y + sd.z * bd->v[1].z;
            bd->v[1].x -= sd.x * d * fr;
            bd->v[1].z -= sd.z * d * fr;
            bd->v[1].y -= sd.y * d * fr;
            imp += d;
            if (spd > 0.0f) {
                d = a.x * bd->v[1].x + a.y * bd->v[1].y + a.z * bd->v[1].z;
                bd->v[1].x -= a.x * d * dmp / (spd * spd);
                bd->v[1].y -= a.y * d * dmp / (spd * spd);
                bd->v[1].z -= a.z * d * dmp / (spd * spd);
            }
            bd->v[1].x *= 0.998f;
            bd->v[1].y *= 0.998f;
            bd->v[1].z *= 0.998f;
        }
        if (flags & 8) {
            d = sd.x * bd->v[3].x + sd.y * bd->v[3].y + sd.z * bd->v[3].z;
            bd->v[3].x -= sd.x * d * fr;
            bd->v[3].z -= sd.z * d * fr;
            bd->v[3].y -= sd.y * d * fr;
            imp += d;
            if (spd > 0.0f) {
                d = a.x * bd->v[3].x + a.y * bd->v[3].y + a.z * bd->v[3].z;
                bd->v[3].x -= a.x * d * dmp / (spd * spd);
                bd->v[3].y -= a.y * d * dmp / (spd * spd);
                bd->v[3].z -= a.z * d * dmp / (spd * spd);
            }
            bd->v[3].x *= 0.998f;
            bd->v[3].y *= 0.998f;
            bd->v[3].z *= 0.998f;
        }
        if ((pad->btn & (map[0] | map[4])) == (map[0] | map[4])) {
            f32 k_b;
            b.x = (bd->v[0].x + bd->v[1].x + bd->v[2].x + bd->v[3].x) * 0.25f;
            b.y = (bd->v[0].y + bd->v[1].y + bd->v[2].y + bd->v[3].y) * 0.25f;
            b.z = (bd->v[0].z + bd->v[1].z + bd->v[2].z + bd->v[3].z) * 0.25f;
            k_b = 0.2f;
            d = b.x * fw.x + b.y * fw.y + b.z * fw.z;
            if (spd < 10.0f) {
                k_b += (10.0f - spd) * 0.0800000057f;
            }
            d *= k_b;
            goto brake;
        }
        if (pad->btn & map[0]) {
            d = (spd + 20.0f) / (spd + 7.0f) - 1.005f;
            if (spd < 30.0f) {
                d = d * 0.2f * (30.0f - spd);
            }
            k = p->f2DC;
            if (D_801603C4[ch] * (k + 1.0f) < spd) {
                d = 0.0f;
            }
            if (d < 0.0f) {
                d = 0.0f;
            }
            d = d + d * k;
            bd->v[0].x += fw.x * d;
            bd->v[0].y += fw.y * d;
            bd->v[0].z += fw.z * d;
            bd->v[1].x += fw.x * d;
            bd->v[1].y += fw.y * d;
            bd->v[1].z += fw.z * d;
            bd->v[2].x += fw.x * d;
            bd->v[2].y += fw.y * d;
            bd->v[2].z += fw.z * d;
            bd->v[3].x += fw.x * d;
            bd->v[3].y += fw.y * d;
            bd->v[3].z += fw.z * d;
        }
        if (pad->btn & map[4]) {
            d = (spd + 10.0f) / (spd + 7.0f) - 1.005f;
            if (spd < 30.0f) {
                d = d * 0.2f * (30.0f - spd);
            }
            if (d < 0.0f) {
                d = 0.0f;
            }
        brake:
            bd->v[0].x -= fw.x * d;
            bd->v[0].y -= fw.y * d;
            bd->v[0].z -= fw.z * d;
            bd->v[1].x -= fw.x * d;
            bd->v[1].y -= fw.y * d;
            bd->v[1].z -= fw.z * d;
            bd->v[2].x -= fw.x * d;
            bd->v[2].y -= fw.y * d;
            bd->v[2].z -= fw.z * d;
            bd->v[3].x -= fw.x * d;
            bd->v[3].y -= fw.y * d;
            bd->v[3].z -= fw.z * d;
        }
    }
    if (*p->fC != 0) {
        imp = fabsf(imp) - 24.0f;
        if (imp > 0.0f) {
            vol = CLAMPI(imp * 2048.0f, 0, 49154.0f);
        } else {
            vol = 0;
            p->f4F0 = func_80058940(256) * 0.00078125f + 0.7f;
        }
        if (p->f4EC < vol) {
            p->f4EC += (vol - p->f4EC >= 0x1000) ? 0x1000 : vol - p->f4EC;
        } else {
            p->f4EC -= (p->f4EC - vol >= 0x1000) ? 0x1000 : p->f4EC - vol;
        }
        if (p->f4EC > 0 && p->f588 < 4) {
            func_8005E09C(p, 0x17, p->f4F0, p->f4EC, &p->f4E8);
        } else if (p->f4E8 != 0) {
            func_8005CE14(p->f4E8);
            p->f4E8 = 0;
        }
    }
    bd->v[0].y -= 0.7f;
    bd->v[1].y -= 0.7f;
    bd->v[2].y -= 0.7f;
    bd->v[3].y -= 0.7f;
    bd->v[4].y -= 0.7f;
    bd->v[5].y -= 0.7f;
    p->f618 = (pad->btn & map[0]) != 0;
    func_800F2958(&D_80170880[idx], pad, prev, map);
    p->vel.x = (bd->p[2].x + bd->p[3].x + bd->p[0].x + bd->p[1].x) * 0.25f - ctr.x;
    p->vel.y = (bd->p[2].y + bd->p[3].y + bd->p[0].y + bd->p[1].y) * 0.25f - ctr.y;
    p->vel.z = (bd->p[2].z + bd->p[3].z + bd->p[0].z + bd->p[1].z) * 0.25f - ctr.z;
    mf.x = (bd->p[0].x + bd->p[1].x) * 0.5f - mf.x;
    mf.y = (bd->p[0].y + bd->p[1].y) * 0.5f - mf.y;
    mf.z = (bd->p[0].z + bd->p[1].z) * 0.5f - mf.z;
    mb.x = (bd->p[2].x + bd->p[3].x) * 0.5f - mb.x;
    mb.y = (bd->p[2].y + bd->p[3].y) * 0.5f - mb.y;
    mb.z = (bd->p[2].z + bd->p[3].z) * 0.5f - mb.z;
    d = mf.x * fw.x + mf.y * fw.y + mf.z * fw.z;
    bd->f70 = d;
    bd->f74 += d;
    d = mb.x * fw.x + mb.y * fw.y + mb.z * fw.z;
    bd->f78 = d;
    bd->f7C += d;
    func_801412E8(bd, p, flags);
    if (*p->fC == 0) {
        func_800AEDFC(p);
    }
}
