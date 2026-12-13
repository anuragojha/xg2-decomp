typedef struct { s32 x, y, z; u8 padC[10]; u16 flags; u8 pad18[0x20]; } TN;
typedef struct { u8 pad[56]; TN *P32 n; } S2;
typedef struct { u8 pad[8]; S2 *P32 s; } S1;
typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct {
    Vec3f f0;
    u8 padC[4];
    Vec3f pos;
    Vec3f f1C;
    Vec3f f28;
    Vec3f f34;
    u8 pad40[0x78];
    Vec3f fB8;
    Vec3f fC4;
    Vec3f fD0;
    Vec3f fDC;
    u8 padE8[0x24];
    f32 f10C;
    u8 pad110[0x2A0];
    TP trk;
    u8 pad438[0xE0];
    Vec3f f518;
    Vec3f f524;
    Vec3f f530;
    Vec3f f53C;
    u8 pad548[0x24];
    s32 f56C;
} PR;
extern S1 *P32 D_8017CCB8;
s32 func_800F02A4(TN *, s32);
s32 func_800F246C(PR *, s32);
void func_800F0600(TP *, Vec3f *, TN *, TN *, TN *, s32, s32);
void func_800FD030(Vec3f *, Vec3f *, void *);

void func_800F24FC(PR * P32 a) {
    Vec3f v;
    Vec3f lo;
    Vec3f hi;
    u8 buf[16];
    TN *nodes;
    s32 n, n1, n2;
    f32 f, x, y, z;

    n = a->trk.f0;
    nodes = D_8017CCB8->s->n;
    if (n != -1) {
        while (!(nodes[n].flags & 2)) {
            n = func_800F02A4(nodes, n);
        }
    } else {
        n = a->trk.n[a->trk.idx];
    }
    n = func_800F246C(a, n);
    n1 = func_800F02A4(nodes, n);
    n2 = func_800F02A4(nodes, n1);
    v.x = nodes[n].x;
    v.y = nodes[n].y;
    v.z = nodes[n].z;
    a->trk.n[1] = -1;
    a->trk.n[0] = n;
    a->trk.idx = 0;
    func_800F0600(&a->trk, &v, &nodes[n], &nodes[n1], &nodes[n2], 0, 1);
    v.x = a->trk.b[0].x;
    v.y = a->trk.b[0].y;
    v.z = a->trk.b[0].z;
    f = 1.0f / sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    x = v.x * f;
    y = v.y * f;
    z = v.z * f;
    lo.x = a->trk.a[0].x - x * 140.0f;
    lo.y = a->trk.a[0].y - y * 140.0f;
    lo.z = a->trk.a[0].z - z * 140.0f;
    hi.x = a->trk.a[0].x + x * 140.0f;
    hi.y = a->trk.a[0].y + y * 140.0f;
    hi.z = a->trk.a[0].z + z * 140.0f;
    v.x = x;
    v.y = y;
    v.z = z;
    func_800FD030(&lo, &hi, buf);
    a->f1C.x = hi.x - v.x * 40.0f;
    a->f1C.y = hi.y - v.y * 40.0f;
    a->f1C.z = hi.z - v.z * 40.0f;
    a->pos.x = a->f1C.x + a->trk.c[0].x * a->f10C;
    a->pos.y = a->f1C.y + a->trk.c[0].y * a->f10C;
    a->pos.z = a->f1C.z + a->trk.c[0].z * a->f10C;
    a->fB8.x = 0;
    a->fB8.y = 0;
    a->fB8.z = 0;
    a->fC4 = a->fB8;
    a->f518 = a->pos;
    a->f524 = a->f1C;
    a->f530 = a->pos;
    a->f53C = a->f1C;
    a->f28 = a->pos;
    a->fD0 = a->fB8;
    a->f34 = a->f1C;
    a->fDC = a->fC4;
    a->f56C = 1;
    a->f0.x = a->f1C.x + (a->pos.x - a->f1C.x) * 0.5f;
    a->f0.y = a->f1C.y + (a->pos.y - a->f1C.y) * 0.5f;
    a->f0.z = a->f1C.z + (a->pos.z - a->f1C.z) * 0.5f;
}
