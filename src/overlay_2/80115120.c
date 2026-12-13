typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { u8 a[8]; u8 l[7][16]; } LT7;
typedef struct { u8 pad[80]; u8 *P32 *P32 tbl; } DS;
typedef struct { Vec3f eye, at, up; } CAM;
typedef struct { u8 pad[72]; Vec3f p[2]; u8 pad60[12]; s32 f6C; } SB;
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
    s32 f534;
    u8 pad538[24];
    Vec3f p[4];
} WP;
extern Gfx *P32 D_80178690;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_80093A98[];
extern u8 D_8015BBD0[], D_8015BC00[], D_8015BBB0[];
extern DS D_8017CA50;
f32 func_801251C8(RC *, WP *, CAM *, s32 *);
void func_800F1B64(LT7 *, void *);
void func_800EE224(LT7 *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);

void func_80115120(CAM * P32 cam, WP * P32 w_, s32 k) {
    WP *w = w_;
    RC *o = w->owner;
    MT m32;
    MT m96;
    s32 alpha;
    SB *b;
    Gfx *gfx;
    Gfx *g2;
    s32 i, j, n, m;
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
        j = 1;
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
        if (w->f534 != 5) {
            j = 2;
            func_80056C2C(&w->mm[1], D_8017C7F0 + D_8017C118 * 128 + k * 64, dx, dy, dz);
            { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[1]; }
        }
        if (w->f534 != 4) {
            func_80056C2C(&w->mm[j++], D_8017C7F0 + D_8017C118 * 128 + k * 64, dx, dy, dz);
            { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[2]; }
            func_80056C2C(&w->mm[j++], D_8017C7F0 + D_8017C118 * 128 + k * 64, dx, dy, dz);
            { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[3]; }
        }
        func_80056C2C(&w->mm[0], D_8017C7F0 + D_8017C118 * 128 + k * 64, dx, dy, dz);
        { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
        { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[0]; }
        if (w->state == 2 || w->state == 3 || w->state == 7) {
            m = (w->f534 == 5) * 2;
            n = 6;
            if (w->f534 == 4) {
                n = 2;
            }
            for (i = m; i < n; i++) {
                func_80056C2C(&w->mm[j++], D_8017C7F0 + D_8017C118 * 128 + k * 64, dx, dy, dz);
                { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
                { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[4]; }
            }
        }
        if (w->state != 1 && w->state != 6 && w->state != 7) {
            g2 = D_80178690;
        } else {
            g2 = gfx;
        }
        { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
        { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BC00; }
        func_80058294(&m32, cam->eye.x - cam->at.x, cam->eye.y - cam->at.y, cam->eye.z - cam->at.z, cam->up.x, cam->up.y, cam->up.z);
        alpha = alpha * s;
        for (j = 0; j < 2; j++) {
            func_80056C2C(&m32, D_8017C7F0 + D_8017C118 * 128 + k * 64, b->p[j].x - cam->eye.x, b->p[j].y - cam->eye.y, b->p[j].z - cam->eye.z);
            { Gfx *g = g2++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            if (b->f6C != 0) {
                Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (alpha & 0xFF) | 0xFF000000;
            } else {
                Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (alpha & 0xFF) | 0x0000FF00;
            }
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
