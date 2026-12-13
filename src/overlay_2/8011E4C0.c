typedef struct { f32 m[16]; } MT;
typedef struct { s32 next; u8 pad4[8]; Vec3f f0C; u8 pad18[4]; Vec3f f1C; u8 pad28[72]; f32 a1, a2; u8 pad78[4]; f32 f7C; s32 sub; } SB;
typedef struct { u8 pad[160]; s32 f160, f164; } MD;
typedef struct { s16 f0, f2; } T4;
typedef struct { u8 pad[0x16D8]; s32 f16D8, f16DC, f16E0; } GS;
typedef struct {
    u8 pad0[12];
    MD *P32 m;
    u8 pad10[788];
    s32 f324;
    u8 pad328[4];
    s32 f32C;
    u8 pad330[32];
    s32 f350;
    u8 pad354[68];
    Vec3f f398;
    u8 pad3A4[140];
    u16 lap;
    u16 prog;
    u8 pad434[300];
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
    MT mm[2];
    u8 pad1B0[832];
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
extern s32 D_8017CC58, D_80091E68;
extern GS D_80182EA8;
extern f32 D_8015BA34[], D_8015BA88[];
extern T4 D_8014D5B8[];
f32 sqrtf(f32);
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
void func_8005E004(PL *, s32);
f32 func_80058A00(f32, f32, f32);
void func_80112500(WP *, PL *);
void func_80112674(WP *, PL *);
void func_801121A4(WP *, PL *);
void func_80112350(WP *, PL *, s32, s32);
void func_80111E80(WP *);
void func_801252CC(WP *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056850(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_801114B8(PL *);
void func_800EED20(SB *);

void func_8011E4C0(WP * P32 w_) {
    WP *w = w_;
    MT m32;
    MT m96;
    Vec3f t;
    Vec3f a;
    WP *p;
    PL *o;
    SB *b;
    s32 n, seg;
    s32 prog;
    f32 rate, r2, spd;

    p = w_;
    o = w->owner;
    b = &w->b;
    n = D_8017CC58;
    if (n >= 20) {
        n = 19;
    }
    rate = D_8015BA34[n];
    r2 = D_8015BA88[n];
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
            o->f32C = D_8014D5B8[w->f534].f2;
            o->f350 = 0;
            w->state = 3;
            if (D_80182EA8.f16D8 != 1) {
                func_8005CFE0(130, o->f560);
            }
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
            }
        }
        break;
    case 3:
        if (D_80182EA8.f16D8 == 1 && D_80091E68 == 11) {
            w->f548 = 0;
            o->f350 = 0;
            prog = o->prog;
            switch (D_80182EA8.f16E0 % 3) {
            case 0:
                if (prog >= 0x8201 && prog < 0x9559) {
                    o->f350 = 1;
                }
                break;
            case 1:
                if (prog >= 0xCD01 && prog < 0xEC63) {
                    o->f350 = 1;
                }
                break;
            case 2:
                if (prog >= 0x7E01 && prog < 0x8C0E) {
                    o->f350 = 1;
                } else if (prog >= 0xA101 && prog < 0xB9E3) {
                    o->f350 = 1;
                } else if (prog >= 0xD201 && prog < 0xF197) {
                    o->f350 = 1;
                }
                break;
            }
        }
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            w->timer = 600;
            w->state = 4;
            o->f350 = 0;
            b->sub = 0;
            if (D_80182EA8.f16D8 != 1 && o->f568 != 0) {
                func_8005E04C(o, 85, 0.75f, 0x10000);
            }
        }
        break;
    case 4:
        o->f5BC = 15;
        switch (b->sub) {
        case 0:
            b->a1 = func_80058A00(b->a1, -10.0f, r2);
            b->a2 = func_80058A00(b->a2, 190.0f, r2);
            if (180.0f <= b->a2) {
                b->a2 = 180.0f;
                b->a1 = 0.0f;
                b->sub = 1;
                b->f7C = 0.0f;
                func_801114B8(o);
                o->f350 = 0;
                func_8005E004(o, 60);
            }
            break;
        case 1:
            spd = sqrtf(o->f398.x * o->f398.x + o->f398.y * o->f398.y + o->f398.z * o->f398.z);
            spd *= 0.125f;
            if (spd <= 1.0f) {
                spd = 1.0f;
            }
            b->f7C += spd * D_8017CC58;
            if (D_80182EA8.f16D8 == 1 && D_80091E68 == 11) {
                prog = o->prog;
                w->timer = 1000;
                switch (D_80182EA8.f16E0 % 3) {
                case 0:
                    if (prog > 0x9559) {
                        w->timer = 0;
                    }
                    break;
                case 1:
                    if (prog > 0xEC63) {
                        w->timer = 0;
                    }
                    break;
                case 2:
                    if (prog >= 0x8C0F && prog < 0xA100) {
                        w->timer = 0;
                    } else if (prog >= 0xB9E4 && prog < 0xD200) {
                        w->timer = 0;
                    } else if (prog > 0xF197) {
                        w->timer = 0;
                    }
                    break;
                }
            }
            o->f5BC = 15;
            w->timer -= D_8017CC58;
            if (w->timer <= 0) {
                b->sub = 2;
                func_8005E004(o, 60);
                if (D_80182EA8.f16D8 != 1 && o->f568 != 0) {
                    func_8005E04C(o, 85, 1.0f, 0x10000);
                }
            }
            break;
        case 2:
            b->a2 = func_80058A00(b->a2, -10.0f, rate);
            if (b->a2 <= 0.0f) {
                b->a2 = 0.0f;
                if (D_80182EA8.f16D8 == 1 && D_80091E68 == 11) {
                    w->state = 3;
                } else {
                    w->state = 5;
                }
                o->f350 = 0;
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
    if (p->f1E == 0 && b->sub != 1) {
        return;
    }
    func_80058294(&w->mm[0], w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    func_80056850(&m32, b->a1);
    func_80056EA8(&m32, &w->mm[0], &w->mm[0]);
    func_80056850(&m32, b->a2);
    func_80056ADC(&m32, &m96, -0.006436000112444162f, 17.548545837402344f, -17.372072219848633f);
    func_80056EA8(&m96, &w->mm[0], &w->mm[1]);
    if (b->sub == 1) {
        t.x = -0.006436000112444162f;
        t.y = 10.05865478515625f;
        t.z = -26.608642578125f;
        func_800576FC(&w->mm[0], &t, &a);
        a.x += w->pos.x;
        a.y += w->pos.y;
        a.z += w->pos.z;
        b->f0C = a;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = -1.0f;
        func_800576FC(&w->mm[0], &t, &a);
        b->f1C = a;
        func_800EED20(b);
    }
}