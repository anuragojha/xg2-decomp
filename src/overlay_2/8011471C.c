typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f p[8]; f32 a, b; s32 sub, blink, btimer; } SB;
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
extern f32 D_8015B9E0[];
extern Vec3f D_8015BF2C[];
extern Vec3f D_8015BF44[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
f32 func_80058A00(f32, f32, f32);
s32 func_800589DC(s32, s32, s32);
void func_80112500(WP *, PL *);
void func_80112674(WP *, PL *);
void func_801121A4(WP *, PL *);
void func_80112350(WP *, PL *, s32, s32);
void func_80111E80(WP *);
void func_801252CC(WP *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056A90(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_8010E268(PL *, SB *, s32);

void func_8011471C(WP * P32 w_) {
    WP *w = w_;
    MT m32;
    MT *m0;
    Vec3f v;
    Vec3f out;
    WP *p;
    PL *o;
    SB *b;
    s32 n, i, j, k1, k2, fired;
    f32 rate, rate2;

    p = w_;
    fired = j = 0;
    k1 = 0;
    k2 = 0;
    o = w->owner;
    b = &w->b;
    n = D_8017CC58;
    if (n >= 20) {
        n = 19;
    }
    rate = D_8015BA34[n];
    rate2 = D_8015B9E0[n];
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
            b->sub = 0;
            func_8005CFE0(123, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
            }
        }
        break;
    case 2:
        switch (b->sub) {
        case 0:
            b->a = func_80058A00(b->a, 5.0f, rate2);
            if (-10.0f <= b->a) {
                b->sub = 1;
                o->f324 = w->f534;
                if (o->f568 != 0) {
                    func_8005E04C(o, 85, 1.0f, 0x10000);
                }
            }
            break;
        case 1:
            b->a = func_80058A00(b->a, 5.0f, rate2);
            if (0.0f <= b->a) {
                b->a = 0.0f;
            }
            b->b = func_80058A00(b->b, 5.0f, rate2);
            if (0.0f <= b->b || o->f350 != 0) {
                b->a = 0.0f;
                b->b = 0.0f;
                w->state = 3;
            }
            break;
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            fired = 1;
            o->f5BC = 15;
            w->state = 5;
            o->f350 = 0;
            o->f324 = 60;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->a = func_800589DC(b->a, -35, rate);
        b->b = func_800589DC(b->b, -35, rate);
        if (b->b <= -30.0f) {
            b->a = -30.0f;
            b->b = -30.0f;
            w->state = 6;
            func_80112500(w, o);
        }
        break;
    case 6:
    case 7:
        func_80112674(w, o);
        break;
    }
    b->btimer += D_8017CC58;
    if (b->btimer > 32) {
        b->btimer = 0;
        b->blink ^= 1;
    }
    func_801121A4(w, o);
    func_80112350(w, o, o->m->f160, o->m->f164);
    func_80111E80(w);
    func_801252CC(p);
    if (p->f1E == 0 && fired == 0) {
        return;
    }
    i = 1;
    m0 = &w->mm[0];
    func_80058294(m0, w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    if (w->f534 != 5) {
        j = i;
        func_80056A90(&m32, 0.3793160021305084f, b->b + 25.789440155029297f, -0.15049999952316284f);
        func_80056EA8(&m32, m0, &w->mm[i++]);
    }
    if (w->f534 != 4) {
        k1 = i;
        func_80056A90(&m32, -19.921756744384766f - b->a, 11.78656005859375f, -0.1509529948234558f);
        func_80056EA8(&m32, m0, &w->mm[i++]);
        k2 = i;
        func_80056A90(&m32, b->a + 19.922603607177734f, 11.78656005859375f, -0.1509529948234558f);
        func_80056EA8(&m32, m0, &w->mm[i++]);
    }
    if (w->state == 2 || w->state == 3 || w->state == 7 || fired != 0) {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        if (w->f534 != 5) {
            func_80056A90(&m32, 5.998790264129639f, 8.8382568359375f, 30.473787307739258f);
            func_80056EA8(&m32, &w->mm[j], &w->mm[i++]);
            func_80056A90(&m32, -6.174495697021484f, 9.353645324707031f, 30.47380256652832f);
            func_80056EA8(&m32, &w->mm[j], &w->mm[i++]);
            if (fired != 0) {
                func_800576FC(&w->mm[i - 2], &v, &b->p[0]);
                func_800576FC(&w->mm[i - 1], &v, &b->p[1]);
                b->p[0].x += w->pos.x;
                b->p[0].y += w->pos.y;
                b->p[0].z += w->pos.z;
                b->p[1].x += w->pos.x;
                b->p[1].y += w->pos.y;
                b->p[1].z += w->pos.z;
            }
        }
        if (w->f534 != 4) {
            func_80056A90(&m32, -9.815418243408203f, 5.583988189697266f, 30.473682403564453f);
            func_80056EA8(&m32, &w->mm[k1], &w->mm[i++]);
            func_80056A90(&m32, -9.815418243408203f, -5.356421947479248f, 30.47332763671875f);
            func_80056EA8(&m32, &w->mm[k1], &w->mm[i++]);
            func_80056A90(&m32, 8.55626106262207f, 5.583988189697266f, 30.473682403564453f);
            func_80056EA8(&m32, &w->mm[k2], &w->mm[i++]);
            func_80056A90(&m32, 8.55626106262207f, -5.666378974914551f, 30.473318099975586f);
            func_80056EA8(&m32, &w->mm[k2], &w->mm[i++]);
            if (fired != 0) {
                func_800576FC(&w->mm[i - 4], &v, &b->p[2]);
                func_800576FC(&w->mm[i - 3], &v, &b->p[3]);
                func_800576FC(&w->mm[i - 2], &v, &b->p[4]);
                func_800576FC(&w->mm[i - 1], &v, &b->p[5]);
                b->p[2].x += w->pos.x;
                b->p[2].y += w->pos.y;
                b->p[2].z += w->pos.z;
                b->p[3].x += w->pos.x;
                b->p[3].y += w->pos.y;
                b->p[3].z += w->pos.z;
                b->p[4].x += w->pos.x;
                b->p[4].y += w->pos.y;
                b->p[4].z += w->pos.z;
                b->p[5].x += w->pos.x;
                b->p[5].y += w->pos.y;
                b->p[5].z += w->pos.z;
            }
        }
        if (fired != 0) {
            o->f324 = w->f534;
            func_8010E268(o, b, w->f534);
            o->f324 = 60;
        }
    }
    v.x = D_8015BF2C[b->blink].x;
    v.y = D_8015BF2C[b->blink].y;
    v.z = D_8015BF2C[b->blink].z;
    func_800576FC(m0, &v, &out);
    b->p[6].x = w->pos.x + out.x;
    b->p[6].y = w->pos.y + out.y;
    b->p[6].z = w->pos.z + out.z;
    v.x = D_8015BF44[b->blink].x;
    v.y = D_8015BF44[b->blink].y;
    v.z = D_8015BF44[b->blink].z;
    func_800576FC(m0, &v, &out);
    b->p[7].x = w->pos.x + out.x;
    b->p[7].y = w->pos.y + out.y;
    b->p[7].z = w->pos.z + out.z;
}
