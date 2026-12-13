typedef struct { u8 pad[28]; u8 r, g, b; u8 pad1F[3]; u16 fog; u8 far; u8 pad25[5]; u8 f2A, f2B; u8 pad2C[12]; } TN;
typedef struct { u8 pad[56]; TN *P32 n; } S2;
typedef struct { u8 pad[8]; S2 *P32 s; } S1;
typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct { u8 pad[944]; TP trk; } RC;
typedef struct {
    u8 pad[4];
    f32 f4;
    u8 pad8[168];
    s32 fB0, fB4;
    u8 padB8[4];
    u8 fBC, fBD, fBE;
    u8 padBF[17];
    RC *P32 fD0;
    u8 padD4[260];
    u8 f1D8, f1D9, f1DA, f1DB;
    s32 f1DC;
    u8 pad1E0[56];
    s32 f218;
} EN;
extern S1 *P32 D_8017CCB8;
extern s32 D_80091E68;
extern f32 D_80174728;
s32 func_800F15B8(TP *);
#ifdef TARGET_PC
s32 xg2_draw_far(s32); /* port/src/ultra.cpp: Graphics > Draw distance (returns its argument at the original setting) */
#endif

void func_800F1D3C(EN * P32 e, TP * P32 tp) {
    TN *a;
    TP *q;
    f32 f, t;
    s32 v, w, k;

    a = D_8017CCB8->s->n;
    k = tp->idx;
    if (a == 0) {
        switch (D_80091E68) {
        case 13:
            f = (e->f4 - 1000.0f) * 0.002f;
            if (f < 0.0f) {
                f = 0.0f;
            } else if (1.0f < f) {
                f = 1.0f;
            }
            { u8 *q = &e->fBC; *q = f * 100.0f; }
            { u8 *q = &e->fBD; *q = f * 120.0f; }
            { u8 *q = &e->fBE; *q = f * 120.0f; }
            break;
        case 17:
            e->fBC = 50;
            e->fBD = 35;
            e->fBE = 20;
            break;
        case 18:
            e->fBC = 32;
            e->fBD = 32;
            e->fBE = 32;
            break;
        default:
            e->fBC = 0;
            e->fBD = 0;
            e->fBE = 0;
            break;
        }
        e->fB0 = 6000;
        e->fB4 = 990;
        e->f1D8 = 0;
        e->f1DA = 0;
        e->f1D9 = 0;
        e->f1DB = 255;
        e->f218 = 0;
    } else {
        a = &a[tp->n[k]];
        f = tp->t[k];
        { u8 *q = &e->fBC; *q = (a[1].r - a->r) * f + a->r; }
        { u8 *q = &e->fBD; *q = (a[1].g - a->g) * f + a->g; }
        { u8 *q = &e->fBE; *q = (a[1].b - a->b) * f + a->b; }
        e->fB0 = (a[1].fog - a->fog) * f + a->fog;
        e->fB4 = ((a[1].far - a->far) * f + a->far) * 10.0f;
        e->f1D8 = a->f2B & 3;
        e->f1DA = a->f2A & 3;
        { u8 *q = &e->f1D9; *q = ((a[1].f2B & 0xFC) - (a->f2B & 0xFC)) * f + (a->f2B & 0xFC); }
        { u8 *q = &e->f1DB; *q = ((a[1].f2A & 0xFC) - (a->f2A & 0xFC)) * f + (a->f2A & 0xFC); }
        q = (TP *)e->fD0;
        if (q == 0) {
            q = tp;
        } else if (e->f1DC < 2U) {
            q = (TP *)((u8 *)q + 944);
        } else {
            q = tp;
        }
        if (func_800F15B8(q)) {
            v = e->f218 + 128;
            if (v > 256) {
                v = 256;
            }
            e->f218 = v;
        } else {
            w = e->f218 - 128;
            if (w < 0) {
                w = 0;
            }
            e->f218 = w;
        }
    }
    if (D_80174728 < 1.0f) {
        { u8 *q = &e->fBC; *q = e->fBC * D_80174728; }
        { u8 *q = &e->fBD; *q = e->fBD * D_80174728; }
        { u8 *q = &e->fBE; *q = e->fBE * D_80174728; }
        e->fB4 = (1.0f - D_80174728) * 990.0f + e->fB4 * D_80174728;
        e->fB0 = (1.0f - D_80174728) * 8192.0f + e->fB0 * D_80174728;
        { u8 *q = &e->f1D9; *q = e->f1D9 * D_80174728; }
        { u8 *q = &e->f1DB; *q = e->f1DB * D_80174728; }
    }
#ifdef TARGET_PC
    /* fB0 is the view's draw distance, set fresh above every call: the far clip plane and the fog
       (80067DB4, 8006C128) and the culling radii of scenery and objects all hang off it */
    e->fB0 = xg2_draw_far(e->fB0);
#endif
}
