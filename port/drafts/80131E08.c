typedef struct { f32 x, y, z; } V3;
typedef struct {
    V3 a0, a1, a2, a3;
    V3 posA, posB;
    u8 pad48[0x60 - 0x48];
    V3 up;
    u8 pad6C[0x80 - 0x6C];
    V3 c0, c1, b0, b1;
    V3 velA, velB;
} SU;
extern s32 D_8017CC58;
void func_80057B74(V3 *, V3 *, V3 *);
void func_80056788(f32 *, f32 *, f32 *);

void func_80131E08(SU * P32 o, f32 k) {
    V3 t, u, n, e, f, d, mB, mA, pB, pA, cB, cA;
    f32 hiA, hiB, s, r, v, w, kk, c20, c07, c120, c05, c8;
    f32 hiB_c34;

    cB.x = (o->b0.x + o->b1.x) * 0.5f;
    cB.y = (o->b0.y + o->b1.y) * 0.5f;
    do {
        cB.z = (o->b0.z + o->b1.z) * 0.5f;
        pB = cB;
    } while (0);
    cA.x = (o->c1.x + o->c0.x) * 0.5f;
    cA.y = (o->c1.y + o->c0.y) * 0.5f;
    cA.z = (o->c1.z + o->c0.z) * 0.5f;
    pA = cA;
    mB.x = (o->a1.x + o->a3.x) * 0.5f;
    mB.y = (o->a1.y + o->a3.y) * 0.5f;
    mB.z = (o->a1.z + o->a3.z) * 0.5f;
    mA.x = (o->a0.x + o->a2.x) * 0.5f;
    mA.y = (o->a0.y + o->a2.y) * 0.5f;
    kk = k * 5.0f;
    mA.z = (o->a0.z + o->a2.z) * 0.5f;
    hiA = kk + 15.0f;
    hiB = 15.0f - kk;
    hiB_c34 = hiB;
    d.x = mA.x - mB.x;
    d.y = mA.y - mB.y;
    d.z = mA.z - mB.z;
    func_80057B74(&o->up, &d, &e);
    func_80057B74(&d, &e, &f);
    func_80056788(&d.x, &d.y, &d.z);
    func_80056788(&f.x, &f.y, &f.z);
    func_80056788(&e.x, &e.y, &e.z);
    n.x = f.x;
    n.y = f.y;
    n.z = f.z;
    func_80056788(&n.x, &n.y, &n.z);

    o->posB.x += o->velB.x;
    o->posB.y += o->velB.y;
    o->posB.z += o->velB.z;
    t.x = o->posB.x - mB.x;
    t.y = o->posB.y - mB.y;
    t.z = o->posB.z - mB.z;
    kk = n.x * t.x + n.y * t.y + n.z * t.z;
    c20 = 20.0f;
    c07 = 0.7f;
    if (kk > hiB_c34 + c20) {
        kk = hiB_c34 + c20;
    }
    if (kk < hiB_c34 + -20.0f) {
        f32 r_b;
        r_b = kk - (hiB_c34 + -20.0f);
        o->velB.x -= n.x * r_b;
        o->velB.y -= n.y * r_b;
        o->velB.z -= n.z * r_b;
        kk = hiB_c34 + -20.0f;
    }
    t.y = (mB.y + n.y * kk - o->posB.y) / D_8017CC58;
    t.z = (mB.z + n.z * kk - o->posB.z) / D_8017CC58;
    t.x = (mB.x + n.x * kk - o->posB.x) / D_8017CC58;
    o->posB.x = mB.x + n.x * kk;
    o->posB.y = mB.y + n.y * kk;
    o->posB.z = mB.z + n.z * kk;
    u.x = mB.x - o->posB.x;
    do {
        u.y = mB.y - o->posB.y;
        u.z = mB.z - o->posB.z;
    } while (0);
    t.x = (o->velB.x - pB.x) * c20;
    t.y = (o->velB.y - pB.y) * c20;
    t.z = (o->velB.z - pB.z) * c20;
    v = t.x * n.x + t.y * n.y + t.z * n.z;
    t.x -= n.x * v;
    t.y -= n.y * v;
    t.z -= n.z * v;
    c120 = 1.0f / 120.0f;
    o->velB.x -= t.x * c120;
    do {
        o->velB.y -= t.y * c120;
        o->velB.z -= t.z * c120;
    } while (0);
    hiB = 0.05f;
    pB.x += t.x * hiB;
    pB.y += t.y * hiB;
    pB.z += t.z * hiB;
    do {
        w = (u.x * n.x + u.y * n.y + u.z * n.z + hiB_c34) * c07;
    } while (0);
    c8 = 8.0f;
    u.y = n.y * w * c8 - n.y * v * c07;
    u.z = n.z * w * c8 - n.z * v * c07;
    do {
        u.x = n.x * w * c8 - n.x * v * c07;
        o->velB.x += u.x * c120;
    } while (0);
    o->velB.y += u.y * c120;
    o->velB.z += u.z * c120;
    pB.x -= u.x * hiB;
    pB.y -= u.y * hiB;
    pB.z -= u.z * hiB;

    n.x = f.x;
    n.y = f.y;
    n.z = f.z;
    func_80056788(&n.x, &n.y, &n.z);
    o->posA.x += o->velA.x;
    o->posA.y += o->velA.y;
    o->posA.z += o->velA.z;
    t.x = o->posA.x - mA.x;
    t.y = o->posA.y - mA.y;
    t.z = o->posA.z - mA.z;
    kk = n.x * t.x + n.y * t.y + n.z * t.z;
    if (kk > hiA + 40.0f) {
        kk = hiA + 40.0f;
    }
    if (kk < hiA + -40.0f) {
        f32 r_b;
        r_b = kk - (hiA + -40.0f);
        o->velA.x -= n.x * r_b;
        o->velA.y -= n.y * r_b;
        o->velA.z -= n.z * r_b;
        kk = hiA + -40.0f;
    }
    t.y = (mA.y + n.y * kk - o->posA.y) / D_8017CC58;
    t.z = (mA.z + n.z * kk - o->posA.z) / D_8017CC58;
    t.x = (mA.x + n.x * kk - o->posA.x) / D_8017CC58;
    do {
        o->posA.x = mA.x + n.x * kk;
        do {
            o->posA.y = mA.y + n.y * kk;
            o->posA.z = mA.z + n.z * kk;
        } while (0);
        u.x = mA.x - o->posA.x;
        u.y = mA.y - o->posA.y;
        do {
            u.z = mA.z - o->posA.z;
            t.x = (o->velA.x - pA.x) * c20;
            t.y = (o->velA.y - pA.y) * c20;
            t.z = (o->velA.z - pA.z) * c20;
            v = t.x * n.x + t.y * n.y + t.z * n.z;
            t.x -= n.x * v;
            t.y -= n.y * v;
            t.z -= n.z * v;
            o->velA.x -= t.x * c120;
            o->velA.y -= t.y * c120;
            o->velA.z -= t.z * c120;
            pA.x += t.x * hiB;
            pA.y += t.y * hiB;
            pA.z += t.z * hiB;
            w = (u.x * n.x + u.y * n.y + u.z * n.z + hiA) * c07;
            u.z = n.z * w * c8 - n.z * v * c07;
            u.y = n.y * w * c8 - n.y * v * c07;
            u.x = n.x * w * c8 - n.x * v * c07;
            o->velA.x += u.x * c120;
            o->velA.y += u.y * c120;
            o->velA.z += u.z * c120;
            pA.x -= u.x * hiB;
            pA.y -= u.y * hiB;
            pA.z -= u.z * hiB;

            o->b0.x += pB.x - cB.x;
            o->b0.y += pB.y - cB.y;
            o->b0.z += pB.z - cB.z;
            o->b1.x += pB.x - cB.x;
            o->b1.y += pB.y - cB.y;
            o->b1.z += pB.z - cB.z;
            o->c0.x += pA.x - cA.x;
            o->c0.y += pA.y - cA.y;
            o->c0.z += pA.z - cA.z;
            o->c1.x += pA.x - cA.x;
            o->c1.y += pA.y - cA.y;
            o->c1.z += pA.z - cA.z;
        } while (0);
    } while (0);
}
