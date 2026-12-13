/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_80173BC4, D_8017C118, D_80091E70;
extern u8 D_80093358[];
void func_8007BCA8(void);

void func_800701C8(void) {
    if (D_80173BC4 == 2) {
        Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093358;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE9000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDF000000; g->w1 = 0; }
    func_8007BCA8();
    D_8017C118 = 0;
    D_80091E70 ^= 1;
}
