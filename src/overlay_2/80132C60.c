/* CC_FLAGS: -fforce-addr */
typedef struct { f32 x, y, z; } V3;
typedef struct { s16 f0, idx; u8 pad4[4]; V3 a[2]; V3 b[2]; V3 c[2]; V3 d[2]; u8 pad68[0x20]; } TP;
typedef struct EL { u8 pad0[0x28]; V3 f28; V3 f34; u8 pad40[0x3B0 - 0x40]; TP trk; u8 pad438[0x560 - 0x438]; s32 f560; u8 pad564[4]; void *P32 f568; u8 pad56C[0x668 - 0x56C]; } EL;
typedef struct { u8 pad0[0xC]; V3 pos; u8 pad18[0xC]; V3 dir; u32 type; s32 f34; s32 f38; } RC;
typedef struct { V3 pos; V3 at; V3 up; u8 pad24[0xD0 - 0x24]; EL *P32 pl; u8 padD4[0x144 - 0xD4]; f32 f144; u8 pad148[4]; TP trk; } CM;
extern RC *P32 D_8016B6B0[];
extern s32 D_8016B6D0[];
extern s32 D_8016B6E0[];
extern s32 D_8017C950, D_80184580, D_80091968, D_8014D650, D_8017CC58, D_80091E74;
extern EL D_80170880[];
u32 func_80061924(void);
void func_8004EF78(f32 *a0, s16 *a1, s32 a2);
s32 func_800F1604(TP *t, Vec3f *p, Vec3f *out);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
f32 func_8007B5A8(f32);
f32 func_80079DB8(f32);

#define MIN(a, b) ((a) <= (b) ? (a) : (b))

