typedef struct { f32 x, y, z; } V3;
typedef struct { f32 life, phase; s32 timer; V3 pos, vel, a, b; } P;
typedef struct { u8 pad[0xC]; V3 pos; u8 pad1[0x24 - 0x18]; s32 f24, type; V3 f2C, dir; P p[12]; } O;
extern s32 D_80091E74, D_8017CC58;
s16 func_80058940(s32);
f32 func_80079DB8(f32);
f32 func_8007B5A8(f32);
void func_80057B74(f32 *, f32 *, f32 *);
void func_800567DC(f32 *, f32 *, f32 *);
f32 sqrtf(f32);

#define FMIN(v, hi) ((v) <= (hi) ? (v) : (hi))
#define FCLAMP(v, hi) (FMIN(v, hi) <= 0.0f ? 0.0f : FMIN(v, hi))

void func_8012D8BC(O * P32 o) {
    V3 d, c, m;
    P *p;
    s32 i, n;
    f32 h, ang, cs, s, k, e, dt;

    for (i = 0; i < 12; i++) {
        p = &o->p[i];
        if (o->type == 2 || o->type == 3) {
            if (o->f24 < D_80091E74 - 6) {
                continue;
            }
            if (p->life <= 0.0f) {
                p->a.x = o->pos.x + o->dir.x * 1024.0f + func_80058940(4096) - 2048.0f;
                p->a.z = o->pos.z + o->dir.z * 1024.0f + func_80058940(4096) - 2048.0f;
                p->b.z = o->pos.z + o->dir.z * 1024.0f + func_80058940(4096) - 2048.0f;
                p->b.x = o->pos.x + o->dir.x * 1024.0f + func_80058940(4096) - 2048.0f;
                if (o->type == 2) {
                    p->a.y = o->pos.y + o->dir.y * 1024.0f + func_80058940(3072) - 512.0f;
                    p->b.y = o->pos.y + o->dir.y * 1024.0f + func_80058940(3072) - 512.0f;
                } else {
                    p->a.y = o->pos.y + o->dir.y * 1024.0f + func_80058940(1024) - 512.0f;
                    p->b.y = o->pos.y + o->dir.y * 1024.0f + func_80058940(1024) - 512.0f;
                }
                p->pos = o->pos;
            }
            ang = p->life * 3.1415927f * 2.0f / 256.0f;
            cs = func_80079DB8(ang) * 0.5f + 0.5f;
            s = func_8007B5A8(ang);
            d.x = p->b.x - p->a.x;
            d.y = p->b.y - p->a.y;
            d.z = p->b.z - p->a.z;
            m.x = p->a.x + d.x * cs;
            m.y = p->a.y + d.y * cs;
            m.z = p->a.z + d.z * cs;
            ang = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            s = s * 0.5f;
            if (ang >= 0.001f) {
                d.x = d.x / ang;
                d.y = d.y / ang;
                d.z = d.z / ang;
            }
            func_80057B74(&d.x, &o->dir.x, &c.x);
            func_800567DC(&c.x, &c.y, &c.z);
            m.x += c.x * ang * s;
            m.y += c.y * ang * s;
            m.z += c.z * ang * s;
            p->vel = p->pos;
            ang = FCLAMP(p->life / 140.0f, 1.0f);
            if (ang < 0.5f) {
                ang = ang * ang * 2.0f;
            } else {
                e = 1.0f - ang;
                ang = 1.0f - e * e * 2.0f;
            }
            p->pos.x = o->pos.x * (1.0f - ang) + m.x * ang;
            p->pos.y = o->pos.y * (1.0f - ang) + m.y * ang;
            p->pos.z = o->pos.z * (1.0f - ang) + m.z * ang;
            p->vel.x = p->pos.x - p->vel.x;
            p->vel.y = p->pos.y - p->vel.y;
            p->vel.z = p->pos.z - p->vel.z;
            if (o->type == 2) {
                p->life += (func_8007B5A8(p->phase) * 0.5f + 0.5f) * D_8017CC58;
                p->phase += (i / 768.0f + 0.004f) * D_8017CC58;
            } else {
                p->life += (func_8007B5A8(p->phase) * 0.5f + 0.5f) * D_8017CC58;
                p->phase += (i / 256.0f + 0.01f) * D_8017CC58;
                p->pos.y += func_8007B5A8(D_80091E74 / 30.0f + i) * 128.0f;
            }
            p->timer += D_8017CC58;
            if (p->timer >= 32) {
                p->timer = (func_8007B5A8(p->phase) + 1.0f) * 12.0f - 24.0f;
            }
        } else if (p->life > 0.0f) {
            dt = D_8017CC58;
            p->pos.x += p->vel.x * dt;
            p->pos.y += p->vel.y * dt;
            p->pos.z += p->vel.z * dt;
            k = dt * 0.2f;
            p->vel.x = p->vel.x * (1.0f - k) + p->a.x * k;
            p->vel.y = p->vel.y * (1.0f - k) + p->a.y * k;
            p->vel.z = p->vel.z * (1.0f - k) + p->a.z * k;
            if (o->type == 0 && func_80058940(256) < D_8017CC58 * 16) {
                p->a.x = o->f2C.x * 12.0f + (func_80058940(256) - 128) * 0.025f;
                p->a.y = o->f2C.y * 12.0f + (func_80058940(256) - 128) * 0.025f;
                p->a.z = o->f2C.z * 12.0f + (func_80058940(256) - 128) * 0.025f;
            }
            p->life += D_8017CC58;
            if (p->life > 384.0f) {
                p->life = 0.0f;
            }
        }
    }
    if (o->f24 >= D_80091E74 - 6 && o->type != 2 && o->type != 3) {
        i = func_80058940(18);
        if (i < 12) {
            p = &o->p[i];
            if (p->life <= 0.0f) {
                p->life = 1.0f;
                p->pos.x = o->pos.x;
                p->pos.y = o->pos.y;
                p->pos.z = o->pos.z;
                switch (o->type) {
                case 0:
                    p->vel.x = o->dir.x * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->vel.y = o->dir.y * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->vel.z = o->dir.z * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->a.x = o->dir.x * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->a.y = o->dir.y * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->a.z = o->dir.z * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    break;
                case 1:
                    p->vel.x = o->dir.x * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->vel.y = o->dir.y * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->vel.z = o->dir.z * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->a.x = o->f2C.x * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->a.y = o->f2C.y * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    p->a.z = o->f2C.z * 12.0f + (func_80058940(256) - 128) * 0.025f;
                    break;
                }
            }
        }
    }
}
