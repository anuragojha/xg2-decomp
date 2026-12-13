typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f pz, p0, f18, p1, f30, f3C; f32 a; s32 f76, f80, best; } SB;
typedef struct { u8 pad[160]; f32 f160; s32 f164; } MD;
typedef struct { s16 a, b; } TB;
typedef struct RC {
    Vec3f f0;
    MD *P32 m;
    Vec3f f10;
    u8 pad1C[36];
    Vec3f f40;
    u8 pad4C[108];
    Vec3f fB8;
    u8 padC4[608];
    s32 f324;
    u8 pad328[4];
    s32 f32C;
    u8 pad330[16];
    Vec3f f340;
    u8 pad34C[4];
    s32 f350;
    u8 pad354[68];
    Vec3f f398;
    u8 pad3A4[14];
    s16 h3B2, h3B4, h3B6;
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
    u8 pad3B8[120];
    u16 f432;
    u8 pad432[2];
#else
    u8 pad3B8[122];
    u16 f432;
#endif
    u8 pad434[300];
    s32 f560;
    u8 pad564[4];
    s32 f568;
    u8 pad56C[44];
    s32 f598;
    u8 pad59C[28];
    s32 f5B8;
    s32 f5BC;
    u8 pad5C0[168];
} RC;
typedef struct {
    u8 pad0[12];
    Vec3f pos;
    u8 pad18[6];
    s16 f1E;
    u8 pad20[272];
    MT mm[13];
    u8 pad470[128];
    RC *P32 owner;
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
typedef struct { Vec3f dir, up, pos; s32 a, b, c; u32 d; s32 e; f32 spd; } ST;
extern s32 D_8017CC58;
extern f32 D_8015BA34[];
extern TB D_8014D5B8[];
extern s32 D_80091968;
extern RC D_80170880[];
void func_8005CFE0(s32, s32);
void func_8005E04C(RC *, s32, f32, s32);
f32 func_80058A00(f32, f32, f32);
void func_80112500(WP *, RC *);
void func_80112674(WP *, RC *);
void func_801121A4(WP *, RC *);
void func_80112350(WP *, RC *, PC_DECL_AS(f32, s32), s32);
void func_80111E80(WP *);
void func_801252CC(WP *);
void func_801114B8(RC *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_80057B74(Vec3f *, Vec3f *, Vec3f *);
void func_80056788(f32 *, f32 *, f32 *);
void func_8010D09C(ST *, Vec3f *, s32, s32);
f32 sqrtf(f32);

static inline f32 dot3(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_80123FE4(WP * P32 w_) {
    WP *w = w_;
    ST st;
    MT m96;
    Vec3f e;
    Vec3f u;
    Vec3f s;
    Vec3f dir;
    Vec3f q;
    Vec3f v;
    Vec3f o2;
    Vec3f tg;
    WP *p;
    RC *o;
    RC *r;
    SB *b;
    s32 n, i, best, fired;
    f32 rate, spd, bd, dist, t, c1, c2, k, t1, t2;

    fired = 0;
    p = w_;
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
            w->state = 2;
            func_8005CFE0(139, o->f560);
            if (o->f568 != 0) {
                func_8005E04C(o, 81, 1.0f, 0x10000);
            }
        }
        break;
    case 2:
        b->a = func_80058A00(b->a, -45.0f, rate);
        if (b->a <= -40.0f) {
            b->a = -40.0f;
            o->f324 = w->f534;
            o->f32C = D_8014D5B8[w->f534].b;
            o->f350 = 0;
            w->state = 3;
        }
        break;
    case 3:
        if (w->f548 != 0) {
            w->state = 7;
            func_80112500(w, o);
        } else if (o->f350 != 0) {
            w->timer = 900;
            w->state = 4;
            o->f350 = 0;
            b->f80 = 0;
        }
        break;
    case 4:
        o->f5BC = 15;
        w->timer -= D_8017CC58;
        if (w->timer <= 0) {
            w->state = 5;
            o->f350 = 0;
            b->f80 = 0;
        }
        break;
    case 5:
        o->f5B8 += D_8017CC58 * 10;
        b->a = func_80058A00(b->a, 5.0f, rate);
        if (0.0f <= b->a) {
            b->a = 0.0f;
            w->state = 6;
            func_80112500(w, o);
            func_801114B8(o);
            o->f350 = 0;
        }
        break;
    case 6:
    case 7:
        func_80112674(w, o);
        break;
    }
    func_801121A4(w, o);
    func_80112350(w, o, PC_ARG_AS(f32, s32, o->m->f160 + b->a), o->m->f164);
    func_80111E80(w);
    u = o->f340;
    func_80057B74(&u, &w->up, &s);
    func_80056788(&s.x, &s.y, &s.z);
    tg.x = o->f10.x + o->fB8.x;
    tg.y = o->f10.y + o->fB8.y;
    tg.z = o->f10.z + o->fB8.z;
    q = o->f340;
    dir = q;
    spd = sqrtf(o->f398.x * o->f398.x + o->f398.y * o->f398.y + o->f398.z * o->f398.z);
    best = -1;
    if (w->state == 3 || w->state == 4) {
        bd = 3072.0f;
        for (i = 0; i < D_80091968; i++) {
            if (&D_80170880[i] == o) {
                continue;
            }
            if (D_80170880[i].f598 == 1) {
                continue;
            }
            e.x = w->pos.x - D_80170880[i].f10.x;
            e.y = w->pos.y - D_80170880[i].f10.y;
            e.z = w->pos.z - D_80170880[i].f10.z;
            dist = sqrtf(e.x * e.x + e.y * e.y + e.z * e.z);
            if (dist < bd) {
                bd = dist;
                best = i;
            }
        }
        if (best != -1) {
            tg.x = D_80170880[best].f0.x + D_80170880[best].f40.x * 30.0f;
            tg.y = D_80170880[best].f0.y + D_80170880[best].f40.y * 30.0f;
            tg.z = D_80170880[best].f0.z + D_80170880[best].f40.z * 30.0f;
            dir.x = tg.x - w->pos.x;
            dir.y = tg.y - w->pos.y;
            dir.z = tg.z - w->pos.z;
            t = dot3(&dir, &w->up);
            if (t == 0.0f) {
                dir = b->f18;
                b->best = best;
                goto skip;
            }
            dir.x = dir.x - w->up.x * t;
            dir.y = dir.y - w->up.y * t;
            dir.z = dir.z - w->up.z * t;
            func_80056788(&dir.x, &dir.y, &dir.z);
        }
        b->best = best;
    skip:
        if (w->state == 4) {
            b->f80 -= D_8017CC58;
            if (b->f80 <= 0) {
                b->f80 += 3;
                if (b->f80 < 0) {
                    b->f80 = 3;
                }
            }
            b->f76 -= D_8017CC58;
            if (b->f76 <= 0) {
                fired = 1;
                b->f76 = 5;
            }
        }
    }
    b->f18.x = func_80058A00(b->f18.x, dir.x, 2048.0f);
    b->f18.y = func_80058A00(b->f18.y, dir.y, 2048.0f);
    b->f18.z = func_80058A00(b->f18.z, dir.z, 2048.0f);
    func_80056788(&b->f18.x, &b->f18.y, &b->f18.z);
    c1 = dot3(&b->f18, &u);
    t1 = c1 * 105.0f;
    c2 = dot3(&b->f18, &s);
    t2 = c2 * 50.0f;
    b->p0.x = u.x * t1 + s.x * t2;
    b->p0.y = u.y * t1 + s.y * t2;
    b->p0.z = u.z * t1 + s.z * t2;
    t1 = c1 * 110.0f;
    t2 = c2 * 54.0f;
    b->p1.x = u.x * t1 + s.x * t2;
    b->p1.y = u.y * t1 + s.y * t2;
    b->p1.z = u.z * t1 + s.z * t2;
    if (best != -1) {
        e.x = tg.x - (b->p1.x + w->pos.x);
        e.y = tg.y - (b->p1.y + w->pos.y);
        e.z = tg.z - (b->p1.z + w->pos.z);
        k = spd + 50.0f;
        k = sqrtf(e.x * e.x + e.y * e.y + e.z * e.z) / k;
        tg.x += D_80170880[best].f398.x * k;
        tg.y += D_80170880[best].f398.y * k;
        tg.z += D_80170880[best].f398.z * k;
        q.x = tg.x - (b->p1.x + w->pos.x);
        q.y = tg.y - (b->p1.y + w->pos.y);
        q.z = tg.z - (b->p1.z + w->pos.z);
        if (fired != 0) {
            spd = sqrtf(q.x * q.x + q.y * q.y + q.z * q.z) / k - 50.0f;
        }
        func_80056788(&q.x, &q.y, &q.z);
    }
    t1 = c1 * 80.0f;
    dir.x = u.x * t1;
    dir.y = u.y * t1;
    dir.z = u.z * t1;
    dir.x = b->p0.x - dir.x;
    dir.y = b->p0.y - dir.y;
    dir.z = b->p0.z - dir.z;
    func_80056788(&dir.x, &dir.y, &dir.z);
    c1 = dot3(&dir, &q);
    if (c1 < 0.34f) {
        b->f30 = dir;
    } else {
        b->f30 = q;
    }
    b->f3C = w->up;
    if (fired != 0) {
        st.pos = b->p1;
        st.pos.x += w->pos.x;
        st.pos.y += w->pos.y;
        st.pos.z += w->pos.z;
        st.up = w->up;
        st.dir = b->f30;
        st.a = o->h3B2;
        st.b = o->h3B4;
        st.c = o->h3B6;
        st.d = o->f432;
        st.spd = spd;
        st.e = o->f560;
        func_8010D09C(&st, &b->p1, 16, 0);
    }
    func_801252CC(p);
    if (p->f1E == 0) {
        return;
    }
    func_80058294(&w->mm[0], w->dir.x, w->dir.y, w->dir.z, w->up.x, w->up.y, w->up.z);
    func_80058294(&m96, dir.x, dir.y, dir.z, w->up.x, w->up.y, w->up.z);
    func_80056ADC(&m96, &w->mm[1], b->p0.x, b->p0.y, b->p0.z);
    func_80058294(&m96, b->f30.x, b->f30.y, b->f30.z, b->f3C.x, b->f3C.y, b->f3C.z);
    func_80056ADC(&m96, &w->mm[2], b->p1.x, b->p1.y, b->p1.z);
    if (b->f80 != 0) {
        v.x = 0.0f;
        v.y = 0.0008620000444352627f;
        v.z = -26.623878479003906f;
        func_800576FC(&w->mm[2], &v, &o2);
        o2.x += w->pos.x;
        o2.y += w->pos.y;
        o2.z += w->pos.z;
        b->pz = o2;
    }
}
