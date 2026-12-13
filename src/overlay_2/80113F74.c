typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { u8 a[8]; u8 l[7][16]; } LT7;
typedef struct { u8 pad[84]; u8 *P32 *P32 tbl; } DS;
typedef struct { Vec3f eye, at, up; } CAM;
typedef struct { u8 pad[84]; s32 sub; u8 pad58[16]; s32 f104, f108, f112, f116; } SB;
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
extern u8 D_80160220[], D_8015DF38[], D_8015D718[], D_8015FFB8[];
extern DS D_8017CA50;
f32 func_801251C8(RC *, WP *, CAM *, s32 *);
void func_800F1B64(LT7 *, void *);
void func_800EE224(LT7 *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);

void func_80113F74(CAM * P32 cam, WP * P32 w_, s32 k) {
    WP *w = w_;
    RC *o;
    MT m32;
    s32 alpha;
    SB *b;
    Gfx *gfx;
    Gfx *g2;
    s32 i;
    f32 s, dx, dy, dz;

    o = w->owner;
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
        i = 0;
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
        dx = w->pos.x - cam->eye.x;
        dy = w->pos.y - cam->eye.y;
        dz = w->pos.z - cam->eye.z;
        for (; i < 9; i++) {
            func_80056C2C(&w->mm[i], D_8017C7F0 + (D_8017C118 + i) * 128 + k * 64, dx, dy, dz);
        }
        { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
        { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
        { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BBD0; }
        if (alpha == 255) {
            Gfx *g = gfx++; g->w0 = 0xE200001C; g->w1 = 0xC8113038;
        }
        { Gfx *g = gfx++; g->w0 = 0xFA000000; g->w1 = (u8)alpha | 0xFFFFFF00; }
        { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[0]; }
        for (i = 1; i < 9; i++) {
            { Gfx *g = gfx++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = gfx++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.tbl[1]; }
        }
        if (w->state == 4 && b->sub != 0 && b->sub != 3) {
            g2 = D_80178690;
            func_80056C2C(&w->mm[i], D_8017C7F0 + D_8017C118 * 128 + k * 64, dx, dy, dz);
            { Gfx *g = g2++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
            { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
            { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_80160220; }
            { Gfx *g = g2++; g->w0 = 0xFD900000; g->w1 = (u32)D_8015DF38; }
            { Gfx *g = g2++; g->w0 = 0xF5900100; g->w1 = 0x07018060; }
            { Gfx *g = g2++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = g2++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
            { Gfx *g = g2++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = g2++; g->w0 = 0xF5800900; g->w1 = 0x01018060; }
            { Gfx *g = g2++; g->w0 = 0xF2000000; g->w1 = 0x010FC0FC; }
            { Gfx *g = g2++; g->w0 = 0xFD900000; g->w1 = (u32)D_8015D718; }
            { Gfx *g = g2++; g->w0 = 0xF5900000; g->w1 = 0x07018060; }
            { Gfx *g = g2++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = g2++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
            { Gfx *g = g2++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = g2++; g->w0 = 0xF5800800; g->w1 = 0x00018060; }
            { Gfx *g = g2++; g->w0 = 0xF2000000; g->w1 = 0x000FC0FC; }
            alpha = s * 255.0f;
            { Gfx *g = g2++; g->w0 = 0xFA000000; g->w1 = (alpha & 0xFF) | 0xFF00FF00; }
            { Gfx *g = g2++; g->w0 = 0xF2000000 | ((b->f112 & 0xFFF) << 12) | (b->f116 & 0xFFF); g->w1 = 0x000FC0FC; }
            { Gfx *g = g2++; g->w0 = 0xF2000000 | ((b->f104 & 0xFFF) << 12) | (b->f108 & 0xFFF); g->w1 = 0x010FC0FC; }
            { Gfx *g = g2++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015FFB8; }
            D_80178690 = g2;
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
