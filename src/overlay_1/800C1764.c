/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern u8 D_800B5E20[];
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void *P32 func_80061894(s32);
void func_80066574();

void func_800C1764(s32 str, s32 t, s32 mode, s32 a) {
    u8 *mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    f32 k;

    if (mode != 0) {
        k = (255 - t) * 0.0078125f;
        func_8007BA28(mtx, 0.0f, 0.0f, 0.0f, k * k * k * k + 1.0f, 32.0f, 30.0f, 0.0f);
    } else {
        k = (255 - t) * 0.00390625f;
        func_8007BA28(mtx, 0.0f, 0.0f, 0.0f, 1.0f, 32.0f - k * k * 256.0f, 30.0f, 0.0f);
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)mtx; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (t * a / 255) & 0xFF; }
    func_80066574(&D_80173CC0, D_800B5E20, 0, 0, 320, 240, func_80061894(str));
}