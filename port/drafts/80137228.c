typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[0x560]; s32 f560; } CI;
typedef struct { V3 a; V3 b; V3 c; u8 pad24[0xD0 - 0x24]; CI *P32 fD0; u8 padD4[0x1DC - 0xD4]; s32 f1DC; } CO;
extern V3 D_8016B730[], D_8016B760[], D_8016B790[];
extern s32 D_8016B7C0[];
extern s32 D_80091E74;
extern V3 D_8016B6F0, D_8016B700, D_8016B710, D_8016B720;
void func_80097F10(CO *, s32);
void func_80056788(f32 *x, f32 *y, f32 *z);

void func_80137228(CO * P32 o) {
    V3 u;
    V3 d;
    V3 pc;
    V3 e;
    V3 h;
    V3 g;
    V3 n1;
    V3 n2;
    V3 n3;
    V3 m;
    s32 idx;
    f32 t, t0, s, w, dot, kx, ky, kz;
    f32 kx_79;

    f32 q_55;
    f32 q_124;
    f32 q_132;
    idx = o->fD0->f560;
    t = D_80091E74 * 0.0020833334f;
    t0 = t;
    o->a.x = D_8016B730[idx].x;
    o->a.y = D_8016B730[idx].y;
    o->a.z = D_8016B730[idx].z;
    o->b.x = D_8016B760[idx].x;
    o->b.y = D_8016B760[idx].y;
    o->b.z = D_8016B760[idx].z;
    o->c.x = D_8016B790[idx].x;
    o->c.y = D_8016B790[idx].y;
    o->c.z = D_8016B790[idx].z;
    if (1.0f < t) {
        o->f1DC = D_8016B7C0[idx];
        return;
    }
    o->f1DC = D_8016B7C0[idx];
    func_80097F10(o, 0);
    D_8016B730[idx].x = o->a.x;
    D_8016B730[idx].y = o->a.y;
    D_8016B730[idx].z = o->a.z;
    D_8016B760[idx].x = o->b.x;
    D_8016B760[idx].y = o->b.y;
    D_8016B760[idx].z = o->b.z;
    D_8016B790[idx].x = o->c.x;
    D_8016B790[idx].y = o->c.y;
    D_8016B790[idx].z = o->c.z;
    o->f1DC = 3;
    if (t < 0.5f) {
        t = t * t * t * 4.0f;
    } else {
        {
            q_55 = 1.0f - t;
            t = 1.0f - q_55 * q_55 * q_55 * 4.0f;
        }
    }
    u.x = D_8016B6F0.x - D_8016B700.x * 256.0f + D_8016B720.x * 24.0f;
    u.y = D_8016B6F0.y - D_8016B700.y * 256.0f + D_8016B720.y * 24.0f;
    u.z = D_8016B6F0.z - D_8016B700.z * 256.0f + D_8016B720.z * 24.0f;
    d.x = D_8016B720.x * 0.2f - D_8016B700.x;
    d.y = D_8016B720.y * 0.2f - D_8016B700.y;
    d.z = D_8016B720.z * 0.2f - D_8016B700.z;
    pc.x = D_8016B720.x;
    pc.y = D_8016B720.y;
    pc.z = D_8016B720.z;
    func_80056788(&d.x, &d.y, &d.z);
    d.x = u.x + d.x * 256.0f;
    d.y = u.y + d.y * 256.0f;
    d.z = u.z + d.z * 256.0f;
    e = D_8016B730[idx];
    g = D_8016B790[idx];
    h.x = D_8016B760[idx].x - e.x;
    h.y = D_8016B760[idx].y - e.y;
    h.z = D_8016B760[idx].z - e.z;
    func_80056788(&h.x, &h.y, &h.z);
    kx_79 = h.x * 256.0f;
    ky = h.y * 256.0f;
    kz = h.z * 256.0f;
    m.x = e.x - u.x;
    m.y = e.y - u.y;
    m.z = e.z - u.z;
    dot = m.x * D_8016B700.x + m.y * D_8016B700.y + m.z * D_8016B700.z;
    n1.x = D_8016B700.x * dot;
    n1.y = D_8016B700.y * dot;
    n1.z = D_8016B700.z * dot;
    dot = m.x * D_8016B710.x + m.y * D_8016B710.y + m.z * D_8016B710.z;
    n2.x = D_8016B710.x * dot;
    n2.y = D_8016B710.y * dot;
    n2.z = D_8016B710.z * dot;
    dot = m.x * D_8016B720.x + m.y * D_8016B720.y + m.z * D_8016B720.z;
    n3.x = D_8016B720.x * dot;
    n3.y = D_8016B720.y * dot;
    n3.z = D_8016B720.z * dot;
    h.x = e.x + kx_79;
    h.y = e.y + ky;
    h.z = e.z + kz;
    s = 1.0f - (1.0f - t) * (1.0f - t);
    dot = s * 0.5f + t * 0.5f;
    o->a.x = u.x;
    o->a.y = u.y;
    o->a.z = u.z;
    o->a.x += n1.x * dot;
    o->a.y += n1.y * dot;
    w = t * t * t * t * t;
    do {
        o->a.x += n2.x * w;
    } while (0);
    o->a.z += n1.z * dot;
    o->a.y += n2.y * w;
    o->a.z += n2.z * w;
    dot = s;
    o->a.x += n3.x * dot;
    o->a.y += n3.y * dot;
    o->a.z += n3.z * dot;
    if (0.5f < t0) {
        dot = 1.0f - (t0 - 0.5f) * 2;
    } else {
        dot = t0 + t0;
    }
    if (dot < 0.5f) {
        dot = dot * dot * dot * 4.0f;
    } else {
        {
            q_124 = 1.0f - dot;
            dot = 1.0f - q_124 * q_124 * q_124 * 4.0f;
        }
    }
    o->a.x += D_8016B720.x * dot * 64.0f;
    o->a.y += D_8016B720.y * dot * 64.0f;
    o->a.z += D_8016B720.z * dot * 64.0f;
    {
        q_132 = 1.0f - t;
        dot = 1.0f - q_132 * q_132 * q_132;
        o->b.x = d.x * (1.0f - dot) + h.x * dot;
        o->b.y = d.y * (1.0f - dot) + h.y * dot;
        o->b.z = d.z * (1.0f - dot) + h.z * dot;
        dot = t;
        o->c.x = pc.x * q_132 + g.x * dot;
        o->c.y = pc.y * q_132 + g.y * dot;
        o->c.z = pc.z * q_132 + g.z * dot;
    }
}
