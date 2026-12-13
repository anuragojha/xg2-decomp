typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f f0; Vec3f fC; f32 a1, a2; s32 idx0, idx1; } SB;
typedef struct { u8 pad[172]; f32 f172, f176; } MD;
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
    MT mm[3];
    u8 pad1F0[768];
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
    s32 f578;
} WP;
extern s32 D_8017CC58;
extern f32 D_8015BA34[];
extern Vec3f D_8015C10C[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
f32 func_80058A00(f32, f32, f32);
void func_80112500(WP *, PL *);
void func_80112674(WP *, PL *);
void func_801121A4(WP *, PL *);
void func_80112350(WP *, PL *, PC_DECL_AS(f32, s32), PC_DECL_AS(f32, s32));
void func_80111E80(WP *);
void func_801252CC(WP *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056850(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056A90(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_801114B8(PL *);
void func_8013FC48(PL *, Vec3f *, Vec3f *);

void func_8011C930(WP * P32 w_) {
    WP *w = w_;
    MT m32;
    MT m96;
    Vec3f t;
    Vec3f a;
    Vec3f c;
    WP *p;
    PL *o;
    SB *b;
    MT *m;
    s32 n, fired;
    f32 rate;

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
    w->f578 -= D_8017CC58;
    if (w->f578 <= 0) {
        w->f578 = 4;
        w->b.idx0++;
        w->b.idx1++;
        if (w->b.idx0 >= 18) {
            w->b.idx0 = 0;
        }
        if (w->b.idx1 >= 18) {
            w->b.idx1 = 0;
        }
    }
    switch (w->state) {
    case 1:
        w->timer += D_8017CC58 * 384;
        if (w->timer > 32767) {
            w->timer = 0;
            o->f324 = w->f534;
            o->f350 = 0;
            w->state = 3;
            func_8005CFE0(120, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
            }
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            w->state = 4;
            o->f350 = 0;
            if (o->f568 != 0) {
                func_8005E04C(o, 83, 1.0f, 0x10000);
            }
        }
        break;
    case 4:
        o->f5BC = 15;
        b->a1 = func_80058A00(b->a1, 10.0f, rate);
        b->a2 = func_80058A00(b->a2, -10.0f, rate);
        if (0.0f <= b->a1) {
            b->a1 = 0.0f;
            b->a2 = 0.0f;
            o->f5BC = 15;
            w->state = 5;
            o->f350 = 0;
            func_801114B8(o);
            fired = 1;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->a1 = func_80058A00(b->a1, -40.0f, rate);
        b->a2 = func_80058A00(b->a2, 30.0f, rate);
        if (b->a1 <= -30.0f) {
            b->a1 = -30.0f;
            b->a2 = 20.0f;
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
    func_80112350(w, o, PC_ARG_AS(f32, s32, o->m->f172), PC_ARG_AS(f32, s32, o->m->f176));
    func_80111E80(w);
    func_801252CC(p);
    if (p->f1E == 0 && fired == 0) {
        return;
    }
    func_80056850(&m32, b->a1);
    func_80056ADC(&m32, &m32, 0.0f, b->a2, 0.0f);
    func_80058294(&m96, w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    m = &w->mm[0];
    func_80056EA8(&m32, &m96, m);
    if (w->state - 5U >= 2 || fired != 0) {
        func_80056A90(&m32, -22.633368f, -16.79372f, 13.993795f);
        func_80056EA8(&m32, m, &w->mm[1]);
        func_80056A90(&m32, 22.598276f, -16.79372f, 13.993795f);
        func_80056EA8(&m32, m, &w->mm[2]);
        if (fired != 0) {
            t.x = t.y = t.z = 0.0f;
            func_800576FC(&w->mm[1], &t, &a);
            func_800576FC(&w->mm[2], &t, &c);
            a.x += w->pos.x;
            a.y += w->pos.y;
            a.z += w->pos.z;
            c.x += w->pos.x;
            c.y += w->pos.y;
            c.z += w->pos.z;
            func_8013FC48(o, &a, &c);
        }
    }
    func_800576FC(m, &D_8015C10C[b->idx0], &a);
    b->f0.x = a.x + w->pos.x;
    b->f0.y = a.y + w->pos.y;
    b->f0.z = a.z + w->pos.z;
    func_800576FC(m, &D_8015C10C[b->idx1], &a);
    b->fC.x = a.x + w->pos.x;
    b->fC.y = a.y + w->pos.y;
    b->fC.z = a.z + w->pos.z;
}