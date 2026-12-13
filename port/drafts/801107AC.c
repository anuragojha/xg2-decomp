/* CC_FLAGS: -fforce-addr */
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { s16 f0; s16 idx; s16 h[2]; V3 p[2]; V3 q[2]; V3 n[2]; V3 t[2]; V3 r0; f32 f74; f32 f78; f32 f7C; s16 f80[2]; s16 f84[2]; } PS;
typedef struct { u8 pad[0x278]; s32 f278; } TG;
typedef struct { V3 n; u8 padC[0x38 - 0xC]; } HT;
typedef struct {
    u8 pad0[0x1C];
    V3 f1C;
    u8 pad28[0x34 - 0x28];
    V3 f34;
    u8 pad40[0x3B2 - 0x40];
    s16 f3B2;
    
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
u8 pad3B4[0x430 - 0x3B4]; u16 f432; u16 f430;
#else
u8 pad3B4[0x432 - 0x3B4];
    u16 f432;
#endif

    s16 f434[6];
    s32 f440;
    u8 pad444[0x450 - 0x444];
    s32 f450;
    u8 pad454[0x568 - 0x454];
    s32 f568;
    u8 pad56C[0x668 - 0x56C];
} PL;
typedef struct {
    u8 pad0[0x34];
    PS ps;
    MT m1;
    MT m2;
    TG *P32 f13C;
    V3 dir;
    V3 vel;
    V3 tgt;
    f32 speed;
    f32 roll;
    s16 state;
    s16 timer;
    u8 pad170[0x298 - 0x170];
    V3 pos;
    u8 pad2A4[0x2B8 - 0x2A4];
    s32 snd;
    s32 vis;
} WP;
extern PL D_80170880[];
extern s32 D_8017CC58, D_80091968, D_80168EAC, D_80173C28, D_80091E74;
f32 sqrtf(f32);
void func_8005CE14(s32);
f32 func_80058A00(f32 a, f32 b, f32 t);
s32 func_800F3840(PS *, V3 *, V3 *, V3 *);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80101CC0(void *, V3 *, V3 *, V3 *);
void func_800FDA98(V3 *, V3 *, s32, HT *);
void func_800FFAFC(WP *);
void func_80056980(f32 *m, f32 a);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
s16 func_80058940(s32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056ADC(f32 *a, f32 *b, f32 x, f32 y, f32 z);
void func_8005E1B4(V3 *, V3 *, s32, f32, s32, s32 *);
s32 func_8005D9BC(f32, f32, f32, f32, f32, f32, f32 *, s32 *, s32 *, s32 *, s32);
s32 func_8005CCE0(s32 a0, f32 a1, s32 a2, s32 a3, s32 a4);

void func_801107AC(WP * P32 w_) {
    HT hit;
    V3 nrm;
    V3 d;
    V3 mv;
    V3 old;
    MT mB;
    MT mA;
    f32 vol;
    s32 pr, a, b;
    WP *w;
    PL *p;
    s32 close, rank, i, target, j, d2;
    s16 alt;
    s32 id;
    f32 k, lim, s, r2;
    V3 *pt;
    V3 *pd;
    V3 *pp;
    V3 *vp;
    V3 *tp;

    close = 0;
    w = w_;
    switch (w->state) {
    case 0:
        if (--w->timer == 0) {
            w->state = 1;
        }
        break;
    case 1:
        if (w->f13C != 0) {
            w->f13C->f278 = 100;
        }
        break;
    case 2:
        D_80168EAC = 1;
        if (w->f13C != 0) {
            w->f13C->f278 = 0;
        }
        if (w_->snd != 0) {
            func_8005CE14(w_->snd);
            w_->snd = 0;
        }
        break;
    }
    rank = 1;
    i = 0;
    old = w_->pos;
    target = i;
    for (; i < D_80091968; i++) {
        if (D_80170880[i].f440 == rank) {
            rank++;
            if (D_80170880[i].f450 == 0) {
                target = i;
                break;
            }
            i = -1;
        }
    }
    p = &D_80170880[target];
    k = w->speed * 4.0f + 128.0f;
    id = D_80170880[target].f434[p->f3B2];
    lim = func_80058A00(1024.0f, 512.0f, k * 6.0f);
    for (j = 0; j < D_8017CC58; j++) {
        if (id != w->ps.f84[w->ps.idx]) {
            alt = w->ps.idx ^ 1;
            if (w->ps.h[alt] != -1 && id == w->ps.f84[alt]) {
                w->ps.idx = alt;
                w->vel = w->ps.n[alt];
                w->tgt = w->ps.p[w->ps.idx];
            }
        } else if (w->state == 1 && (u16)(w->ps.f80[N64_LO16_IDX] - p->f432 + 1999) < 2099) {
            d.x = w_->pos.x - p->f1C.x;
            d.y = w_->pos.y - p->f1C.y;
            d.z = w_->pos.z - p->f1C.z;
            r2 = d.x * d.x + d.y * d.y + d.z * d.z;
            if (r2 < 16777216.0f) {
                close = 1;
                k = 4096.0f;
            }
        }
        s = w->speed;
        d.x = w->tgt.x - w_->pos.x;
        d.y = w->tgt.y - w_->pos.y;
        d.z = w->tgt.z - w_->pos.z;
        if (lim < sqrtf(d.x * d.x + d.y * d.y + d.z * d.z)) {
            s *= 0.5f;
        }
        w->tgt.x += w->vel.x * s;
        w->tgt.y += w->vel.y * s;
        w->tgt.z += w->vel.z * s;
        func_800F3840(&w->ps, &w->tgt, &nrm, &w->dir);
        w->tgt = w->ps.p[w->ps.idx];
        func_80056788(&nrm.x, &nrm.y, &nrm.z);
        r2 = 200.0f;
        w->tgt.x -= nrm.x * r2;
        w->tgt.y -= nrm.y * r2;
        w->tgt.z -= nrm.z * r2;
        w->vel = w->ps.n[w->ps.idx];
        if (close == 0) {
            d.x = w->tgt.x - w_->pos.x;
            d.y = w->tgt.y - w_->pos.y;
            d.z = w->tgt.z - w_->pos.z;
        } else {
            d.x = p->f34.x - w_->pos.x;
            d.y = p->f34.y - w_->pos.y;
            d.z = p->f34.z - w_->pos.z;
        }
        func_80056788(&d.x, &d.y, &d.z);
        w->dir.x = func_80058A00(w->dir.x, d.x, k);
        w->dir.y = func_80058A00(w->dir.y, d.y, k);
        w->dir.z = func_80058A00(w->dir.z, d.z, k);
        w_->pos.x += w->dir.x * w->speed;
        w_->pos.y += w->dir.y * w->speed;
        w_->pos.z += w->dir.z * w->speed;
        d.x = w_->pos.x - p->f1C.x;
        d.y = w_->pos.y - p->f1C.y;
        d.z = w_->pos.z - p->f1C.z;
        r2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (w->state == 1 && r2 < 12100.0f) {
            func_80101CC0(0, &w_->pos, &w->dir, &w->ps.q[w->ps.idx]);
            w->state = 2;
            return;
        }
    }
    s = w->speed * D_8017CC58;
    mv.x = w->dir.x * s;
    mv.y = w->dir.y * s;
    mv.z = w->dir.z * s;
    func_800FDA98(&old, &w_->pos, 50, &hit);
    mv.x += hit.n.x;
    mv.y += hit.n.y;
    mv.z += hit.n.z;
    if (mv.x == 0.0f && mv.y == 0.0f && mv.z == 0.0f) {
        mv.x = 0.1f;
        hit.n.x += 0.1f;
    }
    func_80056788(&mv.x, &mv.y, &mv.z);
    w->dir.x = mv.x;
    w->dir.y = mv.y;
    w->dir.z = mv.z;
    w->roll = ((w->ps.t + w->ps.idx)->z * w->dir.z + (w->dir.x * w->ps.t[w->ps.idx].x + w->dir.y * w->ps.t[w->ps.idx].y)) * 90.0f;
    w->speed += D_8017CC58 * 0.05f;
    if (110.0f <= w->speed) {
        w->speed = 110.0f;
    }
    func_800FFAFC(w_);
    if (w_->vis != 0) {
        func_80056980(&mA, w->roll);
        func_80058294(&mB, w->dir.x, w->dir.y, w->dir.z, -nrm.x, -nrm.y, -nrm.z);
        func_80056EA8(&mA, &mB, &w->m1);
        func_80056980(&mB, func_80058940(360));
        func_80056E5C(&mA, 2.0f, 2.0f, 2.0f);
        func_80056EA8(&mA, &mB, &mB);
        func_80056ADC(&mB, &w->m2, 0.0f, 0.0f, -13.555527f);
    }
    if (w->state != 2) {
        old.x = (w_->pos.x - old.x) / D_8017CC58;
        old.y = (w_->pos.y - old.y) / D_8017CC58;
        old.z = (w_->pos.z - old.z) / D_8017CC58;
        k = 1.0f;
        func_8005E1B4(&w_->pos, &old, 62, k, 0x10000, &w_->snd);
        if (target < D_80173C28 && (D_80091E74 % 25) < D_8017CC58) {
            a = 64;
            vol = k;
            pr = 0x10000;
            b = 0;
            if (func_8005D9BC(w_->pos.x, w_->pos.y, w_->pos.z, 0.0f, 0.0f, 0.0f, &vol, &pr, &a, &b, D_80170880[target].f568) != 0) {
                d2 = pr * 2;
                if (0x10000 < d2) {
                    d2 = 0x10000;
                }
                func_8005CCE0(10, k, d2, a, b);
            }
        }
    }
}
