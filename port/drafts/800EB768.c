/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 r, g, b, a; } Vtx;
typedef struct { s16 s, t; } UV;
typedef struct { V3 eye; V3 at; V3 up; } CAM;
typedef struct { u8 pad0[0xA0]; MT m; } PAR;
typedef struct { u8 pad0[0xC]; V3 pos; Gfx *P32 dl; u8 pad1C[8]; PAR *P32 par; u32 tlut; u32 tex; u8 pad30[0xC]; f32 f3C; u8 pad40[8]; s16 type; u8 pad4A[6]; s16 f50; u8 pad52[0x1E]; u8 r, g, b; } OB;
typedef struct { s16 f0, ang; } AN;
typedef struct { u8 pad0[0x78]; u32 f78, f7C; } TXS;
extern Gfx *P32 D_80173CC0;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118, D_801605D0, D_801605D4;
extern u8 *P32 D_8017C7F0;
extern AN D_801605C8, D_801605B8;
extern UV D_8014CF28[];
extern u8 *P32 D_80093B08;
extern u8 D_8014CF58[], D_8014CF88[];
extern TXS D_801747D0;
extern u8 *P32 D_80174850;
void func_80056A90(MT *, f32, f32, f32);
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_80056B80(u32 *m, f32 x, f32 y, f32 z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_80056788(f32 *x, f32 *y, f32 *z);
s16 func_8007B768(PC_DECL_AS(u16, s32));
s16 func_80079F28(PC_DECL_AS(u16, s32));
f32 sqrtf(f32);

void func_800EB768(CAM * P32 cam, OB * P32 o_A, s32 buf) { OB *o = o_A;
    MT m;
    V3 up;
    V3 fwd;
    V3 rt;
    V3 a;
    V3 b;
    V3 w;
    V3 c;
    Vtx *v;
    Vtx *vv;
    MT *pm;
    u8 *mtx;
    f32 len, k1, k2, s, cs;
    f32 s_c107;
    f32 k2_c90;
    s32 i;
    u32 al;

    f32 q_134;
    if (o->type == 6 || o->type == 0) {
        Gfx *g = (Gfx *)D_80178690;
        D_80178690 = (Gfx *)((u8 *)D_80178690 + 8);
        o->dl = g;
        g->w0 = 0xDF000000;
        g->w1 = 0;
        return;
    }
    v = (Vtx *)D_80178690;
    D_80178690 = (Gfx *)(v + 12);
    o->dl = (Gfx *)(v + 12);
    if (o->par == 0) {
        func_80056A90(&m, 0.0f, 0.0f, 0.0f);
        pm = &m;
    } else {
        pm = &o->par->m;
    }
    func_800576FC(pm, &o->pos, &w);
    func_80056B80(D_8017C7F0 + D_8017C118 * 128 + buf * 64, w.x - cam->eye.x, w.y - cam->eye.y, w.z - cam->eye.z);
    mtx = D_8017C7F0 + D_8017C118 * 128 + buf * 64;
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)mtx; }
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)mtx; }
    D_8017C118++;
    fwd.x = w.x - cam->eye.x;
    fwd.y = w.y - cam->eye.y;
    fwd.z = w.z - cam->eye.z;
    up.x = cam->up.x;
    up.y = cam->up.y;
    up.z = cam->up.z;
    a = fwd;
    b = fwd;
    func_80057B74(&up, &fwd, &rt);
    func_80057B74(&fwd, &rt, &up);
    func_80056788(&fwd.x, &fwd.y, &fwd.z);
    func_80056788(&rt.x, &rt.y, &rt.z);
    func_80056788(&up.x, &up.y, &up.z);
    a.x += fwd.x * 40.0f;
    a.y += fwd.y * 40.0f;
    a.z += fwd.z * 40.0f;
    b.x -= fwd.x * 40.0f;
    b.y -= fwd.y * 40.0f;
    b.z -= fwd.z * 40.0f;
    s = sqrtf(b.x * b.x + b.y * b.y + b.z * b.z);
    k2 = s / (s + 80.0f);
    k1 = s / (s + 40.0f);
    len = k2;
    if (k1 < 0.5f) {
        k1 = 0.5f;
    }
    if (len < 0.5f) {
        len = 0.5f;
    }
    k1 *= 90.0f;
    a.x = rt.x * k1;
    a.y = rt.y * k1;
    a.z = rt.z * k1;
    b.x = up.x * k1;
    b.y = up.y * k1;
    b.z = up.z * k1;
    s = func_80079F28(PC_NUM_AS(u16, D_801605C8.ang));
    func_8007B768(PC_NUM_AS(u16, D_801605C8.ang));
    s_c107 = s;
    al = s_c107 * 0.0038757324f + 128.0f;
    cs = s_c107 * 0.0012207031f;
    vv = v;
    vv->x = a.x + b.x + fwd.x * cs;
    vv->y = a.y + b.y + fwd.y * cs;
    vv->z = a.z + b.z + fwd.z * cs;
    vv->g = 255;
    vv->r = 255;
    vv->b = 255;
    vv++;
    vv->x = a.x - b.x + fwd.x * cs;
    vv->y = a.y - b.y + fwd.y * cs;
    vv->z = a.z - b.z + fwd.z * cs;
    vv->r = 255 - al;
    vv->g = 255 - al;
    vv->b = 255 - al;
    vv++;
    vv->x = -a.x - b.x - fwd.x * cs;
    vv->r = 255;
    vv->y = -a.y - b.y - fwd.y * cs;
    vv->z = -a.z - b.z - fwd.z * cs;
    vv->g = 255;
    vv->b = 255;
    vv++;
    do {
        vv->r = al;
        vv->x = b.x - a.x - fwd.x * cs;
    } while (0);
    vv->z = b.z - a.z - fwd.z * cs;
    vv->y = b.y - a.y - fwd.y * cs;
    vv->g = al;
    vv->b = al;
    vv++;
    k1 = func_8007B768(PC_NUM_AS(u16, D_801605B8.ang));
    {
        q_134 = func_80079F28(PC_NUM_AS(u16, D_801605B8.ang));
        a.x = (rt.x * k1 + up.x * q_134) * 0.0061035156f;
        a.y = (rt.y * k1 + up.y * q_134) * 0.0061035156f;
        a.z = (rt.z * k1 + up.z * q_134) * 0.0061035156f;
    }
    s = func_8007B768(PC_NUM_AS(u16, (D_801605B8.ang + 0x4000) & 0xFFFF));
    cs = func_80079F28(PC_NUM_AS(u16, (D_801605B8.ang + 0x4000) & 0xFFFF));
    c.y = fwd.y * 40.0f;
    b.x = (rt.x * s + up.x * cs) * 0.0061035156f;
    b.y = (rt.y * s + up.y * cs) * 0.0061035156f;
    c.x = fwd.x * 40.0f;
    c.z = fwd.z * 40.0f;
    b.z = (rt.z * s + up.z * cs) * 0.0061035156f;
    for (i = 0; i < 2; i++) {
        vv->x = c.x + a.x;
        vv->y = c.y + a.y;
        vv->z = c.z + a.z;
        vv++;
        vv->x = c.x + b.x;
        vv->y = c.y + b.y;
        vv->z = c.z + b.z;
        vv++;
        vv->x = c.x - a.x;
        vv->y = c.y - a.y;
        vv->z = c.z - a.z;
        vv++;
        vv->x = c.x - b.x;
        vv->y = c.y - b.y;
        vv->z = c.z - b.z;
        vv++;
        a.x *= len;
        a.y *= len;
        a.z *= len;
        b.x *= len;
        b.y *= len;
        b.z *= len;
        c.x = fwd.x * -40.0f;
        c.y = fwd.y * -40.0f;
        c.z = fwd.z * -40.0f;
    }
    for (i = 0; i < 12; i++) {
        v[i].s = D_8014CF28[i].s;
        v[i].t = D_8014CF28[i].t;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8014CF58; }
    if (o->type == 3) {
        Gfx *g = D_80173CC0++;
        g->w0 = 0xE200001C;
        g->w1 = 0xC8113078;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = o->tlut; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = o->tex; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5100000; g->w1 = 0x07000000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5000800; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = 0x000FC0FC; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (s32)(o->f3C * 255.0f) | ~0xFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0x01004008; g->w1 = (u32)v; }
    { Gfx *g = D_80173CC0++; g->w0 = 0x06000204; g->w1 = 0x406; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8014CF88; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_801747D0.f78; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900000; g->w1 = 0x07018060; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800800; g->w1 = 0x00018060; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x000FC0FC; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_801747D0.f7C; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900100; g->w1 = 0x07018060; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800900; g->w1 = 0x01018060; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x010FC0FC; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((D_801605D0 & 0xFFF) << 12) | (D_801605D4 & 0xFFF); g->w1 = 0x0107C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (o->r << 24) | (o->g << 16) | (o->b << 8) | ((s32)(o->f3C * 64.0f) & 0xFF); }
    { Gfx *g = D_80178690++; g->w0 = 0x01008010; g->w1 = (u32)(v + 4); }
    { Gfx *g = D_80178690++; g->w0 = 0x06000204; g->w1 = 0x406; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (o->r << 24) | (o->g << 16) | (o->b << 8) | ((s32)(o->f3C * 80.0f) & 0xFF); }
    { Gfx *g = D_80178690++; g->w0 = 0x06080A0C; g->w1 = 0x00080C0E; }
    if (o->type == 2 || o->type == 4 || o->type == 1 || o->type == 5) {
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = (u32)D_80174850; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5900000; g->w1 = 0x07018060; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5800800; g->w1 = 0x00018060; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x000FC0FC; }
        { Gfx *g = D_80178690++; g->w0 = 0xFCFFB3FF; g->w1 = 0xFFFDFE38; }
        { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (s32)(o->f50 * o->f3C) | ~0xFF; }
        { Gfx *g = D_80178690++; g->w0 = 0x06080A0C; g->w1 = 0x00080C0E; }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
