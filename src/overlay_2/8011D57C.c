typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f p0, p1, p2, p3; f32 f18, f1C, f20, f24, f28, f2C, ang; s32 sub; } SB;
typedef struct { u8 pad[84]; Vec3f f54; Vec3f f60; u8 pad6C[64]; f32 f160, f164; } MD;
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
extern TB D_8014D5B8[];
void func_8005CFE0(s32, s32);
void func_8005E004(PL *, s32);
void func_8005E04C(PL *, s32, f32, s32);
void func_8005E09C(PL *, s32, f32, s32, s32 *);
void func_8005CE14(s32);
void func_801114B8(PL *);
void *P32 func_80144DA0(PL *, void *, s32);
s32 func_800589DC(s32, s32, s32);
f32 func_80058A00(f32, f32, f32);
void func_80112500(WP *, PL *);
void func_80112674(WP *, PL *);
void func_801121A4(WP *, PL *);
void func_80112350(WP *, PL *, PC_DECL_AS(f32, s32), PC_DECL_AS(f32, s32));
void func_80111E80(WP *);
void func_801252CC(WP *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);

void func_8011D57C(WP * P32 w) {
    MT m32;
    MT m96;
    Vec3f v;
    Vec3f out;
    WP *p;
    PL *o;
    SB *b;
    MD *md;
    s32 i;
    f32 x0, y0, z0, x1, y1, z1;

    o = w->owner;
    p = w;
    b = &w->b;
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
            b->ang = 0.0f;
            func_8005CFE0(126, o->f560);
        }
        break;
    case 2:
        b->ang += D_8017CC58 * 136.53334f;
        if (4096.0f <= b->ang) {
            b->ang = 4096.0f;
            o->f324 = w->f534;
            o->f32C = D_8014D5B8[w->f534].b;
            o->f350 = 0;
            w->state = 3;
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
            w->timer = 600;
            w->state = 4;
            o->f350 = 0;
            b->sub = 0;
            b->ang = 0.0f;
            if (o->f568 != 0) {
                func_8005E04C(o, 83, 0.8f, 0x10000);
            }
        }
        break;
    case 4:
        o->f5BC = 15;
        switch (b->sub) {
        case 0:
            b->ang += D_8017CC58 * 136.53334f;
            if (4096.0f <= b->ang) {
                b->ang = 4096.0f;
                b->sub = 1;
                func_80144DA0(o, 0, 0);
                func_80144DA0(o, 0, 1);
                func_801114B8(o);
                o->f350 = 0;
                func_8005E004(o, 38);
                w->snd = 0;
            }
            b->f28 = func_800589DC(b->f18, b->f20, b->ang);
            b->f2C = func_800589DC(b->f1C, b->f24, b->ang);
            break;
        do {
        case 1:
            w->timer -= D_8017CC58;
            if (w->timer <= 0) {
                b->sub = 2;
                b->ang = 0.0f;
                func_8005E004(o, 37);
                if (o->f568 != 0) {
                    func_8005E04C(o, 83, 0.8f, 0x10000);
                }
                if (w->snd != 0) {
                    func_8005CE14(w->snd);
                    w->snd = 0;
                }
            } else {
                func_8005E09C(o, 36, 1.0f, 0x10000, &w->snd);
            }
            break;
        case 2:
            b->ang += D_8017CC58 * 136.53334f;
            if (4096.0f <= b->ang) {
                b->ang = 4096.0f;
                w->state = 5;
                o->f350 = 0;
            }
            b->f28 = func_800589DC(b->f20, b->f18, b->ang);
            b->f2C = func_800589DC(b->f24, b->f1C, b->ang);
            break;
        } while (0);
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->ang -= D_8017CC58 * 136.53334f;
        if (b->ang <= 0.0f) {
            b->ang = 0.0f;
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
    func_80112350(w, o, PC_ARG_AS(f32, s32, o->m->f160), PC_ARG_AS(f32, s32, o->m->f164));
    func_80111E80(w);
    func_801252CC(p);
    if (p->f1E == 0) {
        return;
    }
    func_80058294(&m32, w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    i = 0;
    switch (w->state) {
    case 3:
    case 4:
        md = o->m;
        y0 = md->f54.y - md->f160;
        z0 = md->f54.z - md->f164;
        x0 = md->f54.x;
        y1 = md->f60.y - md->f160;
        x1 = md->f60.x;
        z1 = md->f60.z - md->f164;
        break;
    case 2:
    case 5:
        md = o->m;
        y0 = md->f160 + 0.09230899810791016f;
        z0 = md->f164 + -0.04173000156879425f;
        y1 = md->f160 + 0.0018179999897256494f;
        z1 = md->f164 + -0.0012989999959245324f;
        x0 = func_80058A00(-26.698373794555664f, o->m->f54.x, b->ang);
        y0 = func_80058A00(y0, o->m->f54.y, b->ang);
        z0 = func_80058A00(z0, o->m->f54.z, b->ang);
        x1 = func_80058A00(26.627246856689453f, o->m->f60.x, b->ang);
        y1 = func_80058A00(y1, o->m->f60.y, b->ang);
        z1 = func_80058A00(z1, o->m->f60.z, b->ang);
        md = o->m;
        y0 -= md->f160;
        z0 -= md->f164;
        y1 -= md->f160;
        z1 -= md->f164;
        break;
    default:
        x0 = -26.698373794555664f;
        y0 = 0.09230899810791016f;
        z0 = -0.04173000156879425f;
        x1 = 26.627246856689453f;
        y1 = 0.0018179999897256494f;
        z1 = -0.0012989999959245324f;
        break;
    }
    func_80056980(&m96, b->f28);
    func_80056ADC(&m96, &m96, x0, y0, z0);
    func_80056EA8(&m96, &m32, &w->mm[i++]);
    func_80056980(&m96, b->f2C);
    func_80056ADC(&m96, &m96, x1, y1, z1);
    func_80056EA8(&m96, &m32, &w->mm[i]);
    v.x = -18.153573989868164f;
    v.y = 8.947555541992188f;
    v.z = 22.683984756469727f;
    func_800576FC(&w->mm[0], &v, &out);
    b->p0.x = out.x + w->pos.x;
    b->p0.y = out.y + w->pos.y;
    b->p0.z = out.z + w->pos.z;
    v.x = -18.153573989868164f;
    v.y = -8.974011421203613f;
    v.z = 22.68340492248535f;
    func_800576FC(&w->mm[0], &v, &out);
    b->p1.x = out.x + w->pos.x;
    b->p1.y = out.y + w->pos.y;
    b->p1.z = out.z + w->pos.z;
    v.x = 18.139019012451172f;
    v.y = 9.062989234924316f;
    v.z = 22.643552780151367f;
    func_800576FC(&w->mm[1], &v, &out);
    b->p2.x = out.x + w->pos.x;
    b->p2.y = out.y + w->pos.y;
    b->p2.z = out.z + w->pos.z;
    v.x = 18.139019012451172f;
    v.y = -8.882691383361816f;
    v.z = 22.642972946166992f;
    func_800576FC(&w->mm[1], &v, &out);
    b->p3.x = out.x + w->pos.x;
    b->p3.y = out.y + w->pos.y;
    b->p3.z = out.z + w->pos.z;
}