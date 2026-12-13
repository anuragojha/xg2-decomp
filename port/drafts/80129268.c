/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct {
    V3 p;
    V3 f0C;
    V3 f18;
    u8 pad24[0xB0 - 0x24];
    s32 fB0;
    s32 fB4;
    u8 padB8[4];
    u8 r, g, b;
} CAM;
typedef struct {
    s16 f0;
    s16 idx;
    s16 h[2];
    V3 p[2];
    V3 q[2];
    V3 n[2];
    u8 pad50[0x1A8 - 0x50];
    u8 *P32 tex[4];
    f32 f1B8;
    f32 f1BC;
    u8 pad1C0[6];
    s16 f1C6;
} SG;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118, D_80091E74, D_8015C480;
extern u8 *P32 D_8017C7F0;
extern u32 D_8016B670;
extern u8 D_80093A98[], D_8015C488[], D_8015C4C8[], D_8015C560[], D_8015C5F8[], D_8015BC00[], D_8015BBB0[];
f32 sqrtf(f32);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
f32 func_80058A00(f32 a, f32 b, f32 t);
f32 func_80079DB8(f32);
f32 func_8007B5A8(f32);

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void func_80129268(CAM * P32 cam, SG * P32 s, s32 idx) {
    MT m1;
    MT m2;
    MT m3;
    V3 a;
    V3 b;
    V3 c;
    V3 pt;
    s32 cr, cg, cb;
    V3 *pp;
    V3 *np;
    u8 *tex;
    f32 dist, dx, dy, dz, v, x, sc, sc2, ang, sn, cs;
    s32 h, alpha, i, rgb;

    { Gfx *g = D_80178690++; g->w0 = 0xFB000000; g->w1 = 0x40FFFF; }
    tex = s->tex[idx];
    a.x = s->n[s->idx].x;
    a.y = s->n[s->idx].y;
    a.z = s->n[s->idx].z;
    b.x = cam->f18.x;
    D_8015C480 = 1;
    b.y = cam->f18.y;
    b.z = cam->f18.z;
    func_80057B74(&a, &b, &c);
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015C488; }
    pp = &s->q[s->idx];
    np = &s->n[s->idx];
    func_80058294(&m1, np->x, np->y, np->z, -pp->x, -pp->y, -pp->z);
    sc = func_80058A00(0.0f, s->f1B8, s->f1BC);
    func_80056E5C(&m2, sc, func_80058A00(0.0f, 1.0f, s->f1BC), 2.0f);
    func_80056EA8(&m2, &m1, &m1);
    pp = &s->p[s->idx];
    func_80056C2C(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64, pp->x - cam->p.x, pp->y - cam->p.y, pp->z - cam->p.z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    sn = pp->x - cam->p.x;
    cs = pp->y - cam->p.y;
    dz = pp->z - cam->p.z;
    dist = sqrtf(sn * sn + cs * cs + dz * dz);
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_8016B670; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900000; g->w1 = 0x07014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x070FF400; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800400; g->w1 = 0x00014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0007C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_8016B670; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900100; g->w1 = 0x07014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x070FF400; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800500; g->w1 = 0x01014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((D_80091E74 & 0xFFF) << 12) | ((D_80091E74 / 4) & 0xFFF); g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((-D_80091E74 & 0xFFF) << 12) | ((D_80091E74 / 4 + 64) & 0xFFF); g->w1 = 0x01000000; }
    h = cam->fB4 / 2;
    dist = (dist * 1000.0f) / cam->fB0;
    if (h < dist) {
        dist = (dist - cam->fB4 * 0.5f) / (1000 - h);
        alpha = MAX(MIN(dist * 255.0f, 255.0f), 0.0f);
    } else {
        alpha = 0;
    }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF80; }
    { Gfx *g = D_80178690++; g->w0 = 0xF8000000; g->w1 = (cam->r << 24) | (cam->g << 16) | (cam->b << 8) | (alpha & 0xFF); }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0x0101E03C; g->w1 = (u32)tex; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015C4C8; }
    { Gfx *g = D_80178690++; g->w0 = 0x01014028; g->w1 = (u32)(tex + 480); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015C560; }
    { Gfx *g = D_80178690++; g->w0 = 0x0101E03C; g->w1 = (u32)(tex + 640); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015C4C8; }
    { Gfx *g = D_80178690++; g->w0 = 0x01014028; g->w1 = (u32)(tex + 1120); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015C560; }
    { Gfx *g = D_80178690++; g->w0 = 0x0100A03C; g->w1 = (u32)(tex + 1440); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015C5F8; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF8000000; g->w1 = (cam->r << 24) | (cam->g << 16) | (cam->b << 8) | 0xFF; }
    switch (s->f1C6) {
    case 1:
    case 3:
        cr = 255;
        cg = 255;
        cb = 0;
        break;
    case 0:
    case 2:
        cr = 255;
        cg = 0;
        cb = 255;
        break;
    default:
        goto end;
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BC00; }
    sc = func_80058A00(0.0f, s->f1B8, s->f1BC);
    if (s->f1C6 == 5 || s->f1C6 == 3) {
        sc2 = sc * 0.5f;
    } else {
        sc2 = func_80058A00(0.0f, 1.0f, s->f1BC);
    }
    b = s->q[s->idx];
    func_80057B74(&b, &s->n[s->idx], &a);
    func_80056788(&a.x, &a.y, &a.z);
    func_80056788(&b.x, &b.y, &b.z);
    rgb = (cr << 24) | (cg << 16) | (cb << 8);
    for (i = 0; i < 12; i++) {
        ang = D_80091E74 * 0.03125f + i * 0.52359879f;
        sn = func_80079DB8(ang);
        cs = func_8007B5A8(ang);
        if (cs < 0.0f) {
            x = -cs;
            sn *= sc * 90.0f;
            cs = cs * 180.0f * sc2;
            pt.x = pp->x + a.x * sn + b.x * cs;
            pt.y = pp->y + a.y * sn + b.y * cs;
            pt.z = pp->z + a.z * sn + b.z * cs;
            { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = rgb | ((s32)(x * 200.0f) & 0xFF); }
            dist = 1.5f;
            func_80056E5C(&m1, dist, dist, dist);
            func_80058294(&m2, cam->p.x - cam->f0C.x, cam->p.y - cam->f0C.y, cam->p.z - cam->f0C.z, pt.x - cam->p.x, pt.y - cam->p.y, pt.z - cam->p.z);
            func_80056EA8(&m1, &m2, &m3);
            func_80056C2C(&m3, D_8017C7F0 + D_8017C118 * 128 + idx * 64, pt.x - cam->p.x, pt.y - cam->p.y, pt.z - cam->p.z);
            { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
            { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BBB0; }
            { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        }
    }
end:
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
