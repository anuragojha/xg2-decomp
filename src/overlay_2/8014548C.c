typedef struct { f32 x, y, z; } V3;
typedef struct { s16 f0, idx, n[2]; V3 a[2], b[2], c[2], d[2]; } TP;
typedef struct {
    V3 p0; u8 padC[0x34 - 0xC]; V3 pos; V3 fwd; u8 pad4C[0x100 - 0x4C]; V3 f100; u8 pad10C[0x340 - 0x10C]; V3 f340;
    u8 pad34C[0x3B0 - 0x34C]; TP ps; u8 pad418[0x588 - 0x418]; s32 f588; u8 pad58C[0x668 - 0x58C];
} SH;
typedef struct { V3 p; s16 on; u8 c[6]; } TE;
typedef struct TO {
    SH *P32 owner; struct TO *P32 parent; TE tr[30]; f32 a; f32 b; f32 c; V3 out; s32 life; s32 cnt; s32 head; s32 ang1; s32 ang2;
    s32 mode; s32 state; u8 pad294[4]; V3 last; u8 pad2A4[0x2B0 - 0x2A4]; void *P32 fn;
} TO;
extern s32 D_8017CC58, D_80091968;
extern SH D_80170880[];
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_800FFAFC(TO *);
void func_800FFC78(TO *);
f32 func_80058A00(f32 a, f32 b, f32 t);
void func_8012A290(SH *, f32, f32, s32);
f32 sqrtf(f32);

void func_8014548C(TO * P32 o) {
    f32 z;
    V3 *pv;
    V3 pos;
    V3 vel;
    V3 dir;
    V3 t;
    V3 d;
    TO *self;
    SH *w;
    SH *p;
    TP *ps;
    TE *e;
    s32 i, j;
    f32 k1, k2, m, dd;

    self = o;
    w = o->owner;
    pos = o->last;
    if (self->owner != 0) {
        if (self->owner->f588 == 5) {
            if (self->state != 2) {
                self->state = 2;
                self->life = 255;
            }
        } else {
            vel.x = (w->pos.x - pos.x) / D_8017CC58;
            vel.y = (w->pos.y - pos.y) / D_8017CC58;
            vel.z = (w->pos.z - pos.z) / D_8017CC58;
            self->last = w->pos;
            dir = w->fwd;
        }
        ps = &w->ps;
    } else {
        vel.x = (self->parent->last.x - pos.x) / D_8017CC58;
        vel.y = (self->parent->last.y - pos.y) / D_8017CC58;
        vel.z = (self->parent->last.z - pos.z) / D_8017CC58;
        self->last = self->parent->last;
        ps = (TP *)((u8 *)self->parent + 52);
    }
    if (self->owner != 0) {
        k2 = 0.07874016f;
        k1 = 0.03937008f;
        if (self->mode == 1) {
            k2 = -0.07874016f;
        }
        e = self->tr;
        for (i = 0; i < 30; e++, i++) {
            if (e->on == 1) {
                e->p.x += e->c[0] * k1 + e->c[3] * k2;
                e->p.y += e->c[1] * k1 + e->c[4] * k2;
                e->p.z += e->c[2] * k1 + e->c[5] * k2;
            }
        }
    }
    for (i = 0; i < D_8017CC58;) {
        switch (self->state) {
        case 0:
        case 1:
            pos.x += vel.x;
            pos.y += vel.y;
            pos.z += vel.z;
            if (--self->cnt == 0) {
                if (--self->head < 0) {
                    self->head = 29;
                }
                self->cnt = 2;
                e = &self->tr[self->head];
                t = pos;
                if (self->owner != 0) {
                    t.x += self->a * w->f100.x;
                    t.y += self->a * w->f100.y;
                    t.z += self->a * w->f100.z;
                    t.x += self->b * dir.x;
                    t.y += self->b * dir.y;
                    t.z += self->b * dir.z;
                    t.x -= self->c * w->f340.x;
                    t.y -= self->c * w->f340.y;
                    t.z -= self->c * w->f340.z;
                }
                e->p = t;
                dir.x = ps->b[ps->idx].x;
                dir.y = ps->b[ps->idx].y;
                dir.z = ps->b[ps->idx].z;
                func_80056788(&dir.x, &dir.y, &dir.z);
                { u8 *q = &e->c[0]; *q = dir.x * 127.0f; }
                { u8 *q = &e->c[1]; *q = dir.y * 127.0f; }
                { u8 *q = &e->c[2]; *q = dir.z * 127.0f; }
                { u8 *q = &e->c[3]; *q = ps->d[ps->idx].x * 127.0f; }
                { u8 *q = &e->c[4]; *q = ps->d[ps->idx].y * 127.0f; }
                { u8 *q = &e->c[5]; *q = ps->d[ps->idx].z * 127.0f; }
                e->on = 1;
            }
            if (--self->life <= 0) {
                self->state = 2;
                self->life = 255;
            }
            break;
        case 2:
            self->life -= 4;
            if (self->life <= 0) {
                o->fn = func_800FFC78;
                self->life = 0;
            }
            break;
        }
        i++;
        self->ang1 = (self->ang1 + 1) & 0x3FFF;
        self->ang2 = (self->ang2 + 2) & 0x3FFF;
    }
    if (self->state != 2) {
        t = pos;
        if (self->owner != 0) {
            t.x += self->a * w->f100.x;
            t.y += self->a * w->f100.y;
            t.z += self->a * w->f100.z;
            t.x += self->b * dir.x;
            t.y += self->b * dir.y;
            t.z += self->b * dir.z;
            t.x -= self->c * w->f340.x;
            t.y -= self->c * w->f340.y;
            t.z -= self->c * w->f340.z;
        }
        self->out = t;
    }
    func_800FFAFC(o);
    if (self->owner != 0 && (u32)(w->f588 - 4) >= 2) {
        for (i = 0; i < D_80091968; i++) {
            p = &D_80170880[i];
            if (p == w) {
                continue;
            }
            for (j = 0, e = self->tr, m = 99999.0f, pv = &p->p0; j < 30; e++, j++) {
                if (e->on == 1) {
                    d.x = pv->x - e->p.x;
                    d.y = pv->y - e->p.y;
                    d.z = pv->z - e->p.z;
                    dd = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
                    if (dd < m) {
                        m = dd;
                    }
                }
            }
            if (m < 512.0f) {
                m -= 256.0f;
                z = 0.0f;
                if (m < 0.0f) {
                    m = z;
                }
                func_8012A290(p, func_80058A00(1.0f, 0.1f, m * 16.0f), 2.0f, 0);
            }
        }
    }
}