void func_80132C60(CM * P32 cam, s32 reset, s32 a2) {
    V3 pos;
    V3 d;
    V3 u;
    V3 w;
    s32 list[4];
    EL *p;
    RC *rc;
    s32 i;
    s32 n;
    s32 *lp;
    f32 mx, my, mz;
    f32 k, inv, s, c, t, f;
    f32 t_197;
    f32 inv_122;
    f32 inv_400;
    f32 inv_94;

    f32 q_86;
    f32 q_187;
    f32 q_241;
    f32 q_248;
    f32 q_305;
    f32 q_312;
    f32 q_343;
    f32 q_374;
    f32 q_376;
    p = cam->pl;
    rc = D_8016B6B0[p->f560];
    if (rc != 0) {
        if (D_8016B6D0[p->f560] != 0) {
            if (D_8017C950 == 1 && D_80184580 == 14) {
                n = 0;
                for (i = 0; i < D_80091968; i++) {
                    if (i != p->f560 && D_8016B6E0[i] < 3) {
                        list[n++] = i;
                    }
                }
                if (n > 0) {
                    D_8016B6D0[p->f560] = 0;
                    p->f568 = 0;
                    cam->pl = &D_80170880[list[func_80061924() % n]];
                    p = cam->pl;
                    p->f568 = cam;
                    rc = D_8016B6B0[p->f560];
                }
            }
            reset = 1;
            D_8016B6D0[p->f560] = 0;
        }
        mx = (p->f28.x + p->f34.x) * 0.5f;
        my = (p->f28.y + p->f34.y) * 0.5f;
        D_8014D650 = 1;
        mz = (p->f28.z + p->f34.z) * 0.5f;
        switch (rc->type) {
        case 0:
            pos = rc->pos;
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            if (reset != 0) {
                func_8004EF78(&pos, &cam->trk, 1);
            }
            func_800F1604(&cam->trk, &pos, &d);
            func_80056788(&d.x, &d.y, &d.z);
            if (reset != 0) {
                cam->up.x = -d.x;
                cam->up.y = -d.y;
                cam->up.z = -d.z;
                cam->at.x = mx;
                cam->at.y = my;
                cam->at.z = mz;
            } else {
                u.x = -d.x - (cam->at.x - mx) * 0.00390625f;
                u.y = -d.y - (cam->at.y - my) * 0.00390625f;
                u.z = -d.z - (cam->at.z - mz) * 0.00390625f;
                func_800567DC(&u.x, &u.y, &u.z);
                k = MIN(D_8017CC58 * 0.01f, 1.0f);
                {
                    q_86 = 1.0f - k;
                    cam->up.x = cam->up.x * q_86 + u.x * k;
                    cam->up.y = cam->up.y * q_86 + u.y * k;
                    cam->up.z = cam->up.z * q_86 + u.z * k;
                }
                k = MIN(D_8017CC58 * 0.2f, 1.0f);
                inv_94 = 1.0f - k;
                cam->at.x = cam->at.x * inv_94 + mx * k;
                cam->at.y = cam->at.y * inv_94 + my * k;
                cam->at.z = cam->at.z * inv_94 + mz * k;
            }
            cam->f144 = rc->f34;
            break;
        case 1:
            pos = rc->pos;
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            if (reset != 0) {
                func_8004EF78(&pos, &cam->trk, 1);
            }
            func_800F1604(&cam->trk, &pos, &d);
            pos.x -= mx;
            pos.y -= my;
            pos.z -= mz;
            func_80056788(&pos.x, &pos.y, &pos.z);
            d = rc->dir;
            func_80056788(&d.x, &d.y, &d.z);
            func_80057B74(&pos, &d, &u);
            func_800567DC(&u.x, &u.y, &u.z);
            if (reset == 0) {
                k = MIN(D_8017CC58 * 0.4f, 1.0f);
                inv_122 = 1.0f - k;
                u.x = cam->up.x * inv_122 + u.x * k;
                u.y = cam->up.y * inv_122 + u.y * k;
                u.z = cam->up.z * inv_122 + u.z * k;
            }
            func_80057B74(&u, &d, &pos);
            cam->up.x = u.x;
            cam->up.y = u.y;
            cam->up.z = u.z;
            cam->at.x = cam->pos.x + pos.x;
            cam->at.y = cam->pos.y + pos.y;
            cam->at.z = cam->pos.z + pos.z;
            cam->f144 = rc->f34;
            break;
        case 2:
            pos = p->trk.a[p->trk.idx];
            u = p->trk.c[p->trk.idx];
            func_80056788(&u.x, &u.y, &u.z);
            pos.x -= u.x * 512.0f;
            pos.y -= u.y * 512.0f;
            pos.z -= u.z * 512.0f;
            d.x = mx - pos.x;
            d.y = my - pos.y;
            d.z = mz - pos.z;
            func_80056788(&d.x, &d.y, &d.z);
            pos.x -= d.x * 384.0f;
            pos.y -= d.y * 384.0f;
            pos.z -= d.z * 384.0f;
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            cam->at.x = mx;
            cam->at.y = my;
            cam->at.z = mz;
            cam->up.x = u.x;
            cam->up.y = u.y;
            cam->up.z = u.z;
            if (reset != 0) {
                func_8004EF78(&pos, &cam->trk, 1);
            }
            func_800F1604(&cam->trk, &pos, &d);
            cam->f144 = rc->f34;
            break;
        case 3:
            d.x = mx;
            pos.x = mx;
            d.y = my;
            pos.y = my;
            d.z = mz;
            pos.z = mz;
            u.x = -p->trk.b[p->trk.idx].x;
            u.y = -p->trk.b[p->trk.idx].y;
            u.z = -p->trk.b[p->trk.idx].z;
            func_80056788(&u.x, &u.y, &u.z);
            pos.x += u.x * 96.0f;
            pos.y += u.y * 96.0f;
            pos.z += u.z * 96.0f;
            f = func_8007B5A8(D_80091E74 * 0.020833334f) * 256.0f;
            c = func_80079DB8(D_80091E74 * 0.020833334f) * 256.0f;
            pos.x += p->trk.c[p->trk.idx].x * f;
            pos.y += p->trk.c[p->trk.idx].y * f;
            pos.z += p->trk.c[p->trk.idx].z * f;
            pos.x += p->trk.d[p->trk.idx].x * c;
            pos.y += p->trk.d[p->trk.idx].y * c;
            pos.z += p->trk.d[p->trk.idx].z * c;
            if (reset == 0) {
                k = MIN(D_8017CC58 * 0.4f, 1.0f);
                {
                    q_187 = 1.0f - k;
                    pos.x = cam->pos.x * q_187 + pos.x * k;
                    pos.y = cam->pos.y * q_187 + pos.y * k;
                    pos.z = cam->pos.z * q_187 + pos.z * k;
                }
                k = MIN(D_8017CC58 * 0.4f, 1.0f);
                t_197 = 1.0f - k;
                d.x = cam->at.x * t_197 + d.x * k;
                d.y = cam->at.y * t_197 + d.y * k;
                d.z = cam->at.z * t_197 + d.z * k;
                k = MIN(D_8017CC58 * 0.2f, 1.0f);
                inv = 1.0f - k;
                u.x = cam->up.x * inv + u.x * k;
                u.y = cam->up.y * inv + u.y * k;
                u.z = cam->up.z * inv + u.z * k;
            }
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            cam->at.x = d.x;
            cam->at.y = d.y;
            cam->at.z = d.z;
            cam->up.x = u.x;
            cam->up.y = u.y;
            cam->up.z = u.z;
            if (reset != 0) {
                func_8004EF78(&pos, &cam->trk, 1);
            }
            func_800F1604(&cam->trk, &pos, &d);
            cam->f144 = rc->f34;
            break;
        case 4:
            d.x = mx;
            pos.x = mx;
            d.y = my;
            pos.y = my;
            d.z = mz;
            pos.z = mz;
            u.x = -p->trk.b[p->trk.idx].x;
            u.y = -p->trk.b[p->trk.idx].y;
            u.z = -p->trk.b[p->trk.idx].z;
            func_80056788(&u.x, &u.y, &u.z);
            d.x += u.x * 48.0f;
            d.y += u.y * 48.0f;
            d.z += u.z * 48.0f;
            pos.x += u.x * 120.0f;
            pos.y += u.y * 120.0f;
            pos.z += u.z * 120.0f;
            pos.x += p->trk.c[p->trk.idx].x * 600.0f;
            pos.y += p->trk.c[p->trk.idx].y * 600.0f;
            pos.z += p->trk.c[p->trk.idx].z * 600.0f;
            if (reset == 0) {
                k = MIN(D_8017CC58 * 0.2f, 1.0f);
                {
                    q_241 = 1.0f - k;
                    pos.x = cam->pos.x * q_241 + pos.x * k;
                    pos.y = cam->pos.y * q_241 + pos.y * k;
                    pos.z = cam->pos.z * q_241 + pos.z * k;
                }
                k = MIN(D_8017CC58 * 0.2f, 1.0f);
                {
                    q_248 = 1.0f - k;
                    d.x = cam->at.x * q_248 + d.x * k;
                    d.y = cam->at.y * q_248 + d.y * k;
                    d.z = cam->at.z * q_248 + d.z * k;
                }
                k = MIN(D_8017CC58 * 0.1f, 1.0f);
                inv = 1.0f - k;
                u.x = cam->up.x * inv + u.x * k;
                u.y = cam->up.y * inv + u.y * k;
                u.z = cam->up.z * inv + u.z * k;
            }
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            cam->at.x = d.x;
            cam->at.y = d.y;
            cam->at.z = d.z;
            cam->up.x = u.x;
            cam->up.y = u.y;
            cam->up.z = u.z;
            if (reset != 0) {
                func_8004EF78(&pos, &cam->trk, 1);
            }
            func_800F1604(&cam->trk, &pos, &d);
            cam->f144 = rc->f34;
            break;
        case 5:
            if (reset != 0) {
                rc->f38 = 0;
            }
            d.x = mx;
            pos.x = mx;
            d.y = my;
            pos.y = my;
            d.z = mz;
            pos.z = mz;
            u.x = -p->trk.b[p->trk.idx].x;
            u.y = -p->trk.b[p->trk.idx].y;
            u.z = -p->trk.b[p->trk.idx].z;
            func_80056788(&u.x, &u.y, &u.z);
            d.x += u.x * 48.0f;
            d.y += u.y * 48.0f;
            d.z += u.z * 48.0f;
            t = rc->f38;
            k = 1.0f / (t * 0.05f + 1.0f);
            f = (1.0f - k) * 32.0f + k * 4096.0f;
            k = 1.0f / (t * 0.02f + 1.0f);
            c = (1.0f - k) * 96.0f + k * 2048.0f;
            pos.x += u.x * f;
            pos.y += u.y * f;
            pos.z += u.z * f;
            pos.x -= p->trk.c[p->trk.idx].x * c;
            pos.y -= p->trk.c[p->trk.idx].y * c;
            pos.z -= p->trk.c[p->trk.idx].z * c;
            if (reset == 0) {
                k = MIN(D_8017CC58 * 0.2f, 1.0f);
                {
                    q_305 = 1.0f - k;
                    pos.x = cam->pos.x * q_305 + pos.x * k;
                    pos.y = cam->pos.y * q_305 + pos.y * k;
                    pos.z = cam->pos.z * q_305 + pos.z * k;
                }
                k = MIN(D_8017CC58 * 0.3f, 1.0f);
                {
                    q_312 = 1.0f - k;
                    d.x = cam->at.x * q_312 + d.x * k;
                    d.y = cam->at.y * q_312 + d.y * k;
                    d.z = cam->at.z * q_312 + d.z * k;
                }
                k = MIN(D_8017CC58 * 0.1f, 1.0f);
                inv = 1.0f - k;
                u.x = cam->up.x * inv + u.x * k;
                u.y = cam->up.y * inv + u.y * k;
                u.z = cam->up.z * inv + u.z * k;
            }
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            cam->at.x = d.x;
            cam->at.y = d.y;
            cam->at.z = d.z;
            cam->up.x = u.x;
            cam->up.y = u.y;
            cam->up.z = u.z;
            if (reset != 0) {
                func_8004EF78(&pos, &cam->trk, 1);
            }
            func_800F1604(&cam->trk, &pos, &d);
            cam->f144 = rc->f34;
            rc->f38 += D_8017CC58;
            break;
        case 6:
            if (reset != 0) {
                rc->f38 = 0;
            }
            pos = rc->pos;
            d.x = mx;
            d.y = my;
            d.z = mz;
            d.x -= p->trk.c[p->trk.idx].x * 160.0f;
            d.y -= p->trk.c[p->trk.idx].y * 160.0f;
            d.z -= p->trk.c[p->trk.idx].z * 160.0f;
            d.x -= p->trk.b[p->trk.idx].x * 64.0f;
            d.y -= p->trk.b[p->trk.idx].y * 64.0f;
            d.z -= p->trk.b[p->trk.idx].z * 64.0f;
            {
                q_343 = rc->f38;
                f = (MIN(q_343 * 0.008333334f, 1.0f) <= 0.0f) ? 0.0f : MIN(q_343 * 0.008333334f, 1.0f);
            }
            f = 1.0f - (1.0f - f) * (1.0f - f);
            pos.x = pos.x * (1.0f - f) + d.x * f;
            pos.y = pos.y * (1.0f - f) + d.y * f;
            pos.z = pos.z * (1.0f - f) + d.z * f;
            if (reset == 0) {
                k = MIN(D_8017CC58 * 0.2f, 1.0f);
                s = 1.0f - k;
                {
                    f32 pk = pos.x * k;
                    pos.x = cam->pos.x * s + pk;
                }
                pos.y = cam->pos.y * s + pos.y * k;
                pos.z = cam->pos.z * s + pos.z * k;
            }
            cam->pos.x = pos.x;
            cam->pos.y = pos.y;
            cam->pos.z = pos.z;
            if (reset != 0) {
                func_8004EF78(&pos, &cam->trk, 1);
            }
            func_800F1604(&cam->trk, &pos, &u);
            func_80056788(&u.x, &u.y, &u.z);
            if (reset != 0) {
                cam->at.x = mx;
                cam->at.y = my;
                cam->at.z = mz;
                cam->up.x = -u.x;
                cam->up.y = -u.y;
                cam->up.z = -u.z;
            } else {
                {
                    q_374 = MIN(D_8017CC58 * 0.3f, 1.0f);
                    {
                        q_376 = 1.0f - q_374;
                        cam->at.x = cam->at.x * q_376 + mx * q_374;
                        cam->at.y = cam->at.y * q_376 + my * q_374;
                        cam->at.z = cam->at.z * q_376 + mz * q_374;
                    }
                }
                u.x = -u.x - (cam->at.x - mx) * 0.0078125f;
                u.y = -u.y - (cam->at.y - my) * 0.0078125f;
                u.z = -u.z - (cam->at.z - mz) * 0.0078125f;
                func_800567DC(&u.x, &u.y, &u.z);
                k = MIN(D_8017CC58 * 0.01f, 1.0f);
                inv_400 = 1.0f - k;
                cam->up.x = cam->up.x * inv_400 + u.x * k;
                cam->up.y = cam->up.y * inv_400 + u.y * k;
                cam->up.z = cam->up.z * inv_400 + u.z * k;
            }
            pos.x = rc->pos.x - mx;
            pos.y = rc->pos.y - my;
            pos.z = rc->pos.z - mz;
            d = rc->dir;
            func_80056788(&pos.x, &pos.y, &pos.z);
            func_80056788(&d.x, &d.y, &d.z);
            if (pos.x * d.x + pos.y * d.y + pos.z * d.z >= 0.0f) {
                rc->f38 += D_8017CC58;
            }
            cam->f144 = rc->f34;
            break;
        }
        D_8014D650 = 0;
    }
}
