typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { u8 a[8]; u8 l[7][16]; } LT7;
typedef struct { u8 pad[60]; u8 *P32 *P32 tbl; } DS;
typedef struct { Vec3f eye, at, up; } CAM;
typedef struct { Vec3f p[4]; u8 pad30[36]; s32 f84, f88, f92, f96; } SB;
typedef struct { u8 pad[944]; u8 trk[1]; } RC;
typedef struct {
    u8 pad0[12];
    Vec3f pos;
    Gfx *P32 dl;
    u8 pad1C[12];
    LT7 lt[2];
    u8 pad118[24];
    MT mm[13];
    u8 pad470[128];
    RC *P32 owner;
    u8 pad4F4[60];
    s32 state;
    u8 pad534[28];
    Vec3f p[4];
} WP;
extern Gfx *P32 D_80178690;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_80093A98[];
extern u8 D_8015BBD0[], D_8015BC00[], D_8015BBB0[];
extern u32 D_801747D0[];
extern DS D_8017CA50;
f32 func_801251C8(RC *, WP *, CAM *, s32 *);
void func_800F1B64(LT7 *, void *);
void func_800EE224(LT7 *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);

void func_80121D90(CAM * P32 cam, WP * P32 w_, s32 k) {
    WP *w = w_;
    RC *o = w->owner;
    MT m32;
    MT m96;
    s32 idx[7] = { 0, 1, 3, 2, 4, 5, 6 };
    s32 alpha;
    SB *b;
    Gfx *gfx;
    Gfx *g2;
    s32 i, j, n;
    f32 s, dx, dy, dz;

    w->dl = D_80178690;
    b = (SB *)w->p;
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
        if (w->state == 4) {
            n = 7;
        } else {
            n = 5;
        }
        dx = w->pos.x - cam->eye.x;
        dy = w->pos.y - cam->eye.y;
        dz = w->pos.z - cam->eye.z;
        for (i = 0; i < n; i++) {
            func_80056C2C(&w->mm[i], D_8017C7F0 + (D_8017C118 + i) * 128 + k * 64, dx, dy, dz);
        }
        for (i = 0; i < 5; i++) {
            { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[idx[i]]; }
        }
        if (w->state != 1 && w->state != 6 && w->state != 7) {
            g2 = D_80178690;
        } else {
            g2 = gfx;
        }
        { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
        alpha = alpha * s;
        if (w->state == 4) {
                { Gfx *g = g2++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xFC50A3FF; g->w1 = 0x3F0DFE3F; }
                { Gfx *g = g2++; g->w0 = 0xE200001C; g->w1 = 0xC81049D8; }
                { Gfx *g = g2++; g->w0 = 0xE3001001; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xFD88000F; g->w1 = D_801747D0[64]; }
                { Gfx *g = g2++; g->w0 = 0xF5880400; g->w1 = 0x07018050; }
                { Gfx *g = g2++; g->w0 = 0xE6000000; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xF4000000; g->w1 = 0x0703E0FC; }
                { Gfx *g = g2++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xF5800400; g->w1 = 0x00018050; }
                { Gfx *g = g2++; g->w0 = 0xF2000000; g->w1 = 0x0007C0FC; }
                { Gfx *g = g2++; g->w0 = 0xFD900000; g->w1 = D_801747D0[65]; }
                { Gfx *g = g2++; g->w0 = 0xF5900100; g->w1 = 0x07058160; }
                { Gfx *g = g2++; g->w0 = 0xE6000000; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
                { Gfx *g = g2++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xF5800900; g->w1 = 0x01058160; }
                { Gfx *g = g2++; g->w0 = 0xF2000000; g->w1 = 0x010FC0FC; }
                { Gfx *g = g2++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
                { Gfx *g = g2++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
                { Gfx *g = g2++; g->w0 = 0xFB000000; g->w1 = 0x969600FF; }
                { Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (alpha & 0xFF) | 0xFF000000; }
                { Gfx *g = g2++; g->w0 = 0xF2000000 | ((b->f84 & 0xFFF) << 12) | (b->f88 & 0xFFF); g->w1 = 0x01000000; }
                { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[idx[5]]; }
                { Gfx *g = g2++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xFB000000; g->w1 = 0xFFFFFFFF; }
                { Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (alpha & 0xFF) | 0xFF800000; }
                { Gfx *g = g2++; g->w0 = 0xF2000000 | ((b->f92 & 0xFFF) << 12) | (b->f96 & 0xFFF); g->w1 = 0x01000000; }
                { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[idx[5]]; }
                { Gfx *g = g2++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
                { Gfx *g = g2++; g->w0 = 0xFB000000; g->w1 = 0x969600FF; }
                { Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (alpha & 0xFF) | 0xFF000000; }
                { Gfx *g = g2++; g->w0 = 0xF2000000 | ((-b->f84 & 0xFFF) << 12) | (b->f88 & 0xFFF); g->w1 = 0x01000000; }
                { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[idx[6]]; }
                { Gfx *g = g2++; g->w0 = 0xE7000000; g->w1 = 0; }
                { Gfx *g = g2++; g->w0 = 0xFB000000; g->w1 = 0xFFFFFFFF; }
                { Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (alpha & 0xFF) | 0xFF800000; }
                { Gfx *g = g2++; g->w0 = 0xF2000000 | ((-b->f92 & 0xFFF) << 12) | (b->f96 & 0xFFF); g->w1 = 0x01000000; }
                { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[idx[6]]; }
        }
        { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BC00; }
        func_80058294(&m32, cam->eye.x - cam->at.x, cam->eye.y - cam->at.y, cam->eye.z - cam->at.z, cam->up.x, cam->up.y, cam->up.z);
        for (i = 0; i < 4; i++) {
            func_80056C2C(&m32, D_8017C7F0 + D_8017C118 * 128 + k * 64, b->p[i].x - cam->eye.x, b->p[i].y - cam->eye.y, b->p[i].z - cam->eye.z);
            { Gfx *g = g2++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (u8)alpha | 0x00FFFF00; }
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
