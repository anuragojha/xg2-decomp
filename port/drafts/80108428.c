/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s32 x, y, z; s16 nx, ny, nz; u8 pad12[6]; u16 link; u8 pad1A[0x38 - 0x1A]; } TN;
typedef struct { u8 pad[56]; TN *P32 n; } S2;
typedef struct { u8 pad[8]; S2 *P32 s; } S1;
typedef struct { s16 f0, idx, n[2]; V3 a[2], b[2], c[2], d[2]; f32 len[2]; f32 t[2]; f32 f78, f7C; s32 f80; } TP;
typedef struct { u8 pad0[0x3B0]; TP ps; } WP;
static inline f32 dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
typedef struct { u8 pad0[0x1D4]; s32 f1D4; } RC;
extern Gfx *P32 D_80173CC0;
extern S1 *P32 D_8017CCB8;
extern f32 D_80178694, D_8017869C;
extern s32 D_8017CA44, D_80158A20;
extern void *P32 D_80173BC0, *P32 D_80170870;
extern s32 D_80091E70, D_8017C118;
extern u8 *P32 D_8017C7F0;
extern MT D_80182078;
extern Gfx D_80152840[];
s32 func_800F02A4(TN *t, s32 i);
void func_800F1024(TP *, TN *, TN *, TN *, s32);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80056A18(MT *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(f32 *a, f32 *b, f32 x, f32 y, f32 z);
void func_80057884(f32 *mf, s32 *m);
f32 sqrtf(f32);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))

void func_80108428(s32 unused, RC * P32 r, WP * P32 w, s32 x, s32 y_A, f32 scale) { s32 y = y_A;
    MT m1;
    MT m2;
    V3 p;
    V3 d;
    V3 fwd;
    TP tp;
    TN *nodes;
    TP *ps;
    s32 k, i, a, b, flag;
    f32 f20, f22;

    flag = 0;
    f22 = 6000.0f;
    k = w->ps.idx;
    nodes = D_8017CCB8->s->n;
    ps = &w->ps;
    p = ps->c[k];
    func_80057B74(&p, &ps->d[k], &fwd);
    func_80056788(&fwd.x, &fwd.y, &fwd.z);
    i = ps->n[k];
    p = ps->a[k];
    a = func_800F02A4(nodes, i);
    b = func_800F02A4(nodes, a);
    tp.t[0] = ps->t[k];
    do {
        if (nodes[a].link == 0x8000) {
            a = func_800F02A4(nodes, nodes[i].link);
            b = func_800F02A4(nodes, a);
        }
        if (nodes[a].link != a) {
            flag = 1;
        }
        tp.f7C = 0;
        tp.f78 = 0;
        func_800F1024(&tp, &nodes[i], &nodes[a], &nodes[b], 0);
        d.x = p.x - tp.a[0].x;
        d.y = p.y - tp.a[0].y;
        d.z = p.z - tp.a[0].z;
        p = tp.a[0];
        f20 = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        i = a;
        a = b;
        b = func_800F02A4(nodes, a);
        f22 -= f20;
    } while (f22 > 0.0f);
    p = tp.c[0];
    f20 = fwd.x * p.x + fwd.y * p.y + fwd.z * p.z;
    p.x -= fwd.x * f20;
    p.y -= fwd.y * f20;
    p.z -= fwd.z * f20;
    if (p.x == 0.0f && p.y == 0.0f && p.z == 0.0f) {
        f22 = 0.0f;
        f20 = f22;
    } else {
        func_80056788(&p.x, &p.y, &p.z);
        f20 = dot(&p, &w->ps.d[w->ps.idx]);
        f22 = dot(&p, &w->ps.c[w->ps.idx]);
    }
    func_80056A18(&m1, 20.0f, -f20 * 90.0f, 0.0f);
    if (flag != 0 || (f20 < 0.2f && -0.2f < f20) || f22 < 0.0f) {
        if (r->f1D4 >= 17) {
            r->f1D4 -= 16;
        } else {
            r->f1D4 = 0;
        }
    } else {
        if (r->f1D4 < 239) {
            r->f1D4 += 16;
        } else {
            r->f1D4 = 255;
        }
    }
    if (r->f1D4 == 0) {
        return;
    }
    RAW(0xE7000000, 0);
    RAW(0xFB000000, (r->f1D4 * D_80158A20 / 255) & 0xFF);
    RAW(0xE200001C, 0);
    RAW(0xE3000A01, 0x00300000);
    RAW(0xFF100000 | ((D_8017CA44 - 1) & 0xFFF), (u32)D_80173BC0);
    RAW(0xF7000000, 0xFFFCFFFC);
    RAW(0xE7000000, 0);
    RAW(0xF6000000 | _SHIFTL((x + 22) * D_80178694, 14, 10) | _SHIFTL((y + 22) * D_8017869C, 2, 10), _SHIFTL((x - 22) * D_80178694, 14, 10) | _SHIFTL((y - 22) * D_8017869C, 2, 10));
    RAW(0xE7000000, 0);
    RAW(0xFF100000 | _SHIFTL(D_80178694 * 320.0f - 1.0f, 0, 12), (u32)D_80170870);
    RAW(0xD9FFFFFF, 0x00220405);
    RAW(0xE3000A01, 0);
    RAW(0xE200001C, 0x005049F8);
    func_80056E5C(&m2, scale, -scale, scale);
    func_80056EA8(&m1, &m2, &m1);
    func_80056ADC(&m1, &m1, x, y, 0.0f);
    func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
    RAW(0xDA380007, (u32)&D_80182078);
    RAW(0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64));
    RAW(0xDE000000, (u32)D_80152840);
    RAW(0xE7000000, 0);
    RAW(0xE200001C, 0x00504A50);
}
