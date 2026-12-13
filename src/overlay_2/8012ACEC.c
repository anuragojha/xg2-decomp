typedef struct { f32 x, y, z; } V3;
typedef struct { s16 x, y, z; } S3;
typedef struct RC {
    V3 pos; u8 padC[0x1C - 0xC]; V3 f1C; u8 pad28[0x34 - 0x28]; V3 f34; V3 f40; u8 pad4C[0xB8 - 0x4C];
    f32 fB8[6]; u8 padD0[0x100 - 0xD0]; V3 f100; u8 pad10C[0x2DC - 0x10C]; f32 f2DC; u8 pad2E0[0x2F4 - 0x2E0];
    s32 f2F4; u8 pad2F8[0x30C - 0x2F8]; f32 f30C; u8 pad310[0x334 - 0x310]; V3 f334; V3 f340; u8 pad34C[0x668 - 0x34C];
} RC;
typedef struct { u8 pad0[0x298]; V3 pos; } OB;
typedef struct {
    RC *P32 f0; u8 pad4[4]; f32 f8, fC, f10, f14, f18, f1C; V3 f20; V3 f2C; V3 f38[16]; S3 fF8[3][16];
    s32 f218; s32 f21C; s32 f220; u8 pad224[0x230 - 0x224]; s32 f230; s32 f234; u8 pad238[0x240 - 0x238]; s32 f240;
} WP;
extern s32 D_8017CC58, D_80091968, D_80168EAC;
extern RC D_80170880[];
void func_80057B74(V3 *, V3 *, V3 *);
void func_80056788(f32 *, f32 *, f32 *);
s16 func_8007B768(PC_DECL_AS(u16, s32));
s16 func_80079F28(PC_DECL_AS(u16, s32));
s32 func_80058940(s32);
void func_800FE714(RC *, V3 *, f32);
void func_800FFAFC(OB *);
f32 sqrtf(f32);

void func_8012ACEC(OB * P32 o) {
    f32 unused[16];
    V3 t;
    V3 pad;
    V3 side;
    V3 dv;
    f32 dist[16];
    WP *w;
    RC *r;
    RC *p;
    s32 i, j, k, best, n;
    u32 a;
    f32 s, c, d, m, f;

    w = (WP *)o;
    r = w->f0;
    func_80057B74(&r->f100, &r->f340, &side);
    o->pos = r->f1C;
    w->f20 = r->f34;
    w->f2C = r->f34;
    w->f20.x += w->f8 * r->f100.x;
    w->f20.y += w->f8 * r->f100.y;
    w->f20.z += w->f8 * r->f100.z;
    w->f20.x += w->fC * side.x;
    w->f20.y += w->fC * side.y;
    w->f20.z += w->fC * side.z;
    w->f20.x -= w->f10 * r->f340.x;
    w->f20.y -= w->f10 * r->f340.y;
    w->f20.z -= w->f10 * r->f340.z;
    w->f2C.x += w->f14 * r->f100.x;
    w->f2C.y += w->f14 * r->f100.y;
    w->f2C.z += w->f14 * r->f100.z;
    w->f2C.x += w->f18 * side.x;
    w->f2C.y += w->f18 * side.y;
    w->f2C.z += w->f18 * side.z;
    w->f2C.x -= w->f1C * r->f340.x;
    w->f2C.y -= w->f1C * r->f340.y;
    w->f2C.z -= w->f1C * r->f340.z;
    if (r->f2DC < 0.1f) {
        r->f2DC = 0.1f;
    }
    if (w->f240 > 0) {
        w->f240 -= D_8017CC58;
    } else {
        D_80168EAC = 1;
    }
    for (i = 0; i < D_8017CC58; i++) {
        w->f220 ^= 1;
        if (w->f220 != 0) {
            if (++w->f234 >= w->f230) {
                w->f234 = 0;
            }
            k = w->f234;
            w->f38[k].x = 0;
            w->f38[k].y = 0;
            w->f38[k].z = 0;
            dv = r->f334;
            dv.x *= 70.0f;
            dv.y *= 70.0f;
            dv.z *= 70.0f;
            a = w->f218;
            for (j = 0; j < 3; j++) {
                s = func_8007B768(PC_NUM_AS(u16, a));
                c = func_80079F28(PC_NUM_AS(u16, a));
                t.x = (r->f100.x * c + r->f40.x * s) * 3.0517578e-05f;
                t.y = (r->f100.y * c + r->f40.y * s) * 3.0517578e-05f;
                t.z = (r->f100.z * c + r->f40.z * s) * 3.0517578e-05f;
                func_80056788(&t.x, &t.y, &t.z);
                w->fF8[j][k].x = t.x * 4096.0f;
                w->fF8[j][k].y = t.y * 4096.0f;
                w->fF8[j][k].z = t.z * 4096.0f;
                a += 21845;
                a &= 0xFFFF;
            }
            w->f218 += w->f21C;
            if (func_80058940(2) & 1) {
                w->f21C = -w->f21C;
            }
            w->f218 = (u16)w->f218;
        }
        k = w->f234;
        for (j = 0; j < 16; j++) {
            if (j != k && w->f240 >= 16 && w->f220 != 0) {
                w->f38[j].x -= dv.x;
                w->f38[j].y -= dv.y;
                w->f38[j].z -= dv.z;
            }
            t.x = w->f38[j].x;
            t.y = w->f38[j].y;
            t.z = w->f38[j].z;
            dist[j] = sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
        }
    }
    for (j = 0; j < D_80091968; j++) {
        p = &D_80170880[j];
        if (p == r) {
            continue;
        }
        t.x = p->pos.x - o->pos.x;
        t.y = p->pos.y - o->pos.y;
        t.z = p->pos.z - o->pos.z;
        d = sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
        best = -1;
        m = 99999.0f;
        for (n = 0; n < 16; n++) {
            if (d < dist[n] && dist[n] < m) {
                best = n;
                m = dist[n];
            }
        }
        if (best == -1) {
            continue;
        }
        t.x = p->pos.x - (w->f38[best].x + o->pos.x);
        t.y = p->pos.y - (w->f38[best].y + o->pos.y);
        t.z = p->pos.z - (w->f38[best].z + o->pos.z);
        if (sqrtf(t.x * t.x + t.y * t.y + t.z * t.z) < 50.0f) {
            func_800FE714(p, &t, 0.8333334f);
            f = p->f30C * 0.0099f;
            p->fB8[0] *= f;
            p->fB8[1] *= f;
            p->fB8[2] *= f;
            p->fB8[3] *= f;
            p->fB8[4] *= f;
            p->fB8[5] *= f;
            p->f2F4 = 10;
        }
    }
    func_800FFAFC(o);
}
