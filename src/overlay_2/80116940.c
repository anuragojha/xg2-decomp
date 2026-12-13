typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f pts[4]; Vec3f f30; Vec3f f3C; f32 a1, a2, a3; u8 pad54[8]; s32 type; } SB;
typedef struct { u8 pad[160]; s32 f160, f164; } MD;
typedef struct { s16 f0, f2; } T4;
typedef struct {
    u8 pad0[12];
    MD *P32 m;
    u8 pad10[788];
    s32 f324;
    u8 pad328[4];
    s32 f32C;
    u8 pad330[32];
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
    MT mm[6];
    u8 pad2B0[576];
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
extern f32 D_8015B9E0[], D_8015BA34[];
extern T4 D_8014D5B8[];
extern Vec3f D_8015BFB0[], D_8015BFE0, D_8015BFEC;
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
void func_800568E8(MT *, f32);
void func_80056980(MT *, f32);
void func_80056A90(MT *, f32, f32, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_8010E458(PL *, SB *, s32);
void func_801114B8(PL *);

void func_80116940(WP * P32 w_) {
    WP *w = w_;
    MT mtx;
    MT m2;
    Vec3f t;
    Vec3f a;
    WP *p;
    PL *o;
    SB *b;
    s32 n, fired, i, cnt, k;
    f32 r2, rate;

    fired = 0;
    p = w;
    o = w->owner;
    b = &w->b;
    n = D_8017CC58;
    if (n >= 20) {
        n = 19;
    }
    r2 = D_8015B9E0[n];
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
            func_8005CFE0(116, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
                if (o->f568 != 0) {
                    func_8005E04C(o, 85, 1.0f, 0x10000);
                }
            }
        }
        break;
    case 2:
        b->a3 = func_80058A00(b->a3, -17.0f, r2);
        if (b->a3 <= -15.0f) {
            b->a3 = -15.0f;
        }
        b->a1 = func_80058A00(b->a1, -100.0f, rate);
        if (b->a1 <= -60.0f) {
            if (b->a1 <= -90.0f) {
                b->a1 = -90.0f;
            }
            b->a2 = func_80058A00(b->a2, 100.0f, rate);
            if (90.0f <= b->a2) {
                b->a2 = 90.0f;
                w->state = 3;
                o->f350 = 0;
                o->f324 = w->f534;
                o->f32C = D_8014D5B8[w->f534].f2;
            }
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            fired = 1;
            o->f5BC = 15;
            o->f350 = 0;
            w->state = 5;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->a3 = func_80058A00(b->a3, 2.0f, rate);
        if (0.0f <= b->a3) {
            b->a3 = 0.0f;
        }
        b->a1 = func_80058A00(b->a1, 10.0f, rate);
        b->a2 = func_80058A00(b->a2, -10.0f, rate);
        if (0.0f <= b->a1) {
            b->a1 = 0.0f;
            b->a2 = 0.0f;
            b->a3 = 0.0f;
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
    func_80058294(&w->mm[0], w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    cnt = 4;
    k = 2;
    func_80056A90(&mtx, 0.0f, b->a3, 0.0f);
    func_80056EA8(&mtx, &w->mm[0], &w->mm[1]);
    func_80056980(&m2, b->a2);
    func_80056ADC(&m2, &mtx, -19.936495f, 30.104351f, -18.926315f);
    func_80056EA8(&mtx, &w->mm[1], &w->mm[2]);
    m2.m[1] = -m2.m[1];
    m2.m[4] = -m2.m[4];
    func_80056ADC(&m2, &mtx, 19.973906f, 30.104351f, -18.926315f);
    func_80056EA8(&mtx, &w->mm[1], &w->mm[3]);
    if (b->type == 13) {
        k = cnt;
        func_80056980(&m2, b->a1);
        cnt = 6;
        func_80056ADC(&m2, &mtx, -20.015028f, 30.103146f, 18.331303f);
        func_80056EA8(&mtx, &w->mm[1], &w->mm[4]);
        m2.m[1] = -m2.m[1];
        m2.m[4] = -m2.m[4];
        func_80056ADC(&m2, &mtx, 19.973906f, 30.103146f, 18.331303f);
        func_80056EA8(&mtx, &w->mm[1], &w->mm[5]);
    }
    if (w->state - 5U >= 2 || fired != 0) {
        func_800568E8(&m2, 180.0f);
        for (i = 0; i < k; i++) {
            func_80056ADC(&m2, &mtx, D_8015BFB0[i].x, D_8015BFB0[i].y, D_8015BFB0[i].z);
#ifdef TARGET_PC
            /* (C leaves open whether cnt - k sees cnt before or after cnt++; MSVC increments first. The N64 reads
             * both before the increment: tools/evalorder.py) */
            func_80056EA8(&mtx, &w->mm[cnt - k], &w->mm[cnt]);
            cnt++;
#else
            func_80056EA8(&mtx, &w->mm[cnt - k], &w->mm[cnt++]);
#endif
        }
        if (fired != 0) {
            t.x = 0.0f;
            t.y = 0.0f;
            t.z = 0.0f;
            for (i = 0; i < k; i++, cnt++) {
                func_800576FC(&w->mm[cnt - k], &t, &a);
                b->pts[i].x = a.x + w->pos.x;
                b->pts[i].y = a.y + w->pos.y;
                b->pts[i].z = a.z + w->pos.z;
            }
            func_8010E458(o, b, k);
            func_801114B8(o);
        }
    }
    func_800576FC(&w->mm[1], &D_8015BFE0, &a);
    b->f30.x = w->pos.x + a.x;
    b->f30.y = w->pos.y + a.y;
    b->f30.z = w->pos.z + a.z;
    func_800576FC(&w->mm[1], &D_8015BFEC, &a);
    b->f3C.x = w->pos.x + a.x;
    b->f3C.y = w->pos.y + a.y;
    b->f3C.z = w->pos.z + a.z;
}