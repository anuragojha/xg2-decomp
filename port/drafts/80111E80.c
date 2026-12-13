typedef struct {
    u8 pad0[0x34];
    Vec3f vel;
    Vec3f ax;
    u8 pad4C[0x2E8];
    Vec3f dir;
}
PR;
typedef struct {
    u8 pad0[0xC];
    f32 x, y, z;
    u8 pad18[0x498];
    f32 m[16];
    Vec3f v500;
    Vec3f f50C_;
    u8 pad[0];
}
XX;
typedef struct {
    u8 pad0[0xC];
    f32 x, y, z;
    u8 pad18[0x498];
    f32 m[16];
    PR *P32 p;
    Vec3f off;
    Vec3f v500;
    Vec3f vel;
    Vec3f acc;
    Vec3f v524;
    s32 state;
    u8 pad534[4];
    s32 ang;
    u8 pad53C[0x10];
    f32 f54C;
}
WP;
extern s32 D_8017CC58;
s16 func_80079F28(PC_DECL_AS(u16, s32));
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_80111E80(WP * P32 o) {
    PR *p;
    Vec3f v;
    f32 c, s, dt, k, x, y, z;

    f32 q;
    p = o->p;
    if (o->state == 1) {
        o->off.x = p->ax.x * 128.0f - p->dir.x * 512.0f;
        o->off.y = p->ax.y * 128.0f - p->dir.y * 512.0f;
        o->off.z = p->ax.z * 128.0f - p->dir.z * 512.0f;
        c = func_80079F28(PC_NUM_AS(u16, (u16)o->ang)) * 128.0f;
        z = p->ax.z * c;
        y = p->ax.y * c;
        x = p->ax.x * c;
        {
            q = 3.0517578e-05f;
            s = o->ang * q * 512.0f;
            z *= q;
            y *= q;
            x *= q;
        }
        x += p->dir.x * s;
        y += p->dir.y * s;
        z += p->dir.z * s;
        o->x = o->off.x + x;
        o->y = o->off.y + y;
        o->z = o->off.z + z;
        o->x += o->vel.x;
        o->y += o->vel.y;
        o->z += o->vel.z;
        o->x += p->vel.x;
        o->y += p->vel.y;
        o->z += p->vel.z;
    } else if (o->state > 0) {
        if (o->state < 8) {
            if (o->state >= 6) {
                dt = D_8017CC58;
                o->x += o->acc.x * o->f54C * dt;
                o->y += o->acc.y * o->f54C * dt;
                o->z += o->acc.z * o->f54C * dt;
                o->x += o->vel.x * dt;
                o->y += o->vel.y * dt;
                o->z += o->vel.z * dt;
                v = o->v500;
                func_800576FC(o->m, &v, &o->v500);
                v = o->v524;
                func_800576FC(o->m, &v, &o->v524);
                return;
            } else {
                o->x = o->vel.x;
                o->y = o->vel.y;
                o->z = o->vel.z;
                o->x += p->vel.x;
                o->y += p->vel.y;
                o->z += p->vel.z;
            }
        } else {
            o->x = o->vel.x;
            o->y = o->vel.y;
            o->z = o->vel.z;
            o->x += p->vel.x;
            o->y += p->vel.y;
            o->z += p->vel.z;
        }
    } else {
        o->x = o->vel.x;
        o->y = o->vel.y;
        o->z = o->vel.z;
        o->x += p->vel.x;
        o->y += p->vel.y;
        o->z += p->vel.z;
    }
    o->v524 = p->dir;
}
