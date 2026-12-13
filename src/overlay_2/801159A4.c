typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f p0, p1; f32 a, b, c, d, e; u8 pad2C[8]; s32 mask, flags; } SB;
typedef struct { u8 pad[160]; s32 f160, f164; } MD;
typedef struct { s16 a, b; } TB;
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
    MT mm[5];
    MT mm2[8];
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
extern Vec3f D_8015BF5C[];
extern Vec3f D_8015BF98;
extern Vec3f D_8015BFA4;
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
void func_80056A90(MT *, f32, f32, f32);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_8010E55C(PL *, Vec3f *, s32, s32, s32);

void func_801159A4(WP * P32 w_) {
    WP *w = w_;
    MT m32;
    MT m96;
    Vec3f v;
    Vec3f out;
    WP *p;
    PL *o;
    SB *b;
    s32 n, i, j, k, fired;
    f32 rate;

    p = w_;
    o = w->owner;
    b = &w->b;
    fired = -1;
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
            func_8005CFE0(127, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
            }
            if (o->f568 != 0) {
                func_8005E04C(o, 85, 1.0f, 0x10000);
            }
        }
        break;
    case 2:
        b->a = func_80058A00(b->a, 100.0f, rate);
        if (40.0f < b->a) {
            if (90.0f <= b->a) {
                b->a = 90.0f;
            }
            b->c = func_80058A00(b->c, -100.0f, rate);
            if (b->c < -40.0f) {
                if (b->c <= -90.0f) {
                    b->c = -90.0f;
                }
                b->b = func_80058A00(b->b, 80.0f, rate);
                if (30.0f < b->b) {
                    if (70.0f <= b->b) {
                        b->b = 70.0f;
                    }
                    b->d = func_80058A00(b->d, -80.0f, rate);
                    if (b->d < -30.0f) {
                        if (b->d <= -70.0f) {
                            b->d = -70.0f;
                        }
                        b->e = func_80058A00(b->e, 5.0f, rate);
                        if (0.0f <= b->e) {
                            b->e = 0.0f;
                            w->state = 3;
                            o->f350 = 0;
                            o->f324 = w->f534;
                            o->f32C = D_8014D5B8[w->f534].b;
                        }
                    }
                }
            }
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            o->f350 = 0;
            if (b->mask != 0) {
                for (i = 4; i >= 0; i--) {
                    if ((b->mask >> i) & 1) {
                        fired = 1 << i;
                        o->f5BC = 15;
                        break;
                    }
                }
            }
            if (--o->f32C == 0) {
                w->state = 5;
            }
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->e = func_80058A00(b->e, -20.0f, rate);
        b->a = func_80058A00(b->a, -10.0f, rate);
        b->b = func_80058A00(b->b, -10.0f, rate);
        b->c = func_80058A00(b->c, 10.0f, rate);
        b->d = func_80058A00(b->d, 10.0f, rate);
        if (b->a <= 0.0f) {
            b->a = 0.0f;
            b->b = 0.0f;
            b->c = 0.0f;
            b->d = 0.0f;
            b->e = -20.0f;
            w->state = 6;
            func_80112500(w, o);
            o->f350 = 0;
            o->f324 = 60;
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
    if (b->flags & 1) {
        func_80056A90(&m32, -0.06547199934720993f, b->e + 19.876262664794922f, 0.025986000895500183f);
        func_80056EA8(&m32, &w->mm[0], &w->mm[1]);
    }
    if (b->flags & 6) {
        func_80056980(&m96, b->b);
        func_80056ADC(&m96, &m32, -8.572959899902344f, 17.00811004638672f, -15.397563934326172f);
        func_80056EA8(&m32, &w->mm[0], &w->mm[2]);
        func_80056980(&m96, b->d);
        func_80056ADC(&m96, &m32, 7.7900710105896f, 17.00814437866211f, -16.533370971679688f);
        func_80056EA8(&m32, &w->mm[0], &w->mm[3]);
    }
    if (b->flags & 0x18) {
        func_80056980(&m96, b->a);
        func_80056ADC(&m96, &m32, -18.429718017578125f, 9.814955711364746f, 14.986274719238281f);
        func_80056EA8(&m32, &w->mm[0], &w->mm[4]);
        func_80056980(&m96, b->c);
        func_80056ADC(&m96, &m32, 18.525453567504883f, 9.814949989318848f, 14.986276626586914f);
        func_80056EA8(&m32, &w->mm[0], &w->mm[5]);
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    j = 1;
    for (i = 0, k = 1; i < 5; i++) {
        if ((b->mask >> i) & 1) {
            func_80056A90(&m32, D_8015BF5C[i].x, D_8015BF5C[i].y, D_8015BF5C[i].z);
            func_80056EA8(&m32, &w->mm[j + i], &w->mm2[j + i]);
            if (fired == k << i) {
                func_800576FC(&w->mm2[j + i], &v, &out);
                out.x += w->pos.x;
                out.y += w->pos.y;
                out.z += w->pos.z;
                func_8010E55C(o, &out, 0, 0, k);
                b->mask ^= fired;
                fired = 0;
            }
        }
    }
    func_800576FC(&w->mm[0], &D_8015BF98, &out);
    b->p0.x = w->pos.x + out.x;
    b->p0.y = w->pos.y + out.y;
    b->p0.z = w->pos.z + out.z;
    func_800576FC(&w->mm[0], &D_8015BFA4, &out);
    b->p1.x = w->pos.x + out.x;
    b->p1.y = w->pos.y + out.y;
    b->p1.z = w->pos.z + out.z;
}
