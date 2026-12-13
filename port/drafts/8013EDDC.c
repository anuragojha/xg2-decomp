/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
#define SQ(x) ((x) * (x))
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 p[6]; u8 pad18[0xB0 - 0x18]; s32 r; } PT;
typedef struct { s32 f0; u8 pad4[0xA4 - 4]; f32 f164, f168, f16C; V3 v176; V3 v188; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u8 D_8015BBB0[];
f32 func_8007B5A8(f32);
f32 func_80079DB8(f32);
void func_80058138(MT *, V3 *, f32);
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(f32 *a, f32 *b, f32 x, f32 y, f32 z);
void func_80057884(f32 *mf, s32 *m);
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPSetPrimColor(pkt, m, l, c) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xFA000000; _g->w1 = (c); }

void func_8013EDDC(PT * P32 p, OB * P32 o) {
    MT *pm;
    f32 d[3];
    f32 pos[3];
    MT m1;
    MT m2;
    MT m3;
    V3 u;
    V3 w;
    f32 a[3];
    f32 b[3];
    s32 i, j;
    f32 k, t, s, c;
    f32 *ax;

    d[0] = o->f164 - p->p[0];
    d[1] = o->f168 - p->p[1];
    d[2] = o->f16C - p->p[2];
    if (SQ(d[0]) + SQ(d[1]) + SQ(d[2]) > p->r * p->r) {
        return;
    }
    u = o->v188;
    w = o->v176;
    for (j = 0, ax = &o->v188.x; j < 2; j++) {
        gDPPipeSync(D_80173CC0++);
        if (j != 0) {
            func_80058138(&m1, &o->v176, D_80091E74 * 0.02f);
            func_80058138(&m2, &o->v188, D_80091E74 * 0.05f);
            k = 16.0f;
            if (o->f0 == 11) {
                gDPSetPrimColor(D_80173CC0++, 0, 0, 0x00FF00FF);
            } else {
                gDPSetPrimColor(D_80173CC0++, 0, 0, 0x0000FFFF);
            }
        } else {
            func_80058138(&m1, &o->v176, D_80091E74 * 0.03f);
            func_80058138(&m2, &o->v188, -D_80091E74 * 0.04f);
            k = -12.0f;
            if (o->f0 == 11) {
                gDPSetPrimColor(D_80173CC0++, 0, 0, 0xFFFF00FF);
            } else {
                gDPSetPrimColor(D_80173CC0++, 0, 0, 0x00FFFFFF);
            }
        }
        func_80056EA8(&m1, &m2, &m3);
        func_800576FC(&m3, &u, a);
        func_800576FC(&m3, &w, b);
        s = (a[0] * o->v188.x + a[1] * ax[1] + a[2] * ax[2]) * 0.5f;
        c = (b[0] * o->v188.x + b[1] * ax[1] + b[2] * ax[2]) * 0.5f;
        a[0] -= o->v188.x * s;
        a[1] -= o->v188.y * s;
        a[2] -= o->v188.z * s;
        b[0] -= o->v188.x * c;
        b[1] -= o->v188.y * c;
        b[2] -= o->v188.z * c;
        for (i = 0; i < 3; i++) {
            t = i * 2.0943952f;
            s = func_8007B5A8(D_80091E74 / k + t) * 128.0f;
            c = func_80079DB8(D_80091E74 / k + t) * 128.0f;
            pos[0] = d[0] + a[0] * s + b[0] * c;
            pm = &m2;
            pos[1] = d[1] + a[1] * s + b[1] * c;
            pos[2] = d[2] + a[2] * s + b[2] * c;
            func_80056E5C(&m1, 2.5f, 2.5f, 2.5f);
            func_80058294(pm, p->p[0] - p->p[3], p->p[1] - p->p[4], p->p[2] - p->p[5], pos[0], pos[1], pos[2]);
            func_80056EA8(&m1, &m2, &m3);
            func_80056ADC(&m3, &m1, pos[0], pos[1], pos[2]);
            func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
            gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64, 3);
            gSPDisplayList(D_80173CC0++, D_8015BBB0);
        }
    }
    gDPPipeSync(D_80173CC0++);
}
