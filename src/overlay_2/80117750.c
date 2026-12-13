typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f p0, p1; f32 a, b, c, d, e; u8 pad2C[8]; s32 sub; } SB;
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
extern Vec3f D_8015BFF8;
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
f32 func_80058A00(f32, f32, f32);
s16 func_80058940(s32);
void func_80112500(WP *, PL *);
void func_80112674(WP *, PL *);
void func_801121A4(WP *, PL *);
void func_80112350(WP *, PL *, s32, s32);
void func_80111E80(WP *);
void func_801252CC(WP *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056A90(MT *, f32, f32, f32);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_8011044C(PL *, Vec3f *);
void func_801114B8(PL *);

void func_80117750(WP * P32 w_) {
    WP *w = w_;
    MT m32;
    MT m96;
    Vec3f v;
    Vec3f out;
    WP *p;
    PL *o;
    SB *b;
    s32 n, fired;
    f32 rate, s;

    p = w_;
    fired = 0;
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
            o->f324 = w->f534;
            o->f350 = 0;
            w->state = 3;
            func_8005CFE0(128, o->f560);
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
            o->f350 = 0;
        }
        break;
    case 4:
        o->f5BC = 15;
        switch (b->sub) {
        case 0:
            if (0.0f <= b->d) {
                if (o->f568 != 0) {
                    func_8005E04C(o, 82, 1.4f, 0x10000);
                }
            }
            b->d = func_80058A00(b->d, -100.0f, rate);
            if (b->d <= -60.0f) {
                if (b->d <= -90.0f) {
                    b->d = -90.0f;
                }
                if (b->b <= 0.0f) {
                    if (o->f568 != 0) {
                        func_8005E04C(o, 82, 1.4f, 0x10000);
                    }
                }
                b->b = func_80058A00(b->b, 100.0f, rate);
                if (60.0f <= b->b) {
                    if (90.0f <= b->b) {
                        b->b = 90.0f;
                    }
                    if (b->a <= 0.0f) {
                        if (o->f568 != 0) {
                            func_8005E04C(o, 82, 1.4f, 0x10000);
                        }
                    }
                    b->a = func_80058A00(b->a, 100.0f, rate);
                    if (60.0f <= b->a) {
                        if (90.0f <= b->a) {
                            b->a = 90.0f;
                        }
                        if (0.0f <= b->c) {
                            if (o->f568 != 0) {
                                func_8005E04C(o, 82, 1.4f, 0x10000);
                            }
                        }
                        b->c = func_80058A00(b->c, -100.0f, rate);
                        if (b->c <= -60.0f) {
                            if (b->c <= -90.0f) {
                                b->c = -90.0f;
                                b->sub = 1;
                                if (o->f568 != 0) {
                                    func_8005E04C(o, 81, 1.0f, 0x10000);
                                }
                                if (o->f568 != 0) {
                                    func_8005E04C(o, 83, 0.75f, 0x10000);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 1:
            b->e = func_80058A00(b->e, 45.0f, rate);
            if (40.0f <= b->e) {
                fired = 1;
                b->e = 40.0f;
                o->f5BC = 15;
                o->f350 = 0;
                w->state = 5;
            }
            break;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->a = func_80058A00(b->a, -10.0f, rate);
        b->b = func_80058A00(b->b, -10.0f, rate);
        b->c = func_80058A00(b->c, 10.0f, rate);
        b->d = func_80058A00(b->d, 10.0f, rate);
        if (b->a <= 0.0f) {
            b->a = 0.0f;
            b->b = 0.0f;
            b->c = 0.0f;
            b->d = 0.0f;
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
    func_80056980(&m96, b->a);
    func_80056ADC(&m96, &m32, -24.97378158569336f, 31.185646057128906f, 27.305164337158203f);
    func_80056EA8(&m32, &w->mm[0], &w->mm[1]);
    func_80056980(&m96, b->b);
    func_80056ADC(&m96, &m32, -25.058740615844727f, 31.187393188476562f, -26.66562271118164f);
    func_80056EA8(&m32, &w->mm[0], &w->mm[2]);
    func_80056980(&m96, b->c);
    func_80056ADC(&m96, &m32, 25.37050437927246f, 31.185646057128906f, 27.305164337158203f);
    func_80056EA8(&m32, &w->mm[0], &w->mm[3]);
    func_80056980(&m96, b->d);
    func_80056ADC(&m96, &m32, 25.37050437927246f, 31.187393188476562f, -26.66562271118164f);
    func_80056EA8(&m32, &w->mm[0], &w->mm[4]);
    if ((w->state == 5 || w->state == 6) && fired == 0) {
        return;
    }
    func_80056A90(&m32, -0.06800500303506851f, b->e + 26.5345458984375f, 69.71826171875f);
    func_80056EA8(&m32, &w->mm[0], &w->mm[5]);
    func_800576FC(&w->mm[5], &D_8015BFF8, &out);
    b->p0.x = w->pos.x + out.x;
    b->p0.y = w->pos.y + out.y;
    b->p0.z = w->pos.z + out.z;
    if (fired != 0) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        func_800576FC(&w->mm[5], &v, &out);
        out.x += w->pos.x;
        out.y += w->pos.y;
        out.z += w->pos.z;
        func_8011044C(o, &out);
        func_801114B8(o);
    }
    func_80056980(&m32, func_80058940(360));
    s = b->e * 0.025f + 1.0f;
    func_80056E5C(&m96, s, s, s);
    func_80056EA8(&m96, &m32, &w->mm[6]);
}
