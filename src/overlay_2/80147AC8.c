/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; u8 pad0C[0x1E0 - 0xC]; s32 f1E0; } CAM;
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0x48 - 0x18]; f32 f48, f4C, f50; u8 pad54[0xC]; f32 f60, f64, f68; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u32 D_80093B08;
extern u8 D_801604F8[];
extern u32 *P32 D_8016C1AC;
f32 func_8007B5A8(f32);
void func_800567DC(f32 *, f32 *, f32 *);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(MT *, void *, f32, f32, f32);
void func_80056980(MT *, f32);
void func_80057884(MT *, void *);

void func_80147AC8(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m1;
    MT m2;
    MT m3;
    f32 v[3];
    f32 a;

    if (cam->f1E0 != 0) {
        return;
    }
    a = func_8007B5A8(D_80091E74 * 0.05263158f) * 15.0f;
    v[0] = o->f60 - o->x;
    v[1] = o->f64 - o->y;
    v[2] = o->f68 - o->z;
    func_800567DC(&v[0], &v[1], &v[2]);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00020000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 24; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)(D_801604F8 + 8); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)D_801604F8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238; }
    func_80056E5C(&m1, 0.15f, 0.15f, 0.15f);
    func_80058294(&m2, v[0], v[1], v[2], o->f48, o->f4C, o->f50);
    func_80056EA8(&m1, &m2, &m3);
    func_80056C2C(&m3, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8016C1AC[0]; }
    func_80056980(&m1, a);
    func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8016C1AC[1]; }
    func_80056980(&m1, -a);
    func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64);
    { Gfx *g = D_80173CC0++; g->w0 = 0xD8380002; g->w1 = 64; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8016C1AC[2]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
}
