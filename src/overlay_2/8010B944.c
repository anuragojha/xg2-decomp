typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[16]; } MT;
typedef struct { s16 f0; s16 idx; s16 h[2]; V3 p[2]; V3 q[2]; V3 n[2]; V3 t[2]; V3 r0; f32 f74; f32 f78; f32 f7C; s32 f80; s32 f84; } PS;
typedef struct { V3 n; u8 padC[0x18 - 0xC]; s32 type; u8 pad1C[0x38 - 0x1C]; } HT;
typedef struct {
    MT m;
    V3 dir;
    u8 pad4C[0x58 - 0x4C];
    V3 pos;
    V3 vel;
    V3 sm;
    f32 f7C;
    f32 f80;
    u8 pad84[4];
    f32 rad;
    f32 speed;
    s32 f90;
    u8 pad94[0xA0 - 0x94];
    s16 timer;
    s16 state;
    s16 type;
    s16 fA6;
    s16 fA8;
    s16 fAA;
    s16 fAC;
    s16 bounces;
    s16 fB0;
    u8 padB2[2];
} BL;
typedef struct { BL b[50]; u8 pad[0x26AE - 50 * 0xB4]; s16 count; } POOL;
typedef struct { u8 pad[0x560]; s32 f560; u8 pad564[0x654 - 0x564]; struct PL *P32 next; } PL;
extern POOL D_80168FC0;
extern s32 D_8017CC58;
extern s32 D_8017C958;
extern u8 D_80170880[];
PL *P32 func_800F7FA8(s32);
PL *P32 func_800F805C(s32);
PL *P32 func_800F8034(s32);
s32 func_8010DFF8(PL *, V3 *, V3 *, V3 *, f32);
void func_800FDD50(V3 *, V3 *, s32, HT *);
void func_800F1604(PS *, V3 *, V3 *);
void func_80057B74(V3 *, V3 *, V3 *);
void func_80056788(f32 *, f32 *, f32 *);
void func_8005DF20(f32, f32, f32, f32, f32, f32, s32, s32, f32, s32);
f32 func_80058A00(f32, f32, f32);
void func_8010DDAC(BL *);
void func_80100DD8(void *, V3 *, V3 *, V3 *);
void func_80101474(void *, V3 *, V3 *, V3 *);
void func_80101CC0(void *, V3 *, V3 *, V3 *);
void func_80056980(BL *, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(BL *, MT *, BL *);
f32 sqrtf(f32);

#ifdef TARGET_PC
/* at 60 fps a frame is usually one tick (D_8017CC58 = 1), and a shot that touches the track is slid along it
   every tick instead of every second tick as on the N64, so shots skimming the ground crawled. The PC wrapper
   below runs this update in pairs of ticks; xg2_shot_lead (0 or 1 tick) tells the shot drawing (8010C1EC) how
   far ahead to show the shots on the frames in between. */
#define func_8010B944 xg2_shots_step
#endif
void func_8010B944(void) {
    HT hit;
    V3 prev;
    V3 out;
    V3 ux;
    V3 res;
    V3 dv;
    V3 uy;
    PS ps;
    V3 nv;
    MT m;
    BL *b;
    PL *p;
    s32 i;
    s32 dead;
    s32 list;
    f32 len, d, c, k, r;
    V3 *vp;

    if (D_80168FC0.count != 0) {
        for (i = 0; i < 50; i++) {
            b = &D_80168FC0.b[i];
            if (b->state == 0) {
                continue;
            }
            b->timer -= (u16)D_8017CC58;
            dead = b->timer < 1;
            if (b->state == 2) {
                if (dead) {
                    b->state = 0;
                    D_80168FC0.count--;
                }
                continue;
            }
            list = 2;
            if (!dead) {
                prev = b->pos;
                dv.x = b->vel.x * D_8017CC58;
                dv.y = b->vel.y * D_8017CC58;
                dv.z = b->vel.z * D_8017CC58;
                b->pos.x += dv.x;
                b->pos.y += dv.y;
                b->pos.z += dv.z;
                p = func_800F7FA8(b->f90);
                if (p == 0) {
                    list = 1;
                    p = func_800F805C(b->f90);
                    if (p == 0) {
                        list = 0;
                        p = func_800F8034(b->f90);
                    }
                }
                while (p != 0) {
                    if (!(b->type >= 6 && b->type < 10 && p->f560 != 0)) {
                        if ((b->timer < 191 && b->type != 16) || b->fB0 != p->f560) {
                            if (func_8010DFF8(p, &prev, &dv, &res, b->rad) != 0) {
                                b->pos = res;
                                dead = 1;
                                p = 0;
                            }
                        }
                    }
                    if (!dead) {
                        p = p->next;
                        if (p == 0 && list == 2) {
                            list = 1;
                            p = func_800F805C(b->f90);
                            if (p == 0) {
                                list = 0;
                                p = func_800F8034(b->f90);
                            }
                        } else if (p == 0 && list == 1) {
                            list = 0;
                            p = func_800F8034(b->f90);
                        }
                    }
                }
                if (!dead) {
                    func_800FDD50(&prev, &b->pos, 20, &hit);
                    if (!((hit.type > 0 && b->bounces == 0) || hit.type == 4)) {
                        if (hit.n.x != 0.0f || hit.n.y != 0.0f || hit.n.z != 0.0f) {
                        if (hit.type > 0) {
                            ps.idx = b->fA8;
                            ps.h[0] = b->fAA;
                            ps.h[1] = b->fAC;
                            func_800F1604(&ps, &b->pos, &out);
                            if (*(s32 *)ps.h == -1 && D_8017C958 == 0) {
                                out.x = 0.0f;
                                out.z = 0.0f;
                                out.y = 1.0f;
                            } else {
                                func_80057B74(&ps.n[ps.idx], &ps.t[ps.idx], &out);
                                func_80056788(&out.x, &out.y, &out.z);
                            }
                            b->dir.x = out.x;
                            b->dir.y = out.y;
                            b->dir.z = out.z;
                            if (b->bounces != 0) {
                                b->bounces--;
                            }
                            prev = hit.n;
                            len = sqrtf(prev.x * prev.x + prev.y * prev.y + prev.z * prev.z);
                            if (len != 0.0f) {
                                d = prev.x * out.x + prev.y * out.y + prev.z * out.z;
                                c = d / len;
                                if (-0.95f < c && c < 0.95f) {
                                    prev.x -= out.x * d;
                                    prev.y -= out.y * d;
                                    prev.z -= out.z * d;
                                }
                            }
                            func_80056788(&prev.x, &prev.y, &prev.z);
                            vp = &b->vel;
                            len = vp->x * prev.x + vp->y * prev.y + vp->z * prev.z;
                            len *= 2.0f;
                            prev.x *= len;
                            prev.y *= len;
                            prev.z *= len;
                            nv.x = b->vel.x - prev.x;
                            nv.y = b->vel.y - prev.y;
                            nv.z = b->vel.z - prev.z;
                            func_80056788(&nv.x, &nv.y, &nv.z);
                            b->vel.x = nv.x * b->speed;
                            b->vel.y = nv.y * b->speed;
                            b->vel.z = nv.z * b->speed;
                            b->dir.x = nv.x;
                            b->dir.y = nv.y;
                            b->dir.z = nv.z;
                            if (b->type < 5) {
                                func_8005DF20(b->pos.x, b->pos.y, b->pos.z, b->vel.x, b->vel.y, b->vel.z, 58, 0, 1.0f, 50000);
                            }
                            b->fA8 = ps.idx;
                            b->fAA = ps.h[0];
                            b->fAC = ps.h[1];
                        } else {
                            prev.x = b->vel.x;
                            prev.y = b->vel.y;
                            prev.z = b->vel.z;
                            if (b->type == 5) {
                                prev.x *= D_8017CC58;
                                prev.y *= D_8017CC58;
                                prev.z *= D_8017CC58;
                            }
                            prev.x += hit.n.x;
                            prev.y += hit.n.y;
                            prev.z += hit.n.z;
                            func_80056788(&prev.x, &prev.y, &prev.z);
                            b->vel.x = prev.x * b->speed;
                            b->vel.y = prev.y * b->speed;
                            b->vel.z = prev.z * b->speed;
                            b->dir.x = prev.x;
                            b->dir.y = prev.y;
                            b->dir.z = prev.z;
                        }
                        }
                    } else {
                        dead = 1;
                    }
                    r = 1024.0f;
                    b->sm.x = func_80058A00(b->sm.x, b->vel.x, r);
                    b->sm.y = func_80058A00(b->sm.y, b->vel.y, r);
                    b->sm.z = func_80058A00(b->sm.z, b->vel.z, r);
                    b->f80 += D_8017CC58 * 20.0f;
                    if (b->f7C <= b->f80) {
                        b->f80 = b->f7C;
                    }
                }
            }
            if (dead) {
                func_8010DDAC(b);
                switch (b->type) {
                case 0:
                case 1:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 16:
                    b->timer = 17;
                    b->state = 2;
                    b->fA6 = 0;
                    break;
                case 2:
                    func_80100DD8(&D_80170880[b->fB0 * 0x668], &b->pos, &b->vel, &b->dir);
                    b->state = 0;
                    D_80168FC0.count--;
                    break;
                case 3:
                    func_80101474(&D_80170880[b->fB0 * 0x668], &b->pos, &b->vel, &b->dir);
                    b->state = 0;
                    D_80168FC0.count--;
                    break;
                case 4:
                    func_80101CC0(&D_80170880[b->fB0 * 0x668], &b->pos, &b->vel, &b->dir);
                    b->state = 0;
                    D_80168FC0.count--;
                    break;
                }
            }
            if (!dead) {
                func_80056980(b, -b->timer);
                if (b->type == 3 || b->type == 4) {
                    func_80058294(&m, b->vel.x, b->vel.y, b->vel.z, b->dir.x, b->dir.y, b->dir.z);
                    func_80056EA8(b, &m, b);
                }
            }
        }
    }
}
#ifdef TARGET_PC
#undef func_8010B944
s32 xg2_shot_lead;
void func_8010B944(void) {
    s32 total = D_8017CC58 + xg2_shot_lead;
    s32 frame = D_8017CC58;
    xg2_shot_lead = total & 1;
    if (total >= 2) {
        D_8017CC58 = total & ~1;
        xg2_shots_step();
        D_8017CC58 = frame;
    }
}
#endif
