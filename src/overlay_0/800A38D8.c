/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { u8 pad0[10]; u8 c[3]; u8 f0D; u8 pad0E[6]; f32 f14; u8 pad18[36]; f32 f3C; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_8018D630;
extern u8 *P32 D_8017C7F0;
extern u32 D_8018D6D8;
f32 func_8007B5A8(f32);
f32 func_80079DB8(f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, void *);

void func_800A38D8(OB * P32 o) {
    MT m;
    MT m2;
    s32 v;
    f32 a, s, c;

    if (o->f3C <= 0.0f) {
        return;
    }
    if ((s8)o->f0D >= 0) {
        v = o->f0D;
    } else {
        v = o->f0D - 255;
    }
    {
        f32 t = v;
        t = D_8018D630 * t / 16.0f;
        a = t * 0.017453294f;
    }
    s = func_8007B5A8(a);
    c = func_80079DB8(a);
    func_80058294(&m, s * 0.5f - (o->f14 - 1.0f), c * 0.5f, 1.0f, 0.0f, 1.0f, 0.0f);
    func_80056ADC(&m, &m2, s * 2048.0f, c * 2048.0f, 0.0f);
    func_80057884(&m2, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C1849D8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFEFA38; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (o->c[0] << 24) | (o->c[1] << 16) | (o->c[2] << 8) | ((u32)o->f3C & 0xFF); }
    if (D_8018D6D8 != 0) {
        Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8018D6D8;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238; }
}