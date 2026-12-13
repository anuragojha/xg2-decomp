/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { u8 a[8]; u8 l[7][16]; } LT7;
typedef struct { u8 pad[64]; u8 *P32 *P32 tbl; } DS;
typedef struct { Vec3f eye, at, up; u8 pad24[0x1E4 - 0x24]; s32 f1E4; } CAM;
typedef struct { u8 pad0[0x34]; Vec3f q[2]; u8 pad4C[0x58 - 0x4C]; s32 mode; } SB;
typedef struct { u8 pad[944]; u8 trk[1]; } RC;
typedef struct {
    u8 pad0[12];
    Vec3f pos;
    Gfx *P32 dl;
    u8 pad1C[12];
    LT7 lt[2];
    u8 pad118[24];
    MT mm[6];
    u8 pad2B0[0x4F0 - 0x2B0];
    RC *P32 owner;
    u8 pad4F4[0x530 - 0x4F4];
    s32 state;
    u8 pad534[4];
    s32 f538;
    u8 pad53C[0x550 - 0x53C];
    SB b;
} WP;
extern Gfx *P32 D_80178690;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_80093A98[];
extern u8 D_8015BBD0[], D_8015BC00[], D_8015BBB0[], D_800B4040[];
extern u32 D_801747D0[];
extern DS D_8017CA50;
f32 func_801251C8(RC *, WP *, CAM *, s32 *);
void func_800F1B64(LT7 *, void *);
void func_800EE224(LT7 *, f32, f32, f32);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_800576FC(f32 *m, f32 *v, f32 *o);
s32 func_80058940(s32);

