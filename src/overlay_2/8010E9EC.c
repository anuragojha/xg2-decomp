typedef struct { f32 x, y, z; } V3;
typedef struct { f32 f0, f4, f8, f12, f16, f20; s32 f24, f28, f32, f36; u8 pad[4]; s32 f44; u8 pad2[4]; s32 f52; } CR;
typedef struct { s16 f0, idx, i4, i6; V3 a[2]; V3 b[2]; V3 c[2]; V3 d[2]; f32 f68[4]; f32 f78, f7C; 
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
u16 h82, h80;
#else
u16 h80, h82;
#endif
 u8 pad84[4]; } TP;
typedef struct PL_ { f32 x, y, z; u8 padC[0x558 - 0xC]; s32 f558; u8 pad55C[0x598 - 0x55C]; s32 f598; u8 pad59C[0x5A8 - 0x59C]; s32 f5A8; u8 pad5AC[0x654 - 0x5AC]; struct PL_ *P32 next; u8 pad658[0x10]; } PL;
typedef struct {
    V3 vel;
    V3 up;
    u8 f18[0xC];
    V3 f24;
    u8 pad30[4];
    V3 f34;
    u8 pad40[0xC];
    V3 trail[16];
    s16 sp[3][16][3];
    u8 pad22C[8];
    PL *P32 owner;
    PL *P32 target;
    u8 pad23C[0x248 - 0x23C];
    s32 seg;
    u16 trk[3];
    u8 pad252[4];
    s16 ang;
    s16 dang;
    s16 vis;
    s16 n;
    s16 cur;
    u8 pad260[2];
    s16 state;
    s16 timer;
    u8 pad266[2];
    s16 lock;
    s16 cool;
    s16 wob;
    u8 pad26E[2];
    s16 spd;
    u8 pad272[0x298 - 0x272];
    V3 pos;
    u8 pad2A4[0x2B8 - 0x2A4];
    s32 snd;
} W;
extern s32 D_8017CC58, D_8017C958, D_80091968, D_80168EAC;
extern PL D_80170880[];
f32 sqrtf(f32);
void func_800FDA98(V3 *, V3 *, s32, CR *);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
s32 func_800F3840(TP *t, Vec3f *p, Vec3f *q, Vec3f *v);
void func_80101474(s32, V3 *, V3 *, V3 *);
void func_80100DD8(s32, V3 *, V3 *, V3 *);
PL *P32 func_800F7FA8(s32);
PL *P32 func_800F7FC8(s32);
void func_8005CE14(s32 a0);
void func_8005E1B4(V3 *, V3 *, s32, f32, s32, s32 *);
s16 func_8007B768(PC_DECL_AS(u16, s32));
s16 func_80079F28(PC_DECL_AS(u16, s32));
s16 func_80058940(s32);
void func_800EED20(void *);
void func_800FFAFC(W *);

