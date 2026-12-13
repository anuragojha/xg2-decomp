typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct { u8 pad[84]; Vec3f f54; Vec3f f60; } MD;
typedef struct {
    u8 pad[12];
    MD *P32 m;
    u8 pad10[12];
    Vec3f f1C;
    u8 pad28[24];
    Vec3f up;
    u8 pad4C[180];
    Vec3f f100;
    u8 pad10C[564];
    Vec3f fw;
    u8 pad34C[100];
    TP trk;
    u8 pad438[336];
    s32 f588;
} PL;
typedef struct { Vec3f p; s16 f14; u8 a, b, c, d, e, f; } TR;
typedef struct OB {
    PL *P32 f0;
    struct OB *P32 f4;
    TR pt[30];
    Vec3f f260;
    Vec3f f26C;
    s32 f278, f27C, f280;
    u8 pad284[8];
    s32 f28C, f290;
    u8 pad294[4];
    Vec3f pos;
    u8 pad2A4[4];
    u16 f2A8;
    u8 pad2AA[6];
    void *P32 fn688;
    void *P32 fn692;
    u8 pad2B8[8];
    f32 f2C0;
} OB;
OB *P32 func_800FF954(s32);
OB *P32 func_800FF9B0(s32);
void func_8014548C();
void func_80145DD0();
void func_8009B718(PL *, OB *, TP *);
void func_80056788(f32 *, f32 *, f32 *);

OB *P32 func_80144DA0(PL * P32 r, OB * P32 src, s32 type) {
    Vec3f pos;
    Vec3f up;
    Vec3f fw;
    Vec3f rt;
    TP *tp;
    OB *o;
    OB *p;
    s32 i;

    if (r != 0) {
        tp = &r->trk;
        rt = r->f100;
        fw = r->fw;
        up = r->up;
        pos = r->f1C;
        o = func_800FF954(22);
    } else {
        pos = src->pos;
        tp = (TP *)((u8 *)src + 52);
        o = func_800FF9B0(22);
    }
    if (o == 0) {
        return 0;
    }
    o->fn688 = func_8014548C;
    o->fn692 = func_80145DD0;
    o->f2A8 |= 1;
    o->pos = pos;
    o->f2C0 = 1024.0f;
    p = o;
    switch (type) {
    case 0:
        p->f260 = r->m->f54;
        p->f28C = 1;
        p->f260.z += 25.0f;
        p->f0 = r;
        p->f4 = 0;
        if (r->f588 != 4) {
            func_8009B718(r, p, tp);
        }
        break;
    case 1:
        p->f260 = r->m->f60;
        p->f28C = -1;
        p->f260.z += 25.0f;
        p->f0 = r;
        p->f4 = 0;
        break;
    case 2:
        p->f260.x = 0.0f;
        p->f260.y = 0.0f;
        p->f260.z = 0.0f;
        p->f28C = 1;
        p->f0 = 0;
        p->f4 = src;
        break;
    }
    p->f278 = 600;
    if (r != 0 && r->f588 == 4) {
        p->f278 = 1000;
        p->f260.z = -100.0f;
    }
    p->f27C = 2;
    for (i = 0; i < 30; i++) {
        p->pt[i].p.x = 0.0f;
        p->pt[i].p.y = 0.0f;
        p->pt[i].p.z = 0.0f;
        p->pt[i].f14 = 0;
        p->pt[i].a = 0;
        p->pt[i].b = 1;
        p->pt[i].c = 0;
        p->pt[i].d = 1;
        p->pt[i].e = 0;
        p->pt[i].f = 0;
    }
    p->f280 = 0;
    if (r != 0) {
        pos.x += p->f260.x * rt.x;
        pos.y += p->f260.x * rt.y;
        pos.z += p->f260.x * rt.z;
        pos.x += p->f260.y * up.x;
        pos.y += p->f260.y * up.y;
        pos.z += p->f260.y * up.z;
        pos.x -= p->f260.z * fw.x;
        pos.y -= p->f260.z * fw.y;
        pos.z -= p->f260.z * fw.z;
    }
    p->pt[p->f280].p.x = 0.0f;
    p->pt[p->f280].p.y = 0.0f;
    p->pt[p->f280].p.z = 0.0f;
    p->pt[p->f280].f14 = 1;
    p->f26C = pos;
    p->f290 = 0;
    up.x = tp->b[tp->idx].x;
    up.y = tp->b[tp->idx].y;
    up.z = tp->b[tp->idx].z;
    func_80056788(&up.x, &up.y, &up.z);
    { u8 *q = (u8 *)p + p->f280 * 20 + 22; *q = up.x * 127.0f; }
    { u8 *q = (u8 *)p + p->f280 * 20 + 23; *q = up.y * 127.0f; }
    { u8 *q = (u8 *)p + p->f280 * 20 + 24; *q = up.z * 127.0f; }
    { u8 *q = (u8 *)p + p->f280 * 20 + 25; *q = tp->d[tp->idx].x * 127.0f; }
    { u8 *q = (u8 *)p + p->f280 * 20 + 26; *q = tp->d[tp->idx].y * 127.0f; }
    { u8 *q = (u8 *)p + p->f280 * 20 + 27; *q = tp->d[tp->idx].z * 127.0f; }
    return p;
}
