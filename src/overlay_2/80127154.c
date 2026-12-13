typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 l[2][16]; } LA;
typedef struct { s32 x, y, z; u8 padC[0x16 - 0xC]; u16 f16; u8 pad18[0x32 - 0x18]; s16 f32; u8 pad34[0x38 - 0x34]; } TN;
typedef struct { s16 f0; s16 idx; s16 h[2]; V3 p[2]; V3 q[2]; V3 n[2]; V3 t[2]; V3 r[2]; s32 f80; s32 f84; } PS;
typedef struct { s32 w[66]; } B264;
typedef struct { V3 a; V3 b; V3 v; s32 f24, f28, f2C; u8 pad30[0x14C - 0x30]; PS f14C; u8 pad1D4[0x208 - 0x1D4]; s32 f208, f20C, f210; } PJ;
typedef struct { u8 pad0[0x190]; B264 f190; V3 pos; u8 pad2A4[0x3B0 - 0x2A4]; PS ps; u8 pad438[0x558 - 0x438]; s32 f558; u8 pad55C[0x568 - 0x55C]; PJ *P32 f568; } RC;
typedef struct { u8 pad0[0x298]; V3 pos; u8 pad2A4[0x2A8 - 0x2A4]; u16 h680; u8 pad2AA[0x2B0 - 0x2AA]; void *P32 f2B0; void *P32 f2B4; } OB;
typedef struct { PS ps; B264 f88; V3 f190; u8 pad19C[0x1E0 - 0x19C]; LA f1E0; u8 pad200[0x23C - 0x200]; RC *P32 f23C; f32 f240; s32 f244; s32 f248, f24C, f250, f254; s32 f258; } WP;
typedef struct { u8 pad0[0x38]; TN *P32 nodes; } TK2;
typedef struct { u8 pad0[8]; TK2 *P32 f8; } TK;
extern TK *P32 D_8017CCB8;
void func_8005E004(RC *, s32);
OB *P32 func_800FF954(s32);
void func_80127918(OB *);
void func_80128128(OB *);
s32 func_800F02A4(TN *, s32);
s32 func_800F246C(RC *, s32);
void func_800F0600(PS *, V3 *, TN *, TN *, TN *, s32, s32);
void func_80056788(f32 *, f32 *, f32 *);
void func_800F1604(PS *, V3 *, V3 *);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s16 func_80058940(s32);

void func_80127154(RC * P32 r) {
    PS s;
    V3 t;
    V3 u;
    V3 pad;
    MT m;
    OB *o;
    WP *w;
    TN *nodes;
    s32 k, k2, k3;
    s32 h;

    if (r->f568 != 0) {
        func_8005E004(r, 80);
    }
    o = func_800FF954(15);
    if (o == 0) {
        return;
    }
    o->f2B0 = func_80127918;
    o->f2B4 = func_80128128;
    o->pos.x = r->ps.p[r->ps.idx].x;
    o->pos.y = r->ps.p[r->ps.idx].y;
    o->pos.z = r->ps.p[r->ps.idx].z;
    o->h680 |= 1;
    w = (WP *)o;
    s = r->ps;
    nodes = D_8017CCB8->f8->nodes;
    k = s.f0;
    if (k != -1) {
        while (!(nodes[k].f16 & 2)) {
            k = func_800F02A4(nodes, k);
        }
    } else {
        k = s.h[s.idx];
    }
    k = func_800F246C(r, k);
    k2 = func_800F02A4(nodes, k);
    k3 = func_800F02A4(nodes, k2);
    t.x = nodes[k].x;
    t.y = nodes[k].y;
    t.z = nodes[k].z;
    s.h[1] = -1;
    s.idx = 0;
    s.h[0] = k;
    func_800F0600(&s, &t, &nodes[k], &nodes[k2], &nodes[k3], 0, 1);
    t = s.q[0];
    func_80056788(&t.x, &t.y, &t.z);
    t.x *= -100.0f;
    t.y *= -100.0f;
    t.z *= -100.0f;
    o->pos.x = t.x + s.p[0].x;
    o->pos.y = t.y + s.p[0].y;
    o->pos.z = t.z + s.p[0].z;
    w->f23C = r;
    w->f88 = r->f190;
    w->f190 = r->pos;
    w->ps = s;
    w->f240 = 10.0f;
    w->f244 = 0;
    w->f258 = 0;
    w->ps.f80 = (w->ps.f80 & 0xFFFFF) | (r->ps.f80 & 0xFFFF0000);
    if (r->f568 != 0) {
        nodes = D_8017CCB8->f8->nodes;
        t = s.p[s.idx];
        t.x -= s.n[s.idx].x * 700.0f;
        t.y -= s.n[s.idx].y * 700.0f;
        t.z -= s.n[s.idx].z * 700.0f;
        func_800F1604(&s, &t, &u);
        r->f568->v.x = u.x * -3.0f;
        r->f568->v.y = u.y * -3.0f;
        r->f568->v.z = u.z * -3.0f;
        func_80056788(&u.x, &u.y, &u.z);
        t = s.p[s.idx];
        h = nodes[s.h[s.idx]].f32;
        if (h > 300) {
            h = 300;
        }
        t.x -= u.x * h;
        t.y -= u.y * h;
        t.z -= u.z * h;
        r->f568->a.x = t.x;
        r->f568->a.y = t.y;
        r->f568->a.z = t.z;
        r->f568->b.x = o->pos.x + u.x * -70.0f;
        r->f568->b.y = o->pos.y + u.y * -70.0f;
        r->f568->b.z = o->pos.z + u.z * -70.0f;
        t.x = r->f568->b.x - r->f568->a.x;
        t.y = r->f568->b.y - r->f568->a.y;
        t.z = r->f568->b.z - r->f568->a.z;
        r->f568->f14C = s;
        r->f568->f24 = 0;
        r->f568->f28 = 0;
        r->f568->f2C = 0;
        r->f568->f208 = 0;
        r->f568->f20C = 0;
        r->f568->f210 = 0;
    }
    t.x = s.n[s.idx].x * -100.0f;
    t.y = s.n[s.idx].y * -100.0f;
    t.z = s.n[s.idx].z * -100.0f;
    func_8007A6D8(&m, &w->f1E0, t.x, t.y, t.z, 0.0f, 0.0f, 0.0f, -s.q[s.idx].x, -s.q[s.idx].y, -s.q[s.idx].z);
    w->f248 = (s16)func_80058940(-32768);
    w->f24C = (func_80058940(-32768) + 16384) & 0xFFFF;
    w->f250 = (func_80058940(-32768) + 0x8000) & 0xFFFF;
    w->f254 = (func_80058940(-32768) - 16384) & 0xFFFF;
    r->f558 = 255;
}
