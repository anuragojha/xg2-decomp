typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f f0; Vec3f fC; u8 pad18[12]; s32 cnt; f32 ang; } SB;
typedef struct { u8 pad[160]; s32 f160, f164; } MD;
typedef struct {
    u8 pad0[12];
    MD *P32 m;
    u8 pad10[788];
    s32 f324;
    u8 pad328[40];
    s32 f350;
    u8 pad354[524];
    s32 f560;
    u8 pad564[4];
    s32 f568;
    u8 pad56C[76];
    s32 f5B8;
    s32 f5BC;
} PL;
typedef struct {
    u8 pad0[12];
    Vec3f pos;
    u8 pad18[6];
    s16 f1E;
    u8 pad20[272];
    MT m304;
    MT m368;
    MT m432;
    MT mt[8];
    u8 pad3F0[256];
    PL *P32 owner;
    u8 pad4F4[12];
    Vec3f up;
    u8 pad50C[24];
    Vec3f dir;
    s32 state;
    s32 f534;
    s32 timer;
    u8 pad53C[12];
    s32 f548;
    u8 pad54C[4];
    SB b;
} WP;
extern s32 D_8017CC58;
extern f32 D_8015BA34[];
extern Vec3f D_8015C004[], D_8015C04C[], D_8015C094, D_8015C0A0;
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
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
void func_80056EA8(MT *, MT *, MT *);
void func_80056A90(MT *, f32, f32, f32);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_80100704(PL *, Vec3f *, Vec3f *);

void func_80118600(WP * P32 w_) {
    WP *w = w_;
    MT mtx;
    MT m2;
    Vec3f t;
    Vec3f a;
    Vec3f d;
    Vec3f v;
    WP *p;
    PL *o;
    SB *b;
    MT *m;
    s32 j, n, prev, fired, i, cnt;
    f32 rate;

    prev = -1;
    fired = 0;
    p = w;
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
            func_8005CFE0(121, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
                if (o->f568 != 0) {
                    func_8005E04C(o, 84, 1.0f, 0x10000);
                }
            }
        }
        break;
    case 2:
        b->ang = func_80058A00(b->ang, 60.0f, rate);
        if (b->ang >= 53.0f) {
            b->ang = 53.0f;
            o->f324 = w->f534;
            o->f350 = 0;
            w->state = 3;
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            w->state = 4;
            w->timer = 0;
        }
        break;
    case 4:
        o->f5BC = 15;
        if (w->timer > 0) {
            w->timer -= D_8017CC58;
        } else if (b->cnt < 0) {
            w->state = 5;
            o->f350 = 0;
            if (o->f568 != 0) {
                func_8005E04C(o, 84, 1.0f, 0x10000);
            }
        } else {
            w->timer = 5;
            prev = b->cnt;
            fired = 1;
            b->cnt = prev - 1;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->ang = func_80058A00(b->ang, -10.0f, rate);
        if (b->ang <= 0.0f) {
            b->ang = 0.0f;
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
    if (p->f1E == 0 && fired == 0) {
        return;
    }
    m = &w->m304;
    func_80058294(m, w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    func_80056980(&mtx, b->ang);
    func_80056ADC(&mtx, &m2, 0.0f, 15.096753f, 0.000489f);
    func_80056EA8(&m2, m, &w->m368);
    mtx.m[1] = -mtx.m[1];
    mtx.m[4] = -mtx.m[4];
    func_80056ADC(&mtx, &m2, 0.0f, 15.096753f, 0.000489f);
    func_80056EA8(&m2, m, &w->m432);
    if (w->state - 2U < 3 || w->state == 7) {
        cnt = prev;
        if (cnt == -1) {
            cnt = b->cnt;
        }
        cnt++;
        j = 0;
        for (i = 0; i < cnt; i++) {
            func_80056A90(&mtx, D_8015C004[i].x, D_8015C004[i].y, D_8015C004[i].z);
            func_80056EA8(&mtx, m, &w->mt[j++]);
            if (prev == i) {
                t.x = D_8015C004[i].x;
                t.y = D_8015C004[i].y;
                t.z = D_8015C004[i].z;
                func_800576FC(m, &t, &a);
                t.x = D_8015C04C[i].x;
                t.y = D_8015C04C[i].y;
                t.z = D_8015C04C[i].z;
                func_800576FC(m, &t, &d);
                d.x -= a.x;
                d.y -= a.y;
                d.z -= a.z;
                a.x += w->pos.x;
                a.y += w->pos.y;
                a.z += w->pos.z;
                func_80100704(o, &a, &d);
            }
        }
    }
    func_800576FC(&w->m368, &D_8015C094, &v);
    b->f0.x = w->pos.x + v.x;
    b->f0.y = w->pos.y + v.y;
    b->f0.z = w->pos.z + v.z;
    func_800576FC(&w->m432, &D_8015C0A0, &v);
    b->fC.x = w->pos.x + v.x;
    b->fC.y = w->pos.y + v.y;
    b->fC.z = w->pos.z + v.z;
}