void func_8010E9EC(W * P32 o) {
    f32 dt;
    CR res;
    V3 sv;
    TP tp;
    V3 d;
    V3 c;
    V3 e;
    V3 f;
    s32 blink;
    s32 i;
    W *w;
    PL *p;
    s32 done;
    s32 k, j, a, m;
    f32 dot, len, best, r, sn, cs, s;

    PL * t;
    w = o;
    blink = 1;
    p = w->owner;
    for (i = 0; i < D_8017CC58; i++) {
        tp.idx = w->trk[0];
        tp.i4 = w->trk[1];
        tp.i6 = w->trk[2];
        done = 0;
        if (w->state != 999) {
            d = o->pos;
            o->pos.x += w->vel.x;
            o->pos.y += w->vel.y;
            o->pos.z += w->vel.z;
            func_800FDA98(&d, &o->pos, 50, &res);
            d.x = w->vel.x + res.f0;
            d.y = w->vel.y + res.f4;
            d.z = w->vel.z + res.f8;
            if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
                d.x = 0.1f;
                res.f0 += 0.1f;
            }
            func_80056788(&d.x, &d.y, &d.z);
            w->vel.x = d.x * 150.0f;
            w->vel.y = d.y * 150.0f;
            w->vel.z = d.z * 150.0f;
        }
        d = o->pos;
        if (w->state == 12 || w->state == 13) {
            f.x = -w->vel.x;
            f.y = -w->vel.y;
            f.z = -w->vel.z;
        } else {
            f = w->vel;
        }
        func_800F3840(&tp, &d, &c, &f);
        w->trk[0] = tp.idx;
        w->trk[1] = tp.i4;
        w->trk[2] = tp.i6;
        if (*(s32 *)&tp.i4 == -1) {
            if (D_8017C958 != 0) {
                w->seg = 0;
                goto norm;
            }
            func_80101474(0, &o->pos, &w->vel, &w->up);
            done = 1;
            w->state = 999;
            w->timer = w->n;
            goto sw;
        }
        if (D_8017C958 != 0) {
            w->seg = 0;
        } else {
            w->seg = tp.h82;
        }
    norm:
        func_80057B74(&tp.c[tp.idx], &tp.d[tp.idx], &c);
        func_80056788(&c.x, &c.y, &c.z);
        { V3 *b = &tp.b[tp.idx]; len = sqrtf(b->x * b->x + b->y * b->y + b->z * b->z); }
        c.x *= len;
        c.y *= len;
        c.z *= len;
        sv.x = c.x;
        sv.y = c.y;
        sv.z = c.z;
        w->vel.x += c.x + c.x;
        w->vel.y += c.y + c.y;
        w->vel.z += c.z + c.z;
    sw:
        switch (w->state) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if (w->target != 0) {
                d.x = w->target->x - o->pos.x;
                d.y = w->target->y - o->pos.y;
                d.z = w->target->z - o->pos.z;
                func_800567DC(&d.x, &d.y, &d.z);
                c = w->vel;
                func_80056788(&c.x, &c.y, &c.z);
                cs = d.x * c.x + d.y * c.y + d.z * c.z;
                if (cs < 0.6f) {
                    w->target = 0;
                    break;
                }
                if (w->target->f598 == 1) {
                    w->target = 0;
                    break;
                }
                d.x /= cs;
                d.y /= cs;
                d.z /= cs;
                d.x -= c.x;
                d.y -= c.y;
                d.z -= c.z;
                if (0.05f < sqrtf(d.x * d.x + d.y * d.y + d.z * d.z)) {
                    func_80056788(&d.x, &d.y, &d.z);
                    d.x *= 0.05f;
                    d.y *= 0.05f;
                    d.z *= 0.05f;
                }
                w->vel.x += d.x * 150.0f;
                w->vel.y += d.y * 150.0f;
                w->vel.z += d.z * 150.0f;
            } else if (w->lock != 0) {
                w->lock -= D_8017CC58;
                if (w->lock < 0) {
                    w->lock = 0;
                }
                d = w->vel;
                func_80056788(&d.x, &d.y, &d.z);
                best = 4096.0f;
                for (k = 0; k < D_80091968; k++) {
                    f32 s_b;
                    t = &D_80170880[k];
                    if (t == p) {
                        continue;
                    }
                    if (t->f558 == 255) {
                        continue;
                    }
                    if (t->f5A8 != 0) {
                        continue;
                    }
                    if (t->f598 == 1) {
                        continue;
                    }
                    e.x = t->x - o->pos.x;
                    e.y = t->y - o->pos.y;
                    e.z = t->z - o->pos.z;
                    s_b = e.x * d.x + e.y * d.y + e.z * d.z;
                    if (s_b < best && 0.0f < s_b) {
                        func_80056788(&e.x, &e.y, &e.z);
                        if (0.8f < e.x * d.x + e.y * d.y + e.z * d.z) {
                            best = s_b;
                            w->target = t;
                            w->lock = 120;
                        }
                    }
                }
            } else if (res.f24 > 0 && w->cool == 0) {
                func_80101474(0, &o->pos, &w->vel, &w->up);
                done = 1;
                w->state = 999;
                w->timer = w->n;
            }
            break;
        case 4:
        case 5:
        case 6:
            w->vis = 1;
            blink = 0;
            if (res.f24 > 0 && w->cool == 0) {
                func_80100DD8(0, &o->pos, &w->vel, &w->up);
                done = 1;
                w->state = 999;
                w->timer = w->n;
            } else if (res.f24 == 0) {
                w->vel.x += sv.x * -20.0f;
                w->vel.y += sv.y * -20.0f;
                w->vel.z += sv.z * -20.0f;
            }
            break;
        case 12:
        case 13:
            w->vis = 1;
            blink = 0;
            if (res.f24 > 0 && w->cool == 0) {
                func_80101474(0, &o->pos, &w->vel, &w->up);
                done = 1;
                w->state = 999;
                w->timer = w->n;
                break;
            }
            o->pos.x = tp.a[tp.idx].x;
            o->pos.y = tp.a[tp.idx].y;
            o->pos.z = tp.a[tp.idx].z;
            w->vel.x = tp.c[tp.idx].x * w->spd;
            w->vel.y = tp.c[tp.idx].y * w->spd;
            w->vel.z = tp.c[tp.idx].z * w->spd;
            if (w->wob >= 2048) {
                dt = tp.f7C;
                best = dt * 0.8f;
            } else {
                dt = tp.f78;
                best = dt * 0.8f;
            }
            sn = func_8007B768(PC_NUM_AS(u16, (w->wob * 16) & 0xFFF0));
            best = best * sn * 3.0517578125e-05f;
            sn = func_80079F28(PC_NUM_AS(u16, ((w->wob * 4 + 1024) & 0xFFF) << 4));
            dot = sn * 0.00152587890625f;
            d.x = tp.d[tp.idx].x * best + w->up.x * dot + w->up.x * 100.0f;
            d.y = tp.d[tp.idx].y * best + w->up.y * dot + w->up.y * 100.0f;
            d.z = tp.d[tp.idx].z * best + w->up.z * dot + w->up.z * 100.0f;
            o->pos.x += d.x;
            o->pos.y += d.y;
            o->pos.z += d.z;
            w->wob += 32;
            if (w->wob >= 4096) {
                w->wob -= 4096;
            }
            break;
        case 999:
            w->vis = 1;
            done = 1;
            blink = 0;
            break;
        }
        if (w->cool != 0) {
            w->cool--;
            if (w->cool < 0) {
                w->cool = 0;
            }
        }
        if (done == 0) {
            r = 80.0f;
            if (D_8017C958 != 0) {
                r = 160.0f;
            }
            m = 1;
            p = func_800F7FA8(w->seg);
            if (p == 0) {
                m = 0;
                p = func_800F7FC8(w->seg);
            }
            while (p != 0) {
                if (p != w->owner && p->f598 != 1) {
                    e.x = p->x - o->pos.x;
                    e.y = p->y - o->pos.y;
                    e.z = p->z - o->pos.z;
                    if (sqrtf(e.x * e.x + e.y * e.y + e.z * e.z) < r) {
                        switch (w->state) {
                        case 4:
                        case 5:
                        case 6:
                            func_80100DD8(0, &o->pos, &w->vel, &w->up);
                            break;
                        default:
                            func_80101474(0, &o->pos, &w->vel, &w->up);
                            break;
                        }
                        w->state = 999;
                        w->timer = w->n;
                        break;
                    }
                }
                p = p->next;
                if (p == 0 && m != 0) {
                    m--;
                    p = func_800F7FC8(w->seg);
                }
            }
        }
        if (w->timer > 0) {
            w->timer--;
        } else if (w->state == 999) {
            if (o->snd > 0) {
                func_8005CE14(o->snd);
                o->snd = 0;
            }
            D_80168EAC = 1;
        } else {
            switch (w->state) {
            case 4:
            case 5:
            case 6:
                func_80100DD8(0, &o->pos, &w->vel, &w->up);
                break;
            default:
                func_80101474(0, &o->pos, &w->vel, &w->up);
                break;
            }
            w->state = 999;
            w->timer = w->n;
        }
        if (blink != 0) {
            w->vis ^= 1;
        }
        if (w->vis != 0 && w->state != 99) {
            if (++w->cur >= w->n) {
                w->cur = 0;
            }
            j = w->cur;
            w->trail[j].x = o->pos.x;
            w->trail[j].y = o->pos.y;
            w->trail[j].z = o->pos.z;
            func_80057B74(&w->up, &w->vel, &c);
            func_80057B74(&w->vel, &c, &w->up);
            func_80056788(&c.x, &c.y, &c.z);
            func_80056788(&w->up.x, &w->up.y, &w->up.z);
            d = w->vel;
            func_80056788(&d.x, &d.y, &d.z);
            a = w->ang;
            for (k = 0; k < 3; k++) {
                sn = func_8007B768(PC_NUM_AS(u16, a));
                cs = func_80079F28(PC_NUM_AS(u16, a));
                d.x = (c.x * cs + w->up.x * sn) * 3.0517578125e-05f;
                d.y = (c.y * cs + w->up.y * sn) * 3.0517578125e-05f;
                d.z = (c.z * cs + w->up.z * sn) * 3.0517578125e-05f;
                func_80056788(&d.x, &d.y, &d.z);
                w->sp[k][j][0] = d.x * 4096.0f;
                w->sp[k][j][1] = d.y * 4096.0f;
                w->sp[k][j][2] = d.z * 4096.0f;
                a += 0x5555;
                a &= 0xFFFF;
            }
            a = func_80058940(16) << 12;
            sn = func_8007B768(PC_NUM_AS(u16, a));
            cs = func_80079F28(PC_NUM_AS(u16, a));
            w->trail[j].x += c.x * cs * 0.00030517578125f;
            w->trail[j].y += (c.y * cs + sn) * 0.00030517578125f;
            w->trail[j].z += c.z * cs * 0.00030517578125f;
            w->ang += w->dang;
        }
        if (D_80168EAC != 0) {
            break;
        }
    }
    if (D_80168EAC == 0) {
        s32 *ps = &o->snd;
        if (*ps >= 0) {
            func_8005E1B4(&o->pos, &w->vel, 62, 1.0f, 0x10000, ps);
        }
    }
    w->f24 = o->pos;
    w->f34 = w->vel;
    func_800EED20(w->f18);
    func_800FFAFC(o);
}
