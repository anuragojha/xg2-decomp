typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f pt[4]; u8 pad30[12]; s32 sub; f32 spin, a1, a2; } SB;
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
    MT mm[5];
    u8 pad270[640];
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
extern Vec3f D_8015C0AC[];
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
void func_800568E8(MT *, f32);
void func_80056980(MT *, f32);
void func_80056850(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_80139840(PL *, Vec3f *);
void func_801114B8(PL *);

void func_80119260(WP * P32 w_) {
    MT m32;
    MT m96;
    MT m160;
    Vec3f a;
    Vec3f b2;
    Vec3f b1;
    MT m272;
    MT m336;
    MT m400;
    MT m464;
    MT m528;
    MT m592;
    Vec3f v;
    WP *w = w_;
    WP *p;
    PL *o;
    SB *b;
    s32 n, fired, i;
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
    switch (w->state) {
    case 1:
        b->spin += D_8017CC58 * 3.0f;
        if (b->spin >= 360.0f) {
            b->spin -= 360.0f;
        }
        w->timer += D_8017CC58 * 384;
        if (w->timer > 32767) {
            w->timer = 0;
            o->f324 = w->f534;
            o->f350 = 0;
            w->state = 3;
            func_8005CFE0(129, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
            }
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else {
            b->spin += D_8017CC58 * 3.0f;
            if (b->spin >= 360.0f) {
                b->spin -= 360.0f;
            }
            if (o->f350 != 0) {
                w->state = 4;
                w->timer = 0;
                b->sub = 0;
                if (o->f568 != 0) {
                    func_8005E04C(o, 84, 1.0f, 0x10000);
                }
            }
        }
        break;
    case 4:
        o->f5BC = 15;
        switch (b->sub) {
        case 0:
            b->spin = func_80058A00(b->spin, 380.0f, rate);
            if (b->spin >= 360.0f) {
                b->spin = 360.0f;
                b->sub = 1;
                if (o->f568 != 0) {
                    func_8005E04C(o, 83, 0.8f, 0x10000);
                }
            }
            break;
        case 1:
            b->a1 = func_80058A00(b->a1, -60.0f, rate);
            b->a2 = func_80058A00(b->a2, -20.0f, rate);
            if (b->a1 <= -50.0f) {
                fired = 1;
                b->a1 = -50.0f;
                b->a2 = -20.0f;
                w->state = 5;
                o->f350 = 0;
            }
            break;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->a1 = func_80058A00(b->a1, 10.0f, rate);
        b->a2 = func_80058A00(b->a2, -120.0f, rate);
        if (0.0f <= b->a1) {
            b->a1 = 0.0f;
            b->a2 = -150.0f;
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
    func_80112350(w, o, PC_ARG_AS(f32, s32, o->m->f172 + 30.0f), PC_ARG_AS(f32, s32, o->m->f176));
    func_80111E80(w);
    func_801252CC(p);
    if (p->f1E == 0 && fired == 0) {
        return;
    }
    func_80058294(&m160, w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    func_800568E8(&m32, 180.0f);
    func_80056980(&m272, b->a1);
    func_80056EA8(&m272, &m32, &m336);
    func_80056980(&m400, b->a2);
    func_80056ADC(&m400, &m464, 24.81612205505371f, 0.0f, 0.0f);
    func_80056EA8(&m464, &m272, &m528);
    func_80056EA8(&m528, &m32, &m592);
    func_80056EA8(&m272, &m160, &w->mm[0]);
    func_80056EA8(&m528, &m160, &w->mm[1]);
    func_80056EA8(&m336, &m160, &w->mm[2]);
    func_80056EA8(&m592, &m160, &w->mm[3]);
    if (w->state - 5U >= 2 || fired != 0) {
        a.x = 40.18966f;
        a.y = 0.0f;
        a.z = 0.0f;
        func_800576FC(&m528, &a, &b1);
        func_800576FC(&m592, &a, &b2);
        a.x = (b1.x + b2.x) * 0.5f;
        a.y = (b1.y + b2.y) * 0.5f;
        a.z = (b1.z + b2.z) * 0.5f;
        func_80056850(&m32, b->spin);
        func_80056ADC(&m32, &m96, a.x, a.y, a.z);
        func_80056EA8(&m96, &m160, &w->mm[4]);
        if (fired != 0) {
            a.x += w->pos.x;
            a.y += w->pos.y;
            a.z += w->pos.z;
            func_80139840(o, &a);
            func_801114B8(o);
        }
    }
    for (i = 0; i < 4; i++) {
        func_800576FC(&w->mm[i], &D_8015C0AC[i], &v);
        b->pt[i].x = w->pos.x + v.x;
        b->pt[i].y = w->pos.y + v.y;
        b->pt[i].z = w->pos.z + v.z;
    }
}