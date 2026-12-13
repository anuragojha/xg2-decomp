typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 pad0[0x78]; f32 f78; u8 pad7C[4]; f32 f80; } MD;
typedef struct {
    u8 pad0[0xC]; MD *P32 fC; V3 a; V3 b; u8 pad28[0x34 - 0x28]; V3 c; V3 d;
    u8 pad4C[0x2DC - 0x4C]; f32 speed; u8 pad2E0[0x3B0 - 0x2E0]; u8 ps[0x618 - 0x3B0]; s32 f618;
} OW;
typedef struct { V3 p; s32 age; } TR;
typedef struct {
    u8 pad0[0xC]; V3 pos; u8 pad18[0x24 - 0x18]; OW *P32 own; V3 off; u8 r, g, b; u8 mode; u8 f38; u8 head; u8 pad3A[2];
    s32 a; s32 f40; f32 f44; u8 pad48[4]; s32 light[2]; u8 col[3]; u8 pad57; V3 lpos; f32 f64; u8 pad68[0x78 - 0x68];
    s32 f78; void *P32 f7C; TR tr[8];
} TO;
extern s32 D_8017CC58;
extern f32 D_80174728;
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_800576FC(MT *, V3 *, V3 *);
void func_800567DC(f32 *, f32 *, f32 *);
void func_80057B74(V3 *, V3 *, V3 *);
void func_800EED20(s32 *);

void func_80137D64(TO * P32 o) {
    V3 u;
    V3 f;
    V3 s;
    V3 old;
    V3 n;
    V3 t;
    V3 r;
    MT m1;
    MT m2;
    OW *w;
    TR *e;
    s32 i, j;
    f32 fv, k, dx, dy, dz;

    w = o->own;
    if (o->mode != 0) {
        fv = w->speed * 400.0f;
        if (!(fv <= 255.0f)) {
            fv = 255.0f;
        }
        i = fv;
        if (o->a < i) {
            o->a += D_8017CC58 * 24;
            if (i < o->a) {
                o->a = i;
            }
        } else {
            o->a -= D_8017CC58 * 8;
            if (o->a < i) {
                o->a = i;
            }
        }
        if (o->f40 < i) {
            o->f40 += D_8017CC58 * 6;
            if (i < o->f40) {
                o->f40 = i;
            }
        } else {
            o->f40 -= D_8017CC58 * 8;
            if (o->f40 < i) {
                o->f40 = i;
            }
        }
    } else {
        i = 255;
        if (w->f618 == 0) {
            fv = w->speed * 200.0f;
            if (!(fv <= 255.0f)) {
                fv = 255.0f;
            }
            i = fv;
        }
        if (o->a < i) {
            o->a += D_8017CC58 * 32;
            if (i < o->a) {
                o->a = i;
            }
        } else {
            o->a -= D_8017CC58 * 24;
            if (o->a < i) {
                o->a = i;
            }
        }
        if (o->f44 < w->speed) {
            o->f44 += D_8017CC58 * 0.06f;
            if ((w->speed <= 1.0f ? w->speed : 1.0f) < o->f44) {
                o->f44 = w->speed <= 1.0f ? w->speed : 1.0f;
            }
        } else {
            o->f44 -= D_8017CC58 * 0.1f;
            if (o->f44 < w->speed) {
                o->f44 = w->speed;
            }
        }
    }
    old = o->pos;
    if (o->f38 != 0) {
        dx = w->d.x;
        dy = w->d.y;
        dz = w->d.z;
        func_80058294(&m1, w->a.x - w->c.x, w->a.y - w->c.y, w->a.z - w->c.z, dx, dy, dz);
        t.x = w->fC->f78;
        t.y = 0.0f;
        t.z = w->fC->f80;
        func_800576FC(&m1, &t, &r);
        func_80058294(&m2, r.x + w->c.x - w->b.x, r.y + w->c.y - w->b.y, r.z + w->c.z - w->b.z, dx, dy, dz);
        t.x = o->off.x;
        t.y = o->off.y;
        t.z = -o->off.z;
        func_800576FC(&m2, &t, &n);
        n.x += w->b.x;
        n.y += w->b.y;
        n.z += w->b.z;
    } else {
        u = w->d;
        f.x = w->a.x - w->c.x;
        f.y = w->a.y - w->c.y;
        f.z = w->a.z - w->c.z;
        func_800567DC(&f.x, &f.y, &f.z);
        func_80057B74(&f, &u, &s);
        func_800567DC(&s.x, &s.y, &s.z);
        func_80057B74(&s, &f, &u);
        func_800567DC(&u.x, &u.y, &u.z);
        n.x = w->c.x + o->off.x * s.x + o->off.y * u.x + o->off.z * f.x;
        n.y = w->c.y + o->off.x * s.y + o->off.y * u.y + o->off.z * f.y;
        n.z = w->c.z + o->off.x * s.z + o->off.y * u.z + o->off.z * f.z;
    }
    o->pos = n;
    for (i = 0; i < D_8017CC58; i++) {
        if (o->a > 0) {
            if (++o->head >= 8) {
                o->head = 0;
            }
            k = (f32)(i + 1) / D_8017CC58;
            e = &o->tr[o->head];
            e->p.x = n.x * k + old.x * (1.0f - k);
            e->p.y = n.y * k + old.y * (1.0f - k);
            e->p.z = n.z * k + old.z * (1.0f - k);
            e->age = 0;
        }
        j = o->head;
        while (o->tr[j].age >= 0) {
            e = &o->tr[j];
            if (++e->age >= 8) {
                e->age = -1;
            }
            if (--j < 0) {
                j = 7;
            }
            if (j == o->head) {
                break;
            }
        }
    }
    if (o->a > 0 && D_80174728 < 1.0f) {
        { u8 *q = &o->col[0]; *q = (((u8)(o->r / 3) + 64) * o->a / 255) * (1.0f - D_80174728); }
        { u8 *q = &o->col[1]; *q = (((u8)(o->g / 3) + 64) * o->a / 255) * (1.0f - D_80174728); }
        { u8 *q = &o->col[2]; *q = (((u8)(o->b / 3) + 64) * o->a / 255) * (1.0f - D_80174728); }
        o->f64 = 16384.0f;
        o->lpos = o->pos;
        o->f78 = 0;
        o->f7C = w->ps;
        func_800EED20(o->light);
    }
}
