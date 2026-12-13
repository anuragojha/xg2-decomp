/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { u8 a[8]; u8 l[1][16]; } LT1;
typedef struct { u8 pad0[12]; f32 x, y, z; u8 pad18[72]; f32 f60, f64, f68, f6C, f70, f74; } OB;
typedef struct { f32 x, y, z; u8 padC[468]; s32 f1E0; } CM;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u32 D_8016C1A8;
extern LT1 D_801604F8;
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(MT *, void *, f32, f32, f32);

void func_80147620(CM * P32 cam, OB * P32 o, s32 k) {
    MT m1;
    MT m2;
    MT m3;

    if (cam->f1E0 != 0) {
        return;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00020000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 24; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)D_801604F8.l[0]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)D_801604F8.a; }
    func_80056E5C(&m1, 0.75f, 0.75f, 0.75f);
    func_80058294(&m2, -o->f60, -o->f64, -o->f68, o->f6C, o->f70, o->f74);
    func_80056EA8(&m1, &m2, &m3);
    func_80056C2C(&m3, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8016C1A8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
}