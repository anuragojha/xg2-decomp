typedef struct { u16 k, t, f4, f6; } KI;
typedef struct { u16 f0, flags, f4, f6, f8; s16 f10; } KE;
typedef struct { u8 pad[16]; s32 f10; f32 f14; Vec3f pos; Vec3f dir; Vec3f up; f32 roll; u8 pad40[12]; KE *P32 keys; s32 *P32 data; KI *P32 idx; } AN;
void func_8009F11C(f32 *, f32, f32 *);
void func_8009EFA0(f32 *, f32 *, f32 *);
s32 func_8009DB60(f32, f32, f32, f32, f32, f32, f32 *, f32 *, f32 *);
void func_8007B178(void *, f32, f32, f32, f32);
void func_8007A9C8(void *, f32, f32, f32, f32 *, f32 *, f32 *);

static inline f32 lerp(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

void func_8009E5C0(AN * P32 o, AN * P32 b, s32 i, s32 j, f32 t) {
    u8 mtx[64];
    f32 pa[12];
    f32 pb[12];
    f32 v[3];
    f32 w[3];
    f32 ax, ay, az;
    KI *ka, *kb, *qa, *qb;
    KE *base, *e0, *e1, *e2, *e3;
    f32 fa, fb, ta, tb, dx, dy, dz, r0, r1, roll;
    s32 n;
    s32 *da, *db;

    ka = o->idx ? &o->idx[i] : 0;
    kb = o->idx ? &o->idx[j] : 0;
    base = o->keys;
    e0 = base;
    if (ka) {
        e0 = &base[ka->k];
    }
    e1 = base;
    if (kb) {
        e1 = &base[kb->k];
    }
    e2 = e0;
    if (ka) {
        e2++;
    }
    e3 = e1;
    if (kb) {
        e3++;
    }
    if (!(o->f10 = e0->flags & 1)) {
        return;
    }
    fa = ka ? ka->t * (1.0f / 65536) : 0.0f;
    fb = kb ? kb->t * (1.0f / 65536) : 0.0f;
    o->f14 = lerp((e0->f4 * (1.0f - fa) + e2->f4 * fa) * (1.0f / 4096), (e1->f4 * (1.0f - fb) + e3->f4 * fb) * (1.0f / 4096), t);
    if (b != 0) {
        if (b->idx != 0) {
            qa = &b->idx[i];
            qb = &b->idx[j];
            da = b->data + qa->k * 24;
            db = b->data + qb->k * 24;
            ta = qa->f4 * (1.0f / 65536);
            tb = qb->f4 * (1.0f / 65536);
            for (n = 0; n < 12; n++) {
                pa[n] = da[n] * (1.0f / 256);
                pb[n] = db[n] * (1.0f / 256);
            }
            func_8009F11C(pa, ta, v);
            func_8009F11C(pb, tb, w);
            v[0] = v[0] * (1.0f - t) + w[0] * t;
            v[1] = v[1] * (1.0f - t) + w[1] * t;
            v[2] = v[2] * (1.0f - t) + w[2] * t;
        } else {
            da = b->data;
            for (n = 0; n < 3; n++) {
                v[n] = da[n] * (1.0f / 256);
            }
        }
        dx = v[0] - o->pos.x;
        dy = v[1] - o->pos.y;
        dz = v[2] - o->pos.z;
    } else {
        if (o->idx != 0) {
            da = o->data + ka->k * 24;
            db = o->data + kb->k * 24;
            ta = ka->f6 * (1.0f / 65536);
            tb = kb->f6 * (1.0f / 65536);
            for (n = 0; n < 12; n++) {
                pa[n] = da[n + 12] * (1.0f / 256);
                pb[n] = db[n + 12] * (1.0f / 256);
            }
            func_8009F11C(pa, ta, v);
            func_8009F11C(pb, tb, w);
            v[0] = v[0] * (1.0f - t) + w[0] * t;
            v[1] = v[1] * (1.0f - t) + w[1] * t;
            v[2] = v[2] * (1.0f - t) + w[2] * t;
        } else {
            da = o->data;
            for (n = 0; n < 3; n++) {
                v[n] = da[n + 3] * (1.0f / 256);
            }
        }
        dx = v[0];
        dy = v[1];
        dz = v[2];
    }
    if (dx * dx + dy * dy + dz * dz > 0.001f) {
        o->dir.x = dx;
        o->dir.y = dy;
        o->dir.z = dz;
    }
    func_8009EFA0(&o->dir.x, &o->dir.y, &o->dir.z);
    if (!func_8009DB60(0.0f, 0.0f, 1.0f, o->dir.x, o->dir.y, o->dir.z, &o->up.x, &o->up.y, &o->up.z)) {
        if (!func_8009DB60(1.0f, 0.0f, 0.0f, o->dir.x, o->dir.y, o->dir.z, &o->up.x, &o->up.y, &o->up.z)) {
            func_8009DB60(0.0f, 1.0f, 0.0f, o->dir.x, o->dir.y, o->dir.z, &o->up.x, &o->up.y, &o->up.z);
        }
    }
    r0 = e1->f10 * (1.0f / 64);
    r1 = e3->f10 * (1.0f / 64);
    ax = e0->f10 * (1.0f / 64);
    ay = e2->f10 * (1.0f / 64);
    while (ax - ay > 180.0f) {
        ax -= 360.0f;
    }
    while (ay - ax > 180.0f) {
        ay -= 360.0f;
    }
    while (r0 - r1 > 180.0f) {
        r0 -= 360.0f;
    }
    while (r1 - r0 > 180.0f) {
        r1 -= 360.0f;
    }
    roll = ax * (1.0f - fa) + ay * fa;
    roll = roll * (1.0f - t) + (r0 * (1.0f - fb) + r1 * fb) * t;
    func_8007B178(mtx, -roll, o->dir.x, o->dir.y, o->dir.z);
    func_8007A9C8(mtx, o->up.x, o->up.y, o->up.z, &ax, &ay, &az);
    o->roll = roll;
    o->up.x = ax;
    o->up.y = ay;
    o->up.z = az;
}
