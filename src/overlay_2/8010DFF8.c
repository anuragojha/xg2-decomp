typedef struct {
    f32 pos[3];
    u8 padC[0x34];
    f32 ax[3];
    u8 pad4C[0x2A8];
    s32 f2F4;
    u8 pad2F8[0x268];
    s32 f560;
}
OB;
extern s32 D_80184580, D_8017C958;
void func_800FE714(OB *, f32 *, f32);
float sqrtf(float);
s32 func_8010DFF8(OB * P32 o, f32 * P32 p, f32 * P32 v, f32 * P32 out, f32 k) {
    f32 d[3];
    f32 c[3];
    f32 r, rr, dd, b, a, disc, t;
    f32 t0;
    f32 t1;
    f32 t2;
    if (D_80184580 == 2 && o->f560 > 0) {
        r = 110.0f;
    } else if (D_8017C958 != 0) {
        r = 60.0f;
    } else {
        r = 50.0f;
    }
    {
        t0 = o->ax[0] * 0.5f;
        c[0] = o->pos[0] + t0 * r;
    }
    {
        t1 = o->ax[1] * 0.5f;
        c[1] = o->pos[1] + t1 * r;
    }
    {
        t2 = o->ax[2] * 0.5f;
        c[2] = o->pos[2] + t2 * r;
    }
    d[0] = p[0] - c[0];
    d[1] = p[1] - c[1];
    d[2] = p[2] - c[2];
    dd = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    rr = r * r;
    if (dd <= rr) {
        out[0] = c[0];
        out[1] = c[1];
        out[2] = c[2];
        func_800FE714(o, d, k);
        o->f2F4 = 10;
        return 1;
    }
    a = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    b = (v[0] + v[0]) * d[0] + (v[1] + v[1]) * d[1] + (v[2] + v[2]) * d[2];
    disc = b * b - a * 4.0f * (dd - rr);
    if (disc <= 0.01f) return 0;
    disc = sqrtf(disc);
    t = (-b - disc) / (a + a);
    if (t < 0.0f || 1.0f < t) return 0;
    out[0] = d[0] + v[0] * t + c[0];
    out[1] = d[1] + v[1] * t + c[1];
    out[2] = d[2] + v[2] * t + c[2];
    func_800FE714(o, d, k);
    o->f2F4 = 10;
    return 1;
}
