typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f p[4]; u8 pad30[24]; f32 a, b, c; s32 i84, i88, i92, i96; } SB;
typedef struct { u8 pad[160]; s32 f160, f164; } MD;
typedef struct { s16 a, b; } TB;
typedef struct PL {
    Vec3f pos;
    MD *P32 m;
    u8 pad10[168];
    Vec3f v0;
    Vec3f v1;
    u8 padD0[456];
    Vec3f f298;
    u8 pad2A4[128];
    s32 f324;
    u8 pad328[4];
    s32 f32C;
    u8 pad330[4];
    Vec3f f334;
    u8 pad340[16];
    s32 f350;
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
    u8 pad354[220];
    u16 f432;
    u8 pad432[2];
#else
    u8 pad354[222];
    u16 f432;
#endif
    u8 pad434[300];
    s32 f560;
    u8 pad564[4];
    s32 f568;
    u8 pad56C[76];
    s32 f5B8;
    s32 f5BC;
    u8 pad5C0[148];
    struct PL *P32 next;
} PL;
typedef struct {
    u8 pad0[12];
    Vec3f pos;
    u8 pad18[6];
    s16 f1E;
    u8 pad20[272];
    MT mm[13];
    u8 pad470[128];
    PL *P32 owner;
    u8 pad4F4[12];
    Vec3f up;
    u8 pad50C[24];
    Vec3f dir;
    s32 state;
    s32 f534;
    s32 timer;
    s32 snd;
    u8 pad540[8];
    s32 f548;
    u8 pad54C[4];
    SB b;
} WP;
extern s32 D_8017CC58;
extern f32 D_8015BA34[];
extern TB D_8014D5B8[];
extern Vec3f D_8015C2EC[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
void func_8005E09C(PL *, s32, f32, s32, s32 *);
void func_8005CE14(s32);
f32 func_80058A00(f32, f32, f32);
void func_80112500(WP *, PL *);
void func_80112674(WP *, PL *);
void func_801121A4(WP *, PL *);
void func_80112350(WP *, PL *, s32, s32);
void func_80111E80(WP *);
void func_801252CC(WP *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_80057B74(Vec3f *, Vec3f *, Vec3f *);
void func_800567DC(f32 *, f32 *, f32 *);
PL *P32 func_800F7FA8(PC_DECL_AS(u16, s32));
PL *P32 func_800F7FC8(PC_DECL_AS(u16, s32));
void func_800FE714(PL *, Vec3f *, f32);

static inline f32 dot3(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_801213C8(WP * P32 w_) {
    WP *w = w_;
    Vec3f tmp;
    Vec3f e;
    Vec3f c;
    Vec3f d;
    Vec3f r;
    Vec3f q;
    MT m128;
    MT m192;
    MT m256;
    MT m320;
    WP *p;
    PL *o;
    PL *ob;
    Vec3f *u;
    SB *b;
    s32 n, more, j, k;
    f32 rate, t;

    p = w_;
    o = w->owner;
    b = &w->b;
    n = D_8017CC58;
    if (n >= 20) {
        n = 19;
    }
    rate = D_8015BA34[n];
    if (o->f5BC > 0) {
        o->f5BC -= D_8017CC58;
    }
    if (o->f5BC < 0) {
        o->f5BC = 0;
    }
    switch (w->state) {
    case 1:
        w->timer += D_8017CC58 * 384;
        if (w->timer > 32767) {
            w->timer = 0;
            w->state = 2;
            func_8005CFE0(122, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
                if (o->f568 != 0) {
                    func_8005E04C(o, 85, 1.1f, 0x10000);
                }
            }
        }
        break;
    case 2:
        b->a = func_80058A00(b->a, 130.0f, rate);
        if (b->a < 90.0f) {
            b->b = func_80058A00(b->b, -120.0f, rate);
        } else {
            b->b = func_80058A00(b->b, 10.0f, rate);
            if (120.0f <= b->a) {
                b->a = 120.0f;
            }
            if (0.0f <= b->b) {
                b->b = 0.0f;
                b->c = 0.001f;
                o->f324 = w->f534;
                o->f32C = D_8014D5B8[w->f534].b;
                o->f350 = 0;
                w->state = 3;
            }
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            w->state = 4;
            w->timer = 1200;
            w->snd = 0;
            o->f350 = 0;
            func_8005E04C(o, 66, 1.2f, 0x10000);
        }
        break;
    case 4:
        o->f5BC = 15;
        b->c += D_8017CC58 * 0.015f;
        if (1.0f <= b->c) {
            b->c = 1.0f;
        }
        b->i84 -= D_8017CC58 * 3;
        b->i88 -= D_8017CC58 * 4;
        b->i92 += D_8017CC58 * 2;
        b->i96 -= D_8017CC58 * 5;
        d.x = -o->f298.x;
        d.y = -o->f298.y;
        d.z = -o->f298.z;
        func_80057B74(&o->f334, &d, &e);
        func_800567DC(&d.x, &d.y, &d.z);
        func_800567DC(&e.x, &e.y, &e.z);
        c.x = o->pos.x + d.x * 30.0f;
        c.y = o->pos.y + d.y * 30.0f;
        c.z = o->pos.z + d.z * 30.0f;
        more = 1;
        ob = func_800F7FA8(PC_NUM_AS(u16, o->f432));
        if (ob == 0) {
            more = 0;
            ob = func_800F7FC8(PC_NUM_AS(u16, o->f432));
        }
        while (ob != 0) {
            if (ob != o) {
                r.x = ob->pos.x - c.x;
                r.y = ob->pos.y - c.y;
                r.z = ob->pos.z - c.z;
                t = dot3(&r, &e);
                if (-330.0f <= t && t <= 330.0f) {
                    q.x = e.x * t;
                    q.y = e.y * t;
                    q.z = e.z * t;
                    t = dot3(&r, &d);
                    if (-40.0f <= t && t <= 40.0f) {
                        t = dot3(&r, &o->f334);
                        if (-30.0f <= t && t <= 30.0f) {
                            func_800FE714(ob, &q, 1.0f);
                            ob->v0.x *= 0.1f;
                            ob->v0.y *= 0.1f;
                            ob->v0.z *= 0.1f;
                            ob->v1.x *= 0.1f;
                            ob->v1.y *= 0.1f;
                            ob->v1.z *= 0.1f;
                        }
                    }
                }
            }
            ob = ob->next;
            if (ob == 0 && more != 0) {
                more--;
                ob = func_800F7FC8(PC_NUM_AS(u16, o->f432));
            }
        }
        o->f5BC = 15;
        w->timer -= D_8017CC58;
        if (w->timer <= 0) {
            w->state = 5;
            o->f350 = 0;
            func_8005E04C(o, 67, 1.2f, 0x10000);
            if (w->snd != 0) {
                func_8005CE14(w->snd);
                w->snd = 0;
            }
        } else {
            func_8005E09C(o, 72, 0.75f, 55000, &w->snd);
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->a = func_80058A00(b->a, -10.0f, rate);
        if (b->a <= 0.0f) {
            b->a = 0.0f;
            w->state = 6;
            func_80112500(w, o);
        }
        break;
    case 6:
    case 7:
        func_80112674(w, o);
        break;
    }
    func_801121A4(w, o);
    func_80112350(w, o, o->m->f160, o->m->f164);
    func_80111E80(w);
    func_801252CC(p);
    if (p->f1E == 0) {
        return;
    }
    func_80058294(&w->mm[0], w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    func_80056980(&m128, b->a);
    func_80056ADC(&m128, &m192, -7.382044792175293f, 10.009401321411133f, 0.00032500000088475645f);
    func_80056EA8(&m192, &w->mm[0], &w->mm[1]);
    func_80056980(&m256, b->b);
    func_80056ADC(&m256, &m320, 0.0f, 44.429054260253906f, 0.0014400000218302011f);
    func_80056EA8(&m320, &w->mm[1], &w->mm[2]);
    m128.m[1] = -m128.m[1];
    m128.m[4] = -m128.m[4];
    func_80056ADC(&m128, &m192, 7.471275806427002f, 10.009401321411133f, 0.00032500000088475645f);
    func_80056EA8(&m192, &w->mm[0], &w->mm[3]);
    m256.m[1] = -m256.m[1];
    m256.m[4] = -m256.m[4];
    func_80056ADC(&m256, &m320, 0.0f, 44.41876983642578f, 0.0014400000218302011f);
    func_80056EA8(&m320, &w->mm[3], &w->mm[4]);
    if (w->state == 4) {
        func_80056E5C(&m128, b->c, b->c, 1.0f);
        func_80056ADC(&m128, &m192, -5.147584915161133f, 17.61480712890625f, 0.0005710000405088067f);
        func_80056EA8(&m192, &w->mm[2], &w->mm[5]);
        func_80056ADC(&m128, &m192, 5.106897830963135f, 17.674484252929688f, 0.0005730000557377934f);
        func_80056EA8(&m192, &w->mm[4], &w->mm[6]);
    }
    j = 0;
    for (k = 0; k < 4; k++) {
        if (k == 2) {
            j = 2;
        } else if (k == 3) {
            j = 4;
        }
        func_800576FC(&w->mm[j], &D_8015C2EC[k], &tmp);
        tmp.x += w->pos.x;
        tmp.y += w->pos.y;
        tmp.z += w->pos.z;
        b->p[k] = tmp;
    }
}
