/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_800E655C;
extern u16 D_800E655A;
void func_80073368(Gfx *P32 *);
void func_800733A8(Gfx *P32 *);
void *P32 func_800639B0(u16);
void func_80074E6C(Gfx *P32 *, void *, s32, s32, s32, s32);

void func_800D2518(void) {
    if (D_800E655C > 0) {
        func_80073368(&D_80173CC0);
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504240; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (D_800E655C & 0xFF) | 0xC0C0C000; }
        func_80074E6C(&D_80173CC0, func_800639B0(D_800E655A), 0, 1040, 704, 0x10000);
        func_80074E6C(&D_80173CC0, func_800639B0(D_800E655A), 1, 1040, 704, 0x10000);
        func_800733A8(&D_80173CC0);
    }
}