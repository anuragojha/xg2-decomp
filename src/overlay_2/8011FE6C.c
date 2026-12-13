typedef struct { f32 m[16]; } MT;
typedef struct { u8 pad0[12]; Vec3f pos; f32 f18; u8 pad1C[24]; Vec3f p0, p1; f32 r0, r1, e; s32 sub; } SB;
typedef struct { u8 pad[172]; s32 f172, f176; } MD;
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
extern f32 D_8015BA34[];
extern TB D_8014D5B8[];
extern Vec3f D_8015C2D4;
extern Vec3f D_8015C2E0;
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
void func_80056A18(MT *, f32, f32, f32);
void func_80056A90(MT *, f32, f32, f32);
void func_80056980(MT *, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_8012A7FC(PL *, Vec3f *);
void func_800EED20(SB *);

void func_8011FE6C(WP * P32 w_) {
    WP *w = w_;
    MT m32;
    MT m96;
    MT *m0;
    Vec3f v;
    Vec3f out;
    WP *p;
    PL *o;
    SB *b;
    s32 n, i, fired;
    f32 rate, x;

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
            o->f32C = D_8014D5B8[w->f534].b;
            o->f350 = 0;
            w->state = 3;
            b->sub = 0;
            func_8005CFE0(133, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
            }
        }
        b->r0 += D_8017CC58 * 4.0f;
        b->r1 += D_8017CC58 * 6.0f;
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
            break;
        }
        if (o->f350 != 0) {
            w->timer = 1200;
            w->state = 4;
            o->f350 = 0;
            b->sub = 0;
            if (o->f568 != 0) {
                func_8005E04C(o, 84, 1.0f, 0x10000);
            }
        }
        b->r0 += D_8017CC58 * 4.0f;
        if (360.0f <= b->r0) {
            b->r0 -= 360.0f;
        }
        b->r1 += D_8017CC58 * 6.0f;
        if (360.0f <= b->r1) {
            b->r1 -= 360.0f;
        }
        break;
    case 4:
        o->f5BC = 15;
        switch (b->sub) {
        case 0:
            b->r0 = func_80058A00(b->r0, -10.0f, rate);
            b->r1 = func_80058A00(b->r1, -10.0f, rate);
            if (b->r0 <= 0.0f) {
                b->r0 = 0.0f;
                b->r1 = 0.0f;
                b->sub = 1;
                if (o->f568 != 0) {
                    func_8005E04C(o, 83, 0.8f, 0x10000);
                }
            }
            break;
        case 1:
            b->e = func_80058A00(b->e, 50.0f, rate);
            if (45.0f <= b->e) {
                fired = 1;
                b->e = 45.0f;
                b->sub = 2;
                o->f5BC = 15;
                w->timer = 0;
            }
            break;
        case 2:
            w->timer += D_8017CC58;
            if (w->timer >= 32) {
                b->sub = 3;
                w->timer = 32;
            }
            break;
        case 3:
            b->e = func_80058A00(b->e, -10.0f, rate);
            if (b->e <= 0.0f) {
                b->e = 0.0f;
                w->state = 5;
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
    func_80112350(w, o, o->m->f172, o->m->f176);
    func_80111E80(w);
    func_801252CC(p);
    if (p->f1E == 0 && fired == 0) {
        return;
    }
    m0 = &w->mm[0];
    func_80058294(m0, w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    func_80056980(&m32, -b->e);
    func_80056ADC(&m32, &m96, -10.166325569152832f, 21.89776039123535f, 0.0007099999929778278f);
    func_80056EA8(&m96, m0, &w->mm[1]);
    m32.m[1] = -m32.m[1];
    m32.m[4] = -m32.m[4];
    func_80056ADC(&m32, &m96, 10.167516708374023f, 21.89776039123535f, 0.0007099999929778278f);
    func_80056EA8(&m96, m0, &w->mm[2]);
    i = 3;
    if (b->sub == 0) {
        func_80056A18(&m32, 0.0f, b->r0, b->r1);
        func_80056ADC(&m32, &m96, 0.004153000190854073f, -6.778416156768799f, -0.00022000000171829015f);
        func_80056EA8(&m96, m0, &w->mm[3]);
        w->mm[4] = w->mm[3];
        i += 2;
    } else {
        func_80056A90(&m32, 10.170478820800781f, -28.676176071166992f, -0.0009299999801442027f);
        i += 2;
        func_80056EA8(&m32, &w->mm[1], &w->mm[3]);
        func_80056A90(&m32, -10.163363456726074f, -28.676176071166992f, -0.0009299999801442027f);
        func_80056EA8(&m32, &w->mm[2], &w->mm[4]);
    }
    if (w->state < 5 || w->state == 7) {
#ifdef TARGET_PC
        /* (two random angles as arguments: C fixes no order, and MSVC and clang-cl draw the last one first; the
         * N64 draws the first one first. tools/evalorder.py) */
        { f32 ax = func_80058940(360);
          func_80056A18(&m32, ax, func_80058940(360), 0.0f); }
#else
        func_80056A18(&m32, func_80058940(360), func_80058940(360), 0.0f);
#endif
        func_80056ADC(&m32, &m32, 0.004153000190854073f, -6.778416156768799f, -0.00022000000171829015f);
        func_80056EA8(&m32, m0, &w->mm[i++]);
    }
    if (fired != 0) {
        v.x = v.y = v.z = 0.0f;
        func_800576FC(&w->mm[i - 1], &v, &out);
        out.x += w->pos.x;
        out.y += w->pos.y;
        out.z += w->pos.z;
        func_8012A7FC(o, &out);
    }
    func_800576FC(&w->mm[0], &D_8015C2D4, &out);
    b->p0.x = w->pos.x + out.x;
    b->p0.y = w->pos.y + out.y;
    b->p0.z = w->pos.z + out.z;
    func_800576FC(&w->mm[0], &D_8015C2E0, &out);
    b->p1.x = w->pos.x + out.x;
    b->p1.y = w->pos.y + out.y;
    b->p1.z = w->pos.z + out.z;
    if (w->state == 4 && b->sub == 2) {
        b->pos = w->pos;
        x = 1500.0f - w->timer * 46.0f;
        b->f18 = x * x;
        func_800EED20(b);
    }
}
