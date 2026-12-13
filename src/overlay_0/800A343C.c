/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[4]; s16 f4; u8 pad6[90]; s32 f60, f64; } XX;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_800B3320;
extern u8 *P32 D_8017C7F0;
s32 func_800A194C(XX *);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
s32 func_800A1030(s32);
void func_800AE674(s32, s32, s32, s32);

void func_800A343C(XX * P32 a) {
    u8 *mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    s32 n, r;

    if (func_800A194C(a) == 0) {
        return;
    }
    func_8007BA28(mtx, 180.0f, 180.0f, 0.0f, 0.2f, 0.0f, 0.0f, 0.0f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)mtx; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00020400; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00552078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC127E24; g->w1 = 0xFFFFF3F9; }
    if (a->f4 == 24) {
        n = D_800B3320 % 13;
    } else {
        n = a->f4 - 25;
    }
    if (a->f60 != 0) {
        r = func_800A1030(a->f60);
        if (r == 0) {
            goto end;
        }
        func_800AE674(n, r, a->f64, -1);
    } else {
        func_800AE674(n, 5, 0, -1);
    }
end:
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00100000; }
}