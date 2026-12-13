typedef struct { f32 x, y, z; } V3;
typedef struct {
    u8 pad0[0x10];
    V3 f10, f1C, f28, f34, f40;
    u8 pad4C[0xB8 - 0x4C];
    V3 fB8, fC4, fD0, fDC;
    u8 padE8[0x118 - 0xE8];
    V3 f118;
    u8 pad124[0x150 - 0x124];
    V3 f150;
    u8 pad15C[0x298 - 0x15C];
    V3 f298;
    u8 pad2A4[0x5FC - 0x2A4];
    V3 f5FC, f608;
} O;
void func_80131008(V3 *, V3 *, V3 *);
void func_80056788(f32 *, f32 *, f32 *);
f32 sqrtf(f32);

void func_801310A8(O * P32 o) {
    V3 unused0;
    V3 rel;
    V3 axn;
    V3 unused;
    V3 cr;
    V3 ax;
    V3 dp;
    f32 L;
    f32 nx, ny, nz, d, c, kd, ks, kf;

    L = sqrtf(o->f298.x * o->f298.x + o->f298.y * o->f298.y + o->f298.z * o->f298.z);
    dp.x = o->f10.x - o->f1C.x;
    dp.y = o->f10.y - o->f1C.y;
    dp.z = o->f10.z - o->f1C.z;
    ax = o->f40;
    func_80131008(&ax, &dp, &cr);
    func_80131008(&cr, &ax, &dp);
    axn.x = ax.x;
    axn.y = ax.y;
    axn.z = ax.z;
    func_80056788(&axn.x, &axn.y, &axn.z);

    nx = o->f118.x;
    ny = o->f118.y;
    nz = o->f118.z;
    o->f34.x += o->fDC.x;
    o->f34.y += o->fDC.y;
    o->f34.z += o->fDC.z;
    d = sqrtf(nx * nx + ny * ny + nz * nz);
    if (d > 0.0f) {
        nx /= d;
        ny /= d;
        nz /= d;
        d = o->fDC.x * nx + o->fDC.y * ny + o->fDC.z * nz;
        nx *= d;
        ny *= d;
        nz *= d;
        d = axn.x * nx + axn.y * ny + axn.z * nz;
        o->fDC.x -= nx - axn.x * d;
        o->fDC.y -= ny - axn.y * d;
        o->fDC.z -= nz - axn.z * d;
    }
    nx = o->f118.x;
    ny = o->f118.y;
    nz = o->f118.z;
    c = axn.x * nx + axn.y * ny + axn.z * nz;
    if (c != 0.0f) {
        c /= sqrtf(nx * nx + ny * ny + nz * nz);
    }
    nx = o->f34.x - o->f1C.x;
    ny = o->f34.y - o->f1C.y;
    nz = o->f34.z - o->f1C.z;
    d = axn.x * nx + axn.y * ny + axn.z * nz;
    nx -= (o->f608.x - axn.x) * d;
    ny -= (o->f608.y - axn.y) * d;
    nz -= (o->f608.z - axn.z) * d;
    d = axn.x * nx + axn.y * ny + axn.z * nz;
    if (d > 35.0f) {
        d = 35.0f;
    }
    if (d < -5.0f) {
        d = c * (d - -5.0f);
        o->fDC.x -= axn.x * d;
        o->fDC.y -= axn.y * d;
        o->fDC.z -= axn.z * d;
        d = -5.0f;
    }
 { f32 a0 = o->fDC.x, a1 = o->fDC.y, a2 = o->fDC.z, b0 = o->fC4.x, b1 = o->fC4.y, b2 = o->fC4.z; o->fDC.x = a0; o->fDC.y = a1; o->fDC.z = a2; o->fC4.x = b0; o->fC4.y = b1; o->fC4.z = b2; }
    o->f34.x = o->f1C.x + axn.x * d;
    o->f34.y = o->f1C.y + axn.y * d;
    o->f34.z = o->f1C.z + axn.z * d;
    o->f608 = axn;
    rel.x = o->f1C.x - o->f34.x;
    rel.y = o->f1C.y - o->f34.y;
    rel.z = o->f1C.z - o->f34.z;
    nx = (o->fDC.x - o->fC4.x) * 20.0f;
    ny = (o->fDC.y - o->fC4.y) * 20.0f;
    nz = (o->fDC.z - o->fC4.z) * 20.0f;
    d = axn.x * nx + axn.y * ny + axn.z * nz;
    nx -= axn.x * d;
    ny -= axn.y * d;
    nz -= axn.z * d;
    kd = 1.0f / 120.0f;
    ks = 0.05f;
    o->fDC.x -= nx * kd;
    o->fDC.y -= ny * kd;
    o->fDC.z -= nz * kd;
    o->fC4.x += nx * ks;
    o->fC4.y += ny * ks;
    o->fC4.z += nz * ks;
    c = rel.x * axn.x + rel.y * axn.y + rel.z * axn.z;
    c += 15.0f;
    c *= L;
    kf = 0.7f;
    nx = axn.x * c * 8.0f - axn.x * d * kf;
    ny = axn.y * c * 8.0f - axn.y * d * kf;
    nz = axn.z * c * 8.0f - axn.z * d * kf;
    o->fDC.x += nx * kd;
    o->fDC.y += ny * kd;
    o->fDC.z += nz * kd;
    o->fC4.x -= nx * ks;
    o->fC4.y -= ny * ks;
    o->fC4.z -= nz * ks;

    axn.x = ax.x;
    axn.y = ax.y;
    axn.z = ax.z;
    func_80056788(&axn.x, &axn.y, &axn.z);

    nx = o->f150.x;
    ny = o->f150.y;
    nz = o->f150.z;
    o->f28.x += o->fD0.x;
    o->f28.y += o->fD0.y;
    o->f28.z += o->fD0.z;
    d = sqrtf(nx * nx + ny * ny + nz * nz);
    if (d > 0.0f) {
        nx /= d;
        ny /= d;
        nz /= d;
        d = o->fD0.x * nx + o->fD0.y * ny + o->fD0.z * nz;
        nx *= d;
        ny *= d;
        nz *= d;
        d = axn.x * nx + axn.y * ny + axn.z * nz;
        o->fD0.x -= nx - axn.x * d;
        o->fD0.y -= ny - axn.y * d;
        o->fD0.z -= nz - axn.z * d;
    }
    nx = o->f150.x;
    ny = o->f150.y;
    nz = o->f150.z;
    c = axn.x * nx + axn.y * ny + axn.z * nz;
    if (c != 0.0f) {
        c /= sqrtf(nx * nx + ny * ny + nz * nz);
    }
    nx = o->f28.x - o->f10.x;
    ny = o->f28.y - o->f10.y;
    nz = o->f28.z - o->f10.z;
    d = axn.x * nx + axn.y * ny + axn.z * nz;
    nx -= (o->f5FC.x - axn.x) * d;
    ny -= (o->f5FC.y - axn.y) * d;
    nz -= (o->f5FC.z - axn.z) * d;
    d = axn.x * nx + axn.y * ny + axn.z * nz;
    if (d > 55.0f) {
        d = 55.0f;
    }
    if (d < -25.0f) {
        d = c * (d - -25.0f);
        o->fD0.x -= axn.x * d;
        o->fD0.y -= axn.y * d;
        o->fD0.z -= axn.z * d;
        d = -25.0f;
    }
 { f32 a0 = o->fD0.x, a1 = o->fD0.y, a2 = o->fD0.z, b0 = o->fB8.x, b1 = o->fB8.y, b2 = o->fB8.z; o->fD0.x = a0; o->fD0.y = a1; o->fD0.z = a2; o->fB8.x = b0; o->fB8.y = b1; o->fB8.z = b2; }
    o->f28.x = o->f10.x + axn.x * d;
    o->f28.y = o->f10.y + axn.y * d;
    o->f28.z = o->f10.z + axn.z * d;
    o->f5FC = axn;
    rel.x = o->f10.x - o->f28.x;
    rel.y = o->f10.y - o->f28.y;
    rel.z = o->f10.z - o->f28.z;
    nx = (o->fD0.x - o->fB8.x) * 20.0f;
    ny = (o->fD0.y - o->fB8.y) * 20.0f;
    nz = (o->fD0.z - o->fB8.z) * 20.0f;
    d = axn.x * nx + axn.y * ny + axn.z * nz;
    nx -= axn.x * d;
    ny -= axn.y * d;
    nz -= axn.z * d;
    o->fD0.x -= nx * kd;
    o->fD0.y -= ny * kd;
    o->fD0.z -= nz * kd;
    o->fB8.x += nx * ks;
    o->fB8.y += ny * ks;
    o->fB8.z += nz * ks;
    c = rel.x * axn.x + rel.y * axn.y + rel.z * axn.z;
    c += 15.0f;
    c *= L;
    nx = axn.x * c * 8.0f - axn.x * d * kf;
    ny = axn.y * c * 8.0f - axn.y * d * kf;
    nz = axn.z * c * 8.0f - axn.z * d * kf;
    o->fD0.x += nx * kd;
    o->fD0.y += ny * kd;
    o->fD0.z += nz * kd;
    o->fB8.x -= nx * ks;
    o->fB8.y -= ny * ks;
    o->fB8.z -= nz * ks;
}
