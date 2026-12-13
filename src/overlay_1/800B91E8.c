/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[0x1108]; s32 f1108; u8 pad110C[0x16D8 - 0x110C]; s32 f16D8; } GS;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_80092B5C;
extern u8 *P32 D_8017C7F0;
extern s32 D_800E4AA0[];
extern f32 D_800E1598[];
extern u16 D_800E4678[];
extern u8 D_800E15D0[];
extern GS D_80182EA8;
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void *P32 func_800639B0(s32);
s32 func_800AE614(void *);
void func_800AE674(s32, void *, s32, s32);

void func_800B91E8(s32 idx, s32 unused, s32 fade) {
    u8 *mtx;
    f32 r;
    void *s;
    u32 c;

    mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    r = D_800E1598[D_800E4AA0[idx] % 13];
    if (D_800E4AA0[idx] >= 13) {
        func_8007BA28(mtx, 90.0f, 0.0f, 180.0f, r * 0.095f, 0.0f, 0.0f, 0.0f);
    } else if (D_80182EA8.f16D8 == 5 || (D_80182EA8.f16D8 == 11 && D_80182EA8.f1108 >= 3)) {
        func_8007BA28(mtx, 90.0f, 0.0f, 180.0f, r * 0.05f, 28.0f, 0.0f, 0.0f);
    } else {
        func_8007BA28(mtx, 90.0f, 0.0f, 180.0f, r * 0.065f, 24.0f, 0.0f, 0.0f);
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)mtx; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00100000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00020400; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 48; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)(D_800E15D0 + 8); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)(D_800E15D0 + 24); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080C0A; g->w1 = (u32)D_800E15D0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C192078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC127E03; g->w1 = 0xFF0FF3FF; }
    c = ~fade & 0xFF;
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (c << 24) | (c << 16) | (c << 8) | 0xFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    s = func_800639B0(D_800E4678[D_800E4AA0[idx] % 13]);
    func_800AE674(D_800E4AA0[idx] % 13, s, ((D_80092B5C / 2) % func_800AE614(func_800639B0(D_800E4678[D_800E4AA0[idx] % 13]))) << 8, idx);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00100000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FDFFFF; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0xFFFFFFFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD8380002; g->w1 = 64; }
}
