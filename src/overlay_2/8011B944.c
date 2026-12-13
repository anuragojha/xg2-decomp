typedef struct { f32 m[16]; } MT;
typedef struct { f32 a1, a2; s32 sub, t2, alpha, rnd, f18; } SB;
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
extern f32 D_8015B9E0[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
void func_8005E09C(PL *, s32, f32, s32, s32 *);
void func_8005CE14(s32);
s16 func_80058940(s32);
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
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_801114B8(PL *);

void func_8011B944(WP * P32 w) {
    MT m32;
    MT m96;
    MT m160;
    MT m224;
    MT m288;
    WP *p;
    PL *o;
    SB *b;
    s32 n;
    f32 rate;

    p = w;
    o = w->owner;
    b = &w->b;
    n = D_8017CC58;
    if (n >= 20) {
        n = 19;
    }
    rate = D_8015B9E0[n];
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
            func_8005CFE0(117, o->f560);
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
            b->alpha = 0;
            if (o->f568 != 0) {
                func_8005E04C(o, 83, 0.5f, 0x10000);
            }
        }
        break;
    case 4:
        o->f5BC = 15;
        b->rnd = func_80058940(2048);
        b->f18 = 0;
        switch (b->sub) {
        case 0:
            b->a1 = func_80058A00(b->a1, 230.0f, rate);
            b->a2 = func_80058A00(b->a2, -140.0f, rate);
            if (220.0f <= b->a1) {
                b->a1 = 220.0f;
                b->a2 = -140.0f;
                b->sub = 1;
            }
            break;
        case 1:
            b->alpha += D_8017CC58 * 16;
            if (b->alpha >= 255) {
                b->alpha = 255;
                b->sub = 2;
                b->t2 = 1200;
                w->snd = 0;
                func_8005E04C(o, 66, 1.0f, 0x10000);
            }
            break;
        case 2:
            b->t2 -= D_8017CC58;
            if (b->t2 <= 0) {
                func_8005E04C(o, 67, 1.0f, 0x10000);
                if (w->snd != 0) {
                    func_8005CE14(w->snd);
                    w->snd = 0;
                }
                b->sub = 3;
            } else {
                func_8005E09C(o, 68, 1.0f, 0x10000, &w->snd);
            }
            break;
        case 3:
            b->alpha -= D_8017CC58 * 16;
            if (b->alpha <= 0) {
                b->alpha = 0;
                b->sub = 4;
                if (o->f568 != 0) {
                    func_8005E04C(o, 83, 0.5f, 0x10000);
                }
            }
            break;
        case 4:
            b->a1 = func_80058A00(b->a1, 10.0f, rate);
            b->a2 = func_80058A00(b->a2, 10.0f, rate);
            if (b->a1 <= 20.0f) {
                b->a1 = 20.0f;
                b->a2 = 0.0f;
                w->state = 5;
                o->f350 = 0;
                func_801114B8(o);
            }
            break;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        w->state = 6;
        func_80112500(w, o);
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
    func_80056980(&m224, b->a1);
    func_80056ADC(&m224, &m96, -30.011394500732422f, 0.0f, 0.0f);
    func_80056EA8(&m96, &w->mm[0], &w->mm[1]);
    func_80056980(&m288, b->a2);
    func_80056ADC(&m288, &m96, 30.011394500732422f, 5.044839859008789f, 0.00016399999731220305f);
    func_80056EA8(&m96, &w->mm[1], &w->mm[2]);
    func_800568E8(&m160, 180.0f);
    func_80056ADC(&m224, &m96, -30.011394500732422f, 0.0f, 0.0f);
    func_80056EA8(&m96, &m160, &m96);
    func_80056EA8(&m96, &w->mm[0], &w->mm[3]);
    func_80056ADC(&m288, &m96, 30.011394500732422f, 5.044839859008789f, 0.00016399999731220305f);
    func_80056EA8(&m96, &w->mm[3], &w->mm[4]);
    func_800568E8(&m160, -45.0f);
    func_80056EA8(&m224, &m160, &m32);
    func_80056ADC(&m32, &m96, -21.185970306396484f, 0.001142999972216785f, -35.31184005737305f);
    func_80056EA8(&m96, &w->mm[0], &w->mm[5]);
    func_80056ADC(&m288, &m96, 30.011394500732422f, 5.044839859008789f, 0.00016399999731220305f);
    func_80056EA8(&m96, &w->mm[5], &w->mm[6]);
    m160.m[2] = -m160.m[2];
    m160.m[8] = -m160.m[8];
    func_80056EA8(&m224, &m160, &m32);
    func_80056ADC(&m32, &m96, -21.41398048400879f, -0.001142999972216785f, 35.304203033447266f);
    func_80056EA8(&m96, &w->mm[0], &w->mm[7]);
    func_80056ADC(&m288, &m96, 30.011394500732422f, 5.044839859008789f, 0.00016399999731220305f);
    func_80056EA8(&m96, &w->mm[7], &w->mm[8]);
    func_800568E8(&m160, -135.0f);
    func_80056EA8(&m224, &m160, &m32);
    func_80056ADC(&m32, &m96, 21.303647994995117f, 0.001142999972216785f, -35.31184005737305f);
    func_80056EA8(&m96, &w->mm[0], &w->mm[9]);
    func_80056ADC(&m288, &m96, 30.011394500732422f, 5.044839859008789f, 0.00016399999731220305f);
    func_80056EA8(&m96, &w->mm[9], &w->mm[10]);
    m160.m[2] = -m160.m[2];
    m160.m[8] = -m160.m[8];
    func_80056EA8(&m224, &m160, &m32);
    func_80056ADC(&m32, &m96, 21.18964385986328f, -0.001142999972216785f, 35.304203033447266f);
    func_80056EA8(&m96, &w->mm[0], &w->mm[11]);
    func_80056ADC(&m288, &m96, 30.011394500732422f, 5.044839859008789f, 0.00016399999731220305f);
    func_80056EA8(&m96, &w->mm[11], &w->mm[12]);
}