void func_801206E0(CAM * P32 cam, WP * P32 w_, s32 k) {
    DS *gp9;
    s32 *g168_7;
    s32 k93_1;
    WP *w = w_;
    RC *o = w->owner;
    MT m32;
    MT m96;
    Vec3f t;
    Vec3f r;
    s32 idx[6] = { 0, 1, 2, 4, 5, 3 };
    s32 alpha;
    SB *b;
    Gfx *gfx;
    Gfx *g2;
    s32 i;
    s16 u;
    f32 s, sc, dx, dy, dz;

    w->dl = D_80178690;
    s = func_801251C8(o, w, cam, &alpha);
    if (s != 0.0f) {
        switch (w->state) {
        case 1:
        case 6:
        case 7:
            gfx = D_80178690;
            break;
        default:
            gfx = D_80173CC0++;
            break;
        }
        func_800F1B64(w->lt, o->trk);
        func_800EE224(w->lt, w->pos.x, w->pos.y, w->pos.z);
        { Gfx *g = gfx++; g->w0 = 0xDB020000; g->w1 = 168; }
        { Gfx *g = gfx++; g->w0 = 0xDC08060A; g->w1 = (u32)w->lt[k].l[0]; }
        { Gfx *g = gfx++; g->w0 = 0xDC08090A; g->w1 = (u32)w->lt[k].l[1]; }
        { Gfx *g = gfx++; g->w0 = 0xDC080C0A; g->w1 = (u32)w->lt[k].l[2]; }
        { Gfx *g = gfx++; g->w0 = 0xDC080F0A; g->w1 = (u32)w->lt[k].l[3]; }
        { Gfx *g = gfx++; g->w0 = 0xDC08120A; g->w1 = (u32)w->lt[k].l[4]; }
        { Gfx *g = gfx++; g->w0 = 0xDC08150A; g->w1 = (u32)w->lt[k].l[5]; }
        { Gfx *g = gfx++; g->w0 = 0xDC08180A; g->w1 = (u32)w->lt[k].l[6]; }
        { Gfx *g = gfx++; g->w0 = 0xDC081B0A; g->w1 = (u32)w->lt[k].a; }
        { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
        { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BBD0; }
        if (alpha == 255) {
            Gfx *g = gfx++; g->w0 = 0xE200001C; g->w1 = 0xC8113038;
        }
        { Gfx *g = gfx++; g->w0 = 0xFA000000; g->w1 = (u8)alpha | 0xFFFFFF00; }
        dx = w->pos.x - cam->eye.x;
        dy = w->pos.y - cam->eye.y;
        dz = w->pos.z - cam->eye.z;
        k93_1 = 128;
        for (i = 0; i < 5; i++) {
            func_80056C2C(&w->mm[i], D_8017C7F0 + (D_8017C118 + i) * k93_1 + k * 64, dx, dy, dz);
        }
        for (i = 0; i < 5; i++) {
            if (i == 3) {
                Gfx *g = gfx++; g->w0 = 0xD9FFF9FF; g->w1 = 0;
            }
            { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            gp9 = &D_8017CA50;
            { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)(*gp9).tbl[idx[i]]; }
            if (i == 5) {
                if (cam->f1E4 != 0) {
                    Gfx *g = gfx++; g->w0 = 0xD9FFFFFF; g->w1 = 0x200;
                }
                { Gfx *g = gfx++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
            }
        }
        if ((w->state < 5 && (&w->b)->mode < 2) || w->state == 7) {
            func_80056C2C(&w->mm[5], D_8017C7F0 + D_8017C118 * 128 + k * 64, dx, dy, dz);
            { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = gfx++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = gfx++; g->w0 = 0xFC50FFFF; g->w1 = 0x3FFDF638; }
            { Gfx *g = gfx++; g->w0 = 0xFD88000F; g->w1 = D_801747D0[29]; }
            { Gfx *g = gfx++; g->w0 = 0xF5880400; g->w1 = 0x07014050; }
            { Gfx *g = gfx++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = gfx++; g->w0 = 0xF4000000; g->w1 = 0x0703E07C; }
            { Gfx *g = gfx++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = gfx++; g->w0 = 0xF5800400; g->w1 = 0x00014050; }
            { Gfx *g = gfx++; g->w0 = 0xF2000000; g->w1 = 0x0007C07C; }
            { Gfx *g = gfx++; g->w0 = 0xFB000000; g->w1 = 0x80FFFFFF; }
            { Gfx *g = gfx++; g->w0 = 0xFA000000; g->w1 = (u8)alpha | 0xFFFFFF00; }
            u = func_80058940(1024);
            { Gfx *g = gfx++; g->w0 = 0xF2000000 | ((u & 0xFFF) << 12) | (func_80058940(1024) & 0xFFF); g->w1 = 0; }
            { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[idx[5]]; }
        } else if ((&w->b)->mode == 2) {
            sc = w->f538 * 0.3f + 1.0f;
            t.x = t.y = t.z = 0.0f;
            func_800576FC(&w->mm[5], &t, &r);
            r.x += w->pos.x;
            r.y += w->pos.y;
            r.z += w->pos.z;
            func_80058294(&m32, cam->eye.x - cam->at.x, cam->eye.y - cam->at.y, cam->eye.z - cam->at.z, cam->up.x, cam->up.y, cam->up.z);
            func_80056E5C(&m96, sc, sc, 1.0f);
            func_80056EA8(&m96, &m32, &m32);
            func_80056C2C(&m32, D_8017C7F0 + D_8017C118 * 128 + k * 64, r.x - cam->eye.x, r.y - cam->eye.y, r.z - cam->eye.z);
            { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
            { Gfx *g = D_80178690++; g->w0 = 0xE3001801; g->w1 = 0x80; }
            { Gfx *g = D_80178690++; g->w0 = 0xFC3097FF; g->w1 = 0xFFFFFE38; }
            { Gfx *g = D_80178690++; g->w0 = 0xE200001C; g->w1 = 0xC81049D8; }
            { Gfx *g = D_80178690++; g->w0 = 0xE3001001; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xFD88001F; g->w1 = D_801747D0[28]; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5880800; g->w1 = 0x07018060; }
            { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF4000000; g->w1 = 0x0707E0FC; }
            { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5800800; g->w1 = 0x00018060; }
            { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x000FC0FC; }
            { Gfx *g = D_80178690++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
            { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (s32)((32 - w->f538) * 8 * s) | 0xFFFFFF00; }
            { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B4040; }
        }
        if (w->state != 1 && w->state != 6 && w->state != 7) {
            g2 = D_80178690;
        } else {
            g2 = gfx;
        }
        { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
        { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BC00; }
        func_80056E5C(&m96, 0.5f, 0.5f, 0.5f);
        func_80058294(&m32, cam->eye.x - cam->at.x, cam->eye.y - cam->at.y, cam->eye.z - cam->at.z, cam->up.x, cam->up.y, cam->up.z);
        func_80056EA8(&m96, &m32, &m32);
        alpha = alpha * s;
        { Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (u8)alpha | 0x00FFFF00; }
        g168_7 = &D_8017C118;
        for (i = 0; i < 2; i++) {
            func_80056C2C(&m32, D_8017C7F0 + (*g168_7) * 128 + k * 64, (&w->b)->q[i].x - cam->eye.x, (&w->b)->q[i].y - cam->eye.y, (&w->b)->q[i].z - cam->eye.z);
            { Gfx *g = g2++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + (*g168_7)++ * 128 + k * 64); }
            { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BBB0; }
        }
        if (w->state != 1 && w->state != 6 && w->state != 7) {
            D_80178690 = g2;
        } else {
            gfx = g2;
        }
        switch (w->state) {
        case 1:
        case 6:
        case 7:
            D_80178690 = gfx;
            break;
        default:
            D_80173CC0 = gfx;
            break;
        }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
