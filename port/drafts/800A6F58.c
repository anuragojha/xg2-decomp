/* CC_FLAGS: -fforce-addr -fno-cse-skip-blocks */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 pad0[0x560]; s32 f560; } CI;
typedef struct {
    V3 a; V3 b; V3 c; u8 pad24[0x30 - 0x24]; MT mtx[2]; s32 fB0; u8 padB4[0xD0 - 0xB4]; CI *P32 fD0;
    u8 padD4[0x148 - 0xD4]; f32 f148; u8 pad14C[0x1E0 - 0x14C]; s32 f1E0;
} CM;
typedef struct { V3 p; f32 w; u8 pad10[4]; u8 on; u8 pad15[3]; V3 n; f32 sc; } FE;
typedef struct { u8 pad0[0xC]; V3 pos; u8 pad18[0x24 - 0x18]; FE e[4]; V3 dir; u8 col[3]; u8 mode; } FO;
typedef struct { s32 x, y, w, h; f32 sx, sy, ox, oy; } VR;
extern Gfx *P32 D_80173CC0;
extern VR D_8017C968[];
extern u8 *P32 D_8018D744;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 D_80182078[], D_800B3450[];
void func_80057A94(MT *, MT *);
void func_800577A8(f32 *m, f32 *v, f32 *out);
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
f32 sqrtf(f32);
#ifdef TARGET_PC
f32 xg2_wide_factor(void); /* port/src/ultra.cpp: picture width / 4:3 width (1 at 4:3) */
#endif
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_800A6F58(CM * P32 cm, FO * P32 o, s32 vp) {
    MT *p2;
    V3 d;
    V3 fwd;
    V3 nd;
    MT m;
    MT m2;
    MT m3;
    FE *e;
    FO *q;
    VR *r;
    u8 *tex;
    s32 k;
    f32 px, py, s, rad, dist;

    q = o;
    if (cm->f1E0 != 0) {
        return;
    }
    k = 0;
    if (cm->fD0 != 0) {
        k = cm->fD0->f560;
    }
    if (o->mode != 0) {
        fwd.x = cm->b.x - cm->a.x;
        fwd.y = cm->b.y - cm->a.y;
        fwd.z = cm->b.z - cm->a.z;
        d = o->dir;
        nd.x = -d.x;
        nd.y = -d.y;
        nd.z = -d.z;
        if (0.0f <= nd.x * fwd.x + nd.y * fwd.y + nd.z * fwd.z) {
            goto off;
        }
        func_80057A94(&cm->mtx[vp], &m);
        func_800577A8(&m, &d, &d);
        if (d.x < -1.1f || 1.1f < d.x || d.y < -1.1f || 1.1f < d.y || d.z < -0.5f) {
            goto off;
        }
        o->e[k].on = 1;
        o->e[k].p.x = d.x;
        o->e[k].p.y = d.y;
        o->e[k].p.z = d.z;
        o->e[k].n.x = 0.0f;
        o->e[k].n.y = 1.0f;
        o->e[k].n.z = 0.0f;
        func_800576FC(&m, &o->e[k].n, &o->e[k].n);
        o->e[k].w = 1.0f;
        o->e[k].n.y = -o->e[k].n.y;
        o->e[k].sc = 60.0f / cm->f148;
        r = &D_8017C968[k];
        px = r->ox + o->e[k].p.x * r->sx;
        py = r->oy - o->e[k].p.y * r->sy;
        if (!((f32)(r->x - 32) < px)) {
            return;
        }
        if (!(px < (f32)(r->x + r->w + 32))) {
            return;
        }
        if (!((f32)(r->y - 32) < py)) {
            return;
        }
        if (!(py < (f32)(r->y + r->h + 32))) {
            return;
        }
#ifdef TARGET_PC
        /* widescreen: px comes from the 3D view, which the port widens to the whole screen; the disc is drawn
           flat (2D), which stays in the 4:3 middle, so move it out from the centre to where the 3D puts it */
        px = 160.0f + (px - 160.0f) * xg2_wide_factor();
#endif
        RAW(0xE7000000, 0);
        RAW(0xE3000A01, 0);
        RAW(0xD9E0F9FF, 0);
        RAW(0xD9FFFFFF, 0x00200005);
        RAW(0xD7000002, 0x40004000);
        RAW(0xE3001001, 0);
        RAW(0xE200001C, 0x00504A50);
        RAW(0xFA000000, (o->col[0] << 24) | (o->col[1] << 16) | (o->col[2] << 8) | 0xFF);
        RAW(0xFB000000, -1);
        RAW(0xE2001D00, 4);
        RAW(0xEE000000, 0x7FF00000);
        if (o->mode == 1) {
            RAW(0xFC5096A1, 0x332DFEFF);
            tex = D_8018D744;
        } else {
            RAW(0xFCFF97FF, 0xFF2DFEFF);
            tex = D_8018D744 + 2048;
        }
        RAW(0xFD900000, (u32)tex);
        RAW(0xF5900000, 0x07080200);
        RAW(0xE6000000, 0);
        RAW(0xF3000000, 0x073FF200);
        RAW(0xE7000000, 0);
        RAW(0xF5800800, 0x00080200);
        RAW(0xF2000000, 0x000FC0FC);
        p2 = &m2;
        func_80058294(p2, 0.0f, 0.0f, -1.0f, o->e[k].n.x, o->e[k].n.y, o->e[k].n.z);
        if (o->mode == 3) {
            s = o->e[k].sc * 0.75f;
            func_80056E5C(&m3, s, s, s);
            func_80056EA8(p2, &m3, p2);
        } else {
            func_80056E5C(&m3, o->e[k].sc, o->e[k].sc, o->e[k].sc);
            func_80056EA8(p2, &m3, p2);
        }
        func_80056C2C(&m2, D_8017C7F0 + D_8017C118 * 128 + vp * 64, px, py, 0.0f);
        RAW(0xDA380007, (u32)D_80182078);
        RAW(0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + vp * 64));
        RAW(0x01004008, (u32)D_800B3450);
        RAW(0x06000204, 0x406);
        RAW(0xE7000000, 0);
        RAW(0xDA380007, (u32)&cm->mtx[vp]);
        RAW(0xE2001D00, 0);
        RAW(0xE3001001, 0x8000);
        RAW(0xD9FFFFFF, 0x10000);
        RAW(0xD7000002, 0x40004000);
        return;
    }
    rad = cm->fB0 * 1.5f;
    fwd.x = cm->b.x - cm->a.x;
    fwd.y = cm->b.y - cm->a.y;
    fwd.z = cm->b.z - cm->a.z;
    d.x = o->pos.x - cm->a.x;
    d.y = o->pos.y - cm->a.y;
    d.z = o->pos.z - cm->a.z;
    nd.x = -d.x;
    nd.y = -d.y;
    nd.z = -d.z;
    dist = d.x * d.x + d.y * d.y + d.z * d.z;
    if (rad * rad <= dist) {
        goto off;
    }
    if (0.0f <= nd.x * fwd.x + nd.y * fwd.y + nd.z * fwd.z) {
        goto off;
    }
    func_80057A94(&cm->mtx[vp], &m);
    func_800577A8(&m, &d, &d);
    if (d.x < -1.1f || 1.1f < d.x || d.y < -1.1f || 1.1f < d.y || d.z < -0.5f) {
off:
        o->e[k].on = 0;
    } else {
        q->e[k].on = 1;
        q->e[k].p.x = d.x;
        q->e[k].p.y = d.y;
        q->e[k].p.z = d.z;
        q->e[k].w = 1.0f - sqrtf(dist) / rad;
    }
}