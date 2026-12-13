typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad[0xA0]; f32 mtx[16]; } OBJ;
typedef struct { s32 x, y, z; s16 nx, ny, nz; u16 f12; u8 pad14[2]; s16 f16; u8 pad18[2]; u8 f1A, f1B; u8 pad1C[0x34 - 0x1C]; OBJ *P32 obj; } ND;
typedef struct { s32 x, y, z; } I3;
typedef struct { u8 pad[8]; V3 pos[2]; V3 up[2]; V3 f38[2]; V3 f50[2]; f32 f68[2]; f32 f70[2]; f32 f78, f7C; s32 f80; s16 f84[2]; } TP;
extern s32 D_8014D650;
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_800F0134(V3 *, V3 *, V3 *);
f32 sqrtf(f32);

void func_800F0600(TP * P32 o, V3 * P32 pos_A, ND * P32 n0, ND * P32 n1, I3 * P32 n2, s32 i, s32 flag) { V3 *pos = pos_A;
    V3 a, b, c, d, e, f, t, u, n, p0, p1;
    f32 rx, ry, rz, qx, qy, qz;
    f32 k, len, s, s2, base, dl, wx, wy, wz;
    f32 s_63;
    f32 s_c112;

    f32 q_106;
    if (n0->obj != 0) {
        t.x = n0->x;
        t.y = n0->y;
        t.z = n0->z;
        func_800576FC(n0->obj->mtx, &t, &p0);
    } else {
        p0.x = n0->x;
        p0.y = n0->y;
        p0.z = n0->z;
    }
    if (n1->obj != 0) {
        t.x = n1->x;
        t.y = n1->y;
        t.z = n1->z;
        func_800576FC(n1->obj->mtx, &t, &p1);
    } else {
        p1.x = n1->x;
        p1.y = n1->y;
        p1.z = n1->z;
    }
    rx = n0->nx / 4096.0f;
    ry = n0->ny / 4096.0f;
    rz = n0->nz / 4096.0f;
    u.x = p1.x - p0.x;
    u.y = p1.y - p0.y;
    u.z = p1.z - p0.z;
    t.x = rx;
    t.y = ry;
    t.z = rz;
    func_800F0134(&t, &u, &a);
    func_800F0134(&a, &t, &c);
    func_800F0134(&a, &c, &e);
    qx = n1->nx / 4096.0f;
    qy = n1->ny / 4096.0f;
    qz = n1->nz / 4096.0f;
    t.x = qx;
    t.y = qy;
    t.z = qz;
    u.x = n2->x - p1.x;
    u.y = n2->y - p1.y;
    u.z = n2->z - p1.z;
    func_800F0134(&t, &u, &b);
    func_800F0134(&b, &t, &d);
    func_800F0134(&b, &d, &f);
    t.x = pos->x - p0.x;
    t.y = pos->y - p0.y;
    t.z = pos->z - p0.z;
    s_63 = t.x * c.x + t.y * c.y + t.z * c.z;
    t.x = pos->x - p1.x;
    t.y = pos->y - p1.y;
    t.z = pos->z - p1.z;
    s2 = t.x * d.x + t.y * d.y + t.z * d.z;
    u.x = (a.x + b.x) * 0.5f;
    u.y = (a.y + b.y) * 0.5f;
    do {
        u.z = (a.z + b.z) * 0.5f;
        t.x = pos->x - p0.x;
    } while (0);
    t.y = pos->y - p0.y;
    do {
        do {
            k = -s_63 / (s2 - s_63);
        } while (0);
    } while (0);
    t.z = pos->z - p0.z;
    do {
        o->f70[i] = k;
    } while (0);
    t.x = p1.x - p0.x;
    t.y = p1.y - p0.y;
    t.z = p1.z - p0.z;
    o->pos[i].x = p0.x + t.x * k;
    o->pos[i].y = p0.y + t.y * k;
    o->pos[i].z = p0.z + t.z * k;
    u.x = e.x + (f.x - e.x) * k;
    u.y = e.y + (f.y - e.y) * k;
    u.z = e.z + (f.z - e.z) * k;
    func_800F0134(&t, &u, &n);
    t.x = pos->x - p0.x;
    t.y = pos->y - p0.y;
    t.z = pos->z - p0.z;
    o->f68[i] = t.x * n.x + t.y * n.y + t.z * n.z;
    o->up[i].x = rx + (qx - rx) * k;
    o->up[i].y = ry + (qy - ry) * k;
    o->up[i].z = rz + (qz - rz) * k;
    while (o->up[i].x == 0.0f && o->up[i].y == 0.0f && o->up[i].z == 0.0f) {
        k -= 0.01f;
        o->up[i].x = rx + (qx - rx) * k;
        o->up[i].y = ry + (qy - ry) * k;
        o->up[i].z = rz + (qz - rz) * k;
    }
    o->f7C = (n0->f1A + (n1->f1A - n0->f1A) * k) * 16.0f;
    o->f78 = (n0->f1B + (n1->f1B - n0->f1B) * k) * 16.0f;
    o->f50[i].x = a.x + (b.x - a.x) * k;
    o->f50[i].y = a.y + (b.y - a.y) * k;
    o->f50[i].z = a.z + (b.z - a.z) * k;
    o->f38[i].x = c.x + (d.x - c.x) * k;
    o->f38[i].y = c.y + (d.y - c.y) * k;
    o->f38[i].z = c.z + (d.z - c.z) * k;
    {
        q_106 = 1.0f / sqrtf(o->f38[i].x * o->f38[i].x + o->f38[i].y * o->f38[i].y + o->f38[i].z * o->f38[i].z);
        o->f38[i].x *= q_106;
        o->f38[i].y *= q_106;
        o->f38[i].z *= q_106;
    }
    s = 1.0f / sqrtf(o->f50[i].x * o->f50[i].x + o->f50[i].y * o->f50[i].y + o->f50[i].z * o->f50[i].z);
    o->f50[i].x *= s;
    o->f50[i].y *= s;
    s_c112 = s;
    o->f50[i].z *= s_c112;
    if (flag != 0) {
        s2 = n0->f12;
        if (n1->f12 == 0) {
            dl = 65535.0f - s2;
        } else {
            dl = n1->f12 - s2;
        }
        o->f80 = (s32)(s2 + dl * k) | (o->f80 & 0xFFFF0000);
    }
    o->f84[i] = (n0->f16 & 0xF800) >> 11;
    if (D_8014D650 == 0) {
        switch (((u16)n0->f16 >> 5) & 3) {
        case 0:
            break;
        case 1:
            len = sqrtf(o->up[i].x * o->up[i].x + o->up[i].y * o->up[i].y + o->up[i].z * o->up[i].z);
            if (len != 0.0f) {
                t.x = pos->x - o->pos[i].x;
                t.y = pos->y - o->pos[i].y;
                t.z = pos->z - o->pos[i].z;
                if (t.x != 0.0f || t.y != 0.0f || t.z != 0.0f) {
                    s_c112 = 1.0f / sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
                    t.x *= s_c112;
                    t.y *= s_c112;
                    t.z *= s_c112;
                    wx = t.x * len;
                    wy = t.y * len;
                    wz = t.z * len;
                    if (wx != 0.0f || wy != 0.0f || wz != 0.0f) {
                        o->up[i].x = wx;
                        o->up[i].y = wy;
                        o->up[i].z = wz;
                    }
                }
            }
            break;
        case 2:
            len = sqrtf(o->up[i].x * o->up[i].x + o->up[i].y * o->up[i].y + o->up[i].z * o->up[i].z);
            if (len != 0.0f) {
                t.x = o->pos[i].x - pos->x;
                t.y = o->pos[i].y - pos->y;
                t.z = o->pos[i].z - pos->z;
                if (t.x != 0.0f || t.y != 0.0f || t.z != 0.0f) {
                    s_c112 = 1.0f / sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
                    t.x *= s_c112;
                    t.y *= s_c112;
                    t.z *= s_c112;
                    wx = t.x * len;
                    wy = t.y * len;
                    wz = t.z * len;
                    if (wx != 0.0f || wy != 0.0f || wz != 0.0f) {
                        o->up[i].x = wx;
                        o->up[i].y = wy;
                        o->up[i].z = wz;
                    }
                }
            }
            break;
        }
    }
}
