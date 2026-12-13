typedef struct { f32 m[16]; } MT;
typedef struct { u8 pad0[12]; Vec3f pos; u8 pad18[28]; } LT;
typedef struct { LT l0, l1; f32 a, b, c, d, e; s32 cnt, sub, f132, blink, btimer; } SB;
typedef struct { u8 pad[160]; f32 f160, f164; } MD;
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
extern f32 D_8015BADC[];
extern Vec3f D_8015BEB4[];
extern Vec3f D_8015BECC[];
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
void func_80056A90(MT *, f32, f32, f32);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_80056788(f32 *, f32 *, f32 *);
void func_80125458(PL *, Vec3f *, Vec3f *);
void func_800EED20(LT *);

void func_801126FC(WP * P32 w_) {
    WP *w = w_;
    MT m32;
    MT m96;
    MT m160;
    Vec3f v;
    Vec3f o1;
    Vec3f o2;
    WP *p;
    PL *o;
    SB *b;
    s32 n, fired;
    f32 rate, rate2;

    p = w_;
    fired = 0;
    o = w->owner;
    b = &w->b;
    n = D_8017CC58;
    if (n >= 20) {
        n = 19;
    }
    rate = D_8015BA34[n];
    rate2 = D_8015BADC[n];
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
            o->f350 = 0;
            o->f324 = w->f534;
            w->state = 3;
            func_8005CFE0(115, o->f560);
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
            b->sub = 0;
            w->timer = 10;
            if (o->f568 != 0) {
                func_8005E04C(o, 83, 1.0f, 0x10000);
            }
        }
        break;
    case 4:
        o->f5BC = 15;
        switch (b->sub) {
        case 0:
            b->d = func_80058A00(b->d, 90.0f, rate);
            b->a = func_80058A00(b->a, 20.0f, rate);
            b->b = func_80058A00(b->b, 70.0f, rate);
            if (50.0f <= b->b) {
                b->sub = 1;
                if (o->f568 != 0) {
                    func_8005E04C(o, 83, 1.0f, 0x10000);
                }
            }
            break;
        case 1:
            b->d = func_80058A00(b->d, 90.0f, rate);
            b->a = func_80058A00(b->a, 20.0f, rate);
            if (b->b < 65.0f) {
                b->b = func_80058A00(b->b, 70.0f, rate);
            }
            b->c = func_80058A00(b->c, 70.0f, rate);
            if (65.0f <= b->c) {
                b->b = 65.0f;
                b->c = 65.0f;
                b->a = 20.0f;
                b->d = 90.0f;
                b->sub = 4;
            }
            break;
        case 4:
            fired = 1;
            b->sub = 5;
            b->f132 = 0;
            break;
        case 5:
            b->e = func_80058A00(b->e, -30.0f, rate2);
            if (b->e <= -25.0f) {
                b->e = -25.0f;
                b->sub = 6;
            }
            break;
        case 6:
            b->e = func_80058A00(b->e, 10.0f, rate2);
            if (0.0f <= b->e) {
                b->e = 0.0f;
                if (--b->cnt != 0) {
                    b->sub = 4;
                } else {
                    b->sub = 7;
                }
            }
            break;
        case 7:
            b->b = func_80058A00(b->b, -10.0f, rate);
            b->a = func_80058A00(b->a, -5.0f, rate);
            b->c = b->b;
            if (b->b <= 0.0f) {
                b->b = 0.0f;
                b->c = 0.0f;
                b->a = 0.0f;
                w->state = 5;
                o->f350 = 0;
            }
            break;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->d = func_80058A00(b->d, -10.0f, rate);
        if (b->d <= 0.0f) {
            w->state = 6;
            func_80112500(w, o);
            b->d = 0.0f;
        }
        break;
    case 6:
    case 7:
        func_80112674(w, o);
        break;
    }
    b->btimer -= D_8017CC58;
    if (b->btimer <= 0) {
        b->btimer = 30;
        b->blink = (b->blink + 1) & 1;
    }
    func_801121A4(w, o);
    func_80112350(w, o, PC_ARG_AS(f32, s32, o->m->f160), PC_ARG_AS(f32, s32, o->m->f164 + 55.0f));
    func_80111E80(w);
    func_801252CC(p);
    if (p->f1E != 0 || fired != 0) {
        func_80056850(&m160, b->a);
        func_80058294(&m32, w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
        func_80056EA8(&m160, &m32, &w->mm[0]);
        func_80056A90(&m96, 0.0f, 0.0f, -b->e);
        func_80056EA8(&m96, &w->mm[0], &w->mm[1]);
        if (fired != 0) {
            v.x = 0.0f;
            v.z = 0.0f;
            v.y = 20.0f;
            func_800576FC(&w->mm[1], &v, &o1);
            v.z = -100.0f;
            func_800576FC(&w->mm[1], &v, &o2);
            v.x = o2.x - o1.x;
            v.y = o2.y - o1.y;
            v.z = o2.z - o1.z;
            o2.x += w->pos.x;
            o2.y += w->pos.y;
            o2.z += w->pos.z;
            func_80056788(&v.x, &v.y, &v.z);
            func_80125458(o, &o2, &v);
        }
        func_80056850(&m96, b->d);
        func_80056ADC(&m96, &m160, -18.401033401489258f, 8.748233795166016f, -49.51136016845703f);
        func_80056EA8(&m160, &w->mm[0], &w->mm[2]);
        func_80056ADC(&m96, &m160, 18.588199615478516f, 8.72760009765625f, -49.76860427856445f);
        func_80056EA8(&m160, &w->mm[0], &w->mm[3]);
        func_80056980(&m96, b->c);
        func_80056ADC(&m96, &m160, -18.401033401489258f, 15.59060287475586f, -87.29969024658203f);
        func_80056EA8(&m160, &w->mm[0], &w->mm[4]);
        m96.m[1] = -m96.m[1];
        m96.m[4] = -m96.m[4];
        func_80056ADC(&m96, &m160, 18.588199615478516f, 15.569967269897461f, -87.55693054199219f);
        func_80056EA8(&m160, &w->mm[0], &w->mm[5]);
        func_80056980(&m96, b->b);
        func_80056ADC(&m96, &m160, -18.401033401489258f, 15.431280136108398f, -25.058408737182617f);
        func_80056EA8(&m160, &w->mm[0], &w->mm[6]);
        m96.m[1] = -m96.m[1];
        m96.m[4] = -m96.m[4];
        func_80056ADC(&m96, &m160, 18.588199615478516f, 15.410646438598633f, -25.315654754638672f);
        func_80056EA8(&m160, &w->mm[0], &w->mm[7]);
        { Vec3f *t = D_8015BEB4; func_800576FC(&w->mm[2], &t[b->blink], &o1); }
        b->l0.pos.x = w->pos.x + o1.x;
        b->l0.pos.y = w->pos.y + o1.y;
        b->l0.pos.z = w->pos.z + o1.z;
        { Vec3f *t = D_8015BECC; func_800576FC(&w->mm[3], &t[b->blink], &o1); }
        b->l1.pos.x = w->pos.x + o1.x;
        b->l1.pos.y = w->pos.y + o1.y;
        b->l1.pos.z = w->pos.z + o1.z;
    }
    if (w->state != 0) {
        func_800EED20(&b->l0);
        func_800EED20(&b->l1);
    }
}
