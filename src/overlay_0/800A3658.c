/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[10]; u8 c[3]; u8 f0D; u8 pad0E[46]; f32 f3C; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_8018D630;
extern u8 *P32 D_8017C7F0;
extern u32 D_8018D6DC;
void func_8007B4B4(void *, f32, f32, f32);

void func_800A3658(OB * P32 o) {
    s32 v;
    f32 s;

    if (o->f3C <= 0.0f) {
        return;
    }
    if ((s8)o->f0D >= 0) {
        v = o->f0D;
    } else {
        v = o->f0D - 255;
    }
    s = v;
    s = D_8018D630 * s * 0.0625f;
    func_8007B4B4(D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64, s, -s * 0.125f, s * 0.0625f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184DD8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFB3FF; g->w1 = 0xFFFDFE38; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (o->c[0] << 24) | (o->c[1] << 16) | (o->c[2] << 8) | ((u32)o->f3C & 0xFF); }
    if (D_8018D6DC != 0) {
        Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8018D6DC;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0xC8103078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC127FFF; g->w1 = 0xFFFFF238; }
}