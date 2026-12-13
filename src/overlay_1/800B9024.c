/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern u16 D_800E4674, D_800E4676;
void func_80073368(Gfx *P32 *);
void func_800733A8(Gfx *P32 *);
void *P32 func_800639B0(u16);
void func_80074E6C(Gfx *P32 *, void *, s32, s32, s32, s32);

void func_800B9024(s32 ch, f32 x, f32 y, s32 a) {
    func_80073368(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504240; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = a | 0xFFFFFF00; }
    if (ch >= 13) {
        func_80074E6C(&D_80173CC0, func_800639B0(D_800E4676), ch - 13, (s16)((x + 160.0f - 70.0f) * 4.0f), (s16)((y + 120.0f - 13.0f) * 4.0f), 0xAAAA);
    } else {
        func_80074E6C(&D_80173CC0, func_800639B0(D_800E4674), ch, (s16)((x + 160.0f - 70.0f) * 4.0f), (s16)((y + 120.0f - 13.0f) * 4.0f), 0xAAAA);
    }
    func_800733A8(&D_80173CC0);
}