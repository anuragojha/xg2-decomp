typedef struct { Vec3f pos; Vec3f vel; Vec3f acc; } BP;
typedef struct { u8 pad[12]; Vec3f c; u8 pad18[12]; Vec3f ax[3]; f32 ext[3]; BP p[8]; } BX;
extern s32 D_8017CC58;
s16 func_80058940(s32);
void func_800567DC(f32 *, f32 *, f32 *);

#define DOT(a, b) ((a)->x * (b)->x + (a)->y * (b)->y + (a)->z * (b)->z)

static inline f32 dot3(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_80149868(BX * P32 a) {
    Vec3f d;
    f32 r[3];
    BP *q;
    Vec3f *v;
    Vec3f *c = &a->c;
    s32 i, j, hit, n;
    f32 dot;
    f32 m1, p1;

    for (i = 0; i < 8; i++) {
        q = &a->p[i];
        q->pos.x += q->vel.x * D_8017CC58;
        q->pos.y += q->vel.y * D_8017CC58;
        q->pos.z += q->vel.z * D_8017CC58;
        hit = 0;
        r[0] = r[1] = r[2] = 0.0f;
        p1 = 1.0f;
        m1 = -1.0f;
        for (j = 0; j < 3; j++) {
            d.x = q->pos.x - c->x;
            d.y = q->pos.y - c->y;
            d.z = q->pos.z - c->z;
            dot = DOT(&d, &a->ax[j]);
            if (dot < 0.0f) {
                q->pos.x -= a->ax[j].x * dot;
                q->pos.y -= a->ax[j].y * dot;
                q->pos.z -= a->ax[j].z * dot;
                hit = 1;
                r[j] = p1;
            } else if (a->ext[j] < dot) {
                dot -= a->ext[j];
                q->pos.x -= a->ax[j].x * dot;
                q->pos.y -= a->ax[j].y * dot;
                q->pos.z -= a->ax[j].z * dot;
                hit = 1;
                r[j] = m1;
            } else if (dot < 64.0f) {
                hit = 1;
                r[j] = p1;
            } else if (a->ext[j] - 64.0f < dot) {
                hit = 1;
                r[j] = m1;
            }
        }
        if (hit || func_80058940(256) < D_8017CC58 * 8) {
            q->acc.x = q->acc.y = q->acc.z = 0.0f;
            if (func_80058940(256) < 32) {
                for (j = 0; j < 3; j++) {
                    if (r[j] == 0.0f) {
                        r[j] = func_80058940(256) * 0.0078125f - 1.0f;
                    }
                    if (j == 2) {
                        r[2] *= 0.15f;
                    }
                    q->acc.x += a->ax[j].x * r[j];
                    q->acc.y += a->ax[j].y * r[j];
                    q->acc.z += a->ax[j].z * r[j];
                }
            } else {
                n = func_80058940(4);
                if (n == i) {
                    n = (i + 1) % 8;
                }
                q->acc.x = a->p[n].pos.x - q->pos.x;
                q->acc.y = a->p[n].pos.y - q->pos.y;
                q->acc.z = a->p[n].pos.z - q->pos.z;
            }
            v = &q->acc;
            func_800567DC(&v->x, &v->y, &v->z);
            dot = dot3(v, &a->ax[2]) * 0.25f;
            q->acc.x -= a->ax[2].x * dot;
            q->acc.y -= a->ax[2].y * dot;
            q->acc.z -= a->ax[2].z * dot;
            q->acc.x *= 12.0f;
            q->acc.y *= 12.0f;
            q->acc.z *= 12.0f;
        }
        dot = D_8017CC58 * 0.025f;
        q->vel.x = q->vel.x * (1.0f - dot) + q->acc.x * dot;
        q->vel.y = q->vel.y * (1.0f - dot) + q->acc.y * dot;
        q->vel.z = q->vel.z * (1.0f - dot) + q->acc.z * dot;
    }
}
