/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 x, y, z, ax, ay, az; u8 pad18[0xB0 - 0x18]; s32 fB0; u8 padB4[0xD0 - 0xB4]; s32 fD0; u8 padD4[0x1E0 - 0xD4]; s32 f1E0; } CAM;
typedef struct { V3 pos; V3 dir; u8 pad18[0x6C - 0x18]; f32 f6C; u8 pad70[0x74 - 0x70]; } PT;
typedef struct { u8 pad0[0x3C]; f32 f3C[3]; u8 pad48[0x54 - 0x48]; PT p[4]; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_8016C1B8;
extern u8 D_80093A98[], D_80160530[];
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
f32 fabsf(f32);
static inline f32 dot3(f32 *a, f32 *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

void func_801491B0(CAM * P32 cam, OB * P32 o, s32 idx) {
        f32 k38_6;
    f32 d[3];
    f32 fw[3];
    MT m;
    MT m2;
    f32 r, t;
    s32 k, first;
    PT *e;

    first = 0;
    r = cam->fB0;
    if (cam->fD0 == 0) {
        return;
    }
    if (cam->f1E0 != 0) {
        return;
    }
    fw[0] = cam->ax - cam->x;
    fw[1] = cam->ay - cam->y;
    fw[2] = cam->az - cam->z;
    k38_6 = 0.75f;
    for (k = 0; k < 4; k++) {
        do {
            e = &o->p[k];
        } while (0);
        if (!(0.0f <= e->f6C)) {
            continue;
        }
        d[0] = e->pos.x - cam->x;
        d[1] = e->pos.y - cam->y;
        d[2] = e->pos.z - cam->z;
        if (!(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] < r * r)) {
            continue;
        }
        if (!(0.0f < d[0] * fw[0] + d[1] * fw[1] + d[2] * fw[2])) {
            continue;
        }
        do {
            if (!first) {
                do {
                    do {
                        first = 1;
                        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xFC357FFF; g->w1 = 0x1FFCF238; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)(D_8016C1B8 + 1024); }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x073FC000; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xFD500000; g->w1 = (u32)D_8016C1B8; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xF5500000; g->w1 = 0x07080200; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = 0x071FF200; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xF5480800; g->w1 = 0x00080200; }
                        { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = 0x0007C07C; }
                    } while (0);
                } while (0);
            }
            do {
                func_800567DC(&e->dir.x, &e->dir.y, &e->dir.z);
                func_80058294(&m, e->dir.x, e->dir.y, e->dir.z, d[0], d[1], d[2]);
            } while (0);
            do {
                do {
                        } while (0);
                func_80056C2C(&m, D_8017C7F0 + D_8017C118 * 128 + idx * 64, d[0], d[1], d[2]);
            } while (0);
            { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
            t = 1.0f - fabsf(dot3(&e->dir.x, o->f3C));
            { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (u32)(t * (t * k38_6) * 255.0f) | 0xFFFFFF00; }
            { Gfx *g = D_80173CC0++; g->w0 = 0x01004008; g->w1 = (u32)D_80160530; }
            { Gfx *g = D_80173CC0++; g->w0 = 0x06000204; g->w1 = 0x406; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        } while (0);
    }
}
