typedef struct { f32 m[16]; } MT;
typedef struct { u8 pad0[12]; Vec3f pos; u8 pad18[4]; Vec3f dir; u8 pad28[12]; } LT;
typedef struct { LT l; Vec3f s; u8 pad40[12]; s32 f76, f80, sub; f32 c, d, f96, f100; s32 f104, f108, f112, f116; } SB;
typedef struct { u8 pad[172]; s32 f172; f32 f176; } MD;
typedef struct {
    u8 pad0[12];
    MD *P32 m;
    u8 pad10[788];
    s32 f324;
    u8 pad328[40];
    s32 f350;
    u8 pad354[92];
    u8 trk[432];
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
extern f32 D_8015BA88[];
extern f32 D_8015BADC[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
f32 func_80058A00(f32, f32, f32);
void func_80112500(WP *, PL *);
void func_80112674(WP *, PL *);
void func_801121A4(WP *, PL *);
void func_80112350(WP *, PL *, s32, PC_DECL_AS(f32, s32));
void func_80111E80(WP *);
void func_801252CC(WP *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056850(MT *, f32);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_800EED20(LT *);
void func_8009B86C(PL *, WP *, void *, s32);
void func_8009B8DC(WP *);
void func_8010D09C(PL *, s32, s32, s32);

void func_8011363C(WP * P32 w_) {
    WP *w = w_;
    MT m32;
    MT m96;
    MT m160;
    Vec3f v;
    Vec3f out;
    WP *p;
    PL *o;
    SB *b;
    s32 n, k;
    f32 r0, r1, r2;

    p = w_;
    o = w->owner;
    b = &w->b;
    n = D_8017CC58;
    if (n >= 20) {
        n = 19;
    }
    r0 = D_8015BA34[n];
    r1 = D_8015BA88[n];
    r2 = D_8015BADC[n];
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
            func_8005CFE0(131, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
            }
        }
        break;
    case 2:
        b->c = func_80058A00(b->c, 10.0f, r0);
        if (0.0f < b->c) {
            b->c = 0.0f;
            o->f324 = w->f534;
            o->f350 = 0;
            w->state = 3;
            if (o->f568 != 0) {
                func_8005E04C(o, 82, 1.0f, 0x10000);
            }
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            w->timer = 600;
            w->state = 4;
            o->f350 = 0;
            b->f80 = 30;
            b->f108 = 64;
            b->f76 = 0;
            b->sub = 0;
            b->f104 = 0;
            b->f112 = 0;
            b->f116 = -64;
            b->s.x = 0.05f;
            b->s.y = 0.05f;
            b->s.z = 0.05f;
            func_8009B86C(o, p, o->trk, 7);
        }
        break;
    case 4:
        o->f5BC = 15;
        switch (b->sub) {
        case 0:
            b->f100 += D_8017CC58 * 0.2f;
            if (10.0f < b->f100) {
                b->f100 = 10.0f;
            }
            b->d = func_80058A00(b->d, -120.0f, r0);
            if (b->d < -110.0f) {
                b->d = -110.0f;
                b->sub = 1;
            }
            break;
        case 1:
            b->f76 += D_8017CC58;
            if (b->f76 >= 12) {
                b->f76 = 0;
                b->sub = 2;
                func_8010D09C(o, 0, 0, 1);
            }
            if (b->f80 & 1) {
                b->s.x = func_80058A00(b->s.x, 0.025f, r1);
                b->s.y = func_80058A00(b->s.y, 0.075f, r1);
            } else {
                b->s.x = func_80058A00(b->s.x, 0.075f, r1);
                b->s.y = func_80058A00(b->s.y, 0.025f, r1);
            }
            b->f112 += D_8017CC58 * 4;
            b->f116 += D_8017CC58 * 8;
            if (b->f116 > 0) {
                b->f116 = 0;
            }
            b->f108 += D_8017CC58 * 2;
            break;
        case 2:
            b->s.x = func_80058A00(b->s.x, 0.01f, r2);
            b->s.y = func_80058A00(b->s.y, 0.01f, r2);
            b->s.z = func_80058A00(b->s.z, 0.01f, r2);
            if (b->s.x <= 0.02f) {
                b->sub = 1;
                if (--b->f80 == 0) {
                    b->sub = 3;
                    if (o->f568 != 0) {
                        func_8005E04C(o, 81, 1.0f, 0x10000);
                    }
                } else {
                    b->f108 = 64;
                    b->f104 = 0;
                    b->f112 = 0;
                    b->f116 = -64;
                    b->s.x = 0.05f;
                    b->s.y = 0.05f;
                    b->s.z = 0.05f;
                }
            }
            break;
        case 3:
            b->f100 -= D_8017CC58 * 0.1f;
            if (b->f100 < 0.5f) {
                b->f100 = 0.5f;
            }
            b->d = func_80058A00(b->d, 10.0f, r0);
            if (0.0f <= b->d) {
                b->d = 0.0f;
                w->state = 5;
                func_8009B8DC(p);
            }
            break;
        }
        break;
    case 5:
        b->f100 -= D_8017CC58 * 0.1f;
        if (b->f100 < 0.5f) {
            b->f100 = 0.5f;
        }
        b->d = func_80058A00(b->d, 10.0f, r1);
        if (0.0f < b->d) {
            b->d = 0.0f;
        }
        b->c = func_80058A00(b->c, -100.0f, r0);
        if (b->c < -90.0f) {
            b->c = -90.0f;
            b->d = 0.0f;
            b->f100 = 0.5f;
            o->f5B8 += 10;
            w->state = 6;
            func_80112500(w, o);
        }
        break;
    case 6:
    case 7:
        func_80112674(w, o);
        break;
    }
    b->f96 += b->f100 * D_8017CC58;
    func_801121A4(w, o);
    func_80112350(w, o, o->m->f172, PC_ARG_AS(f32, s32, o->m->f176 - 50.0f));
    func_80111E80(w);
    func_801252CC(p);
    if (p->f1E == 0) {
        return;
    }
    k = 3;
    func_80056980(&m32, b->f96);
    func_80056ADC(&m32, &m96, 0.0f, 0.0f, 50.0f);
    func_80056850(&m32, b->c);
    func_80056EA8(&m96, &m32, &m96);
    func_80058294(&m160, w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    func_80056EA8(&m96, &m160, &w->mm[0]);
    func_80056850(&m32, b->d);
    func_80056ADC(&m32, &m96, 0.0f, 22.43633460998535f, 4.551692962646484f);
    func_80056EA8(&m96, &w->mm[0], &w->mm[1]);
    func_80056980(&m32, 45.0f);
    func_80056EA8(&m96, &m32, &m96);
    func_80056EA8(&m96, &w->mm[0], &w->mm[2]);
    func_80056EA8(&m96, &m32, &m96);
    func_80056EA8(&m96, &w->mm[0], &w->mm[3]);
    func_80056EA8(&m96, &m32, &m96);
    func_80056EA8(&m96, &w->mm[0], &w->mm[4]);
    func_80056EA8(&m96, &m32, &m96);
    func_80056EA8(&m96, &w->mm[0], &w->mm[5]);
    func_80056EA8(&m96, &m32, &m96);
    func_80056EA8(&m96, &w->mm[0], &w->mm[6]);
    func_80056EA8(&m96, &m32, &m96);
    func_80056EA8(&m96, &w->mm[0], &w->mm[7]);
    func_80056EA8(&m96, &m32, &m96);
    func_80056EA8(&m96, &w->mm[0], &w->mm[8]);
    if (w->state == 4 && b->sub != 0 && b->sub != k) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 10.0f;
        func_800576FC(&w->mm[0], &v, &out);
        b->l.pos.x = w->pos.x + out.x;
        b->l.pos.y = w->pos.y + out.y;
        b->l.pos.z = w->pos.z + out.z;
        b->l.dir.x = w->up.x;
        b->l.dir.y = w->up.y;
        b->l.dir.z = w->up.z;
        func_800EED20(&b->l);
        func_80056E5C(&m32, b->s.x * 0.6666666865348816f, b->s.y * 0.6666666865348816f, b->s.z * 0.6666666865348816f);
        func_80056ADC(&m32, &m32, 0.0f, 0.0f, 65.0f);
        func_80056EA8(&m32, &m160, &w->mm[9]);
    }
}
