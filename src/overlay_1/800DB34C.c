/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[0x5A]; u16 f5A; u8 pad5C[0x8E - 0x5C]; u16 f8E; } MN;
extern Gfx *P32 D_80173CC0;
extern MN D_800E4140;
void func_80060960(Gfx *P32 *, s16, s16, s16, s16, s16, s16, s16, u32, u32, u32, u32);
void func_8006114C(Gfx *P32 *);

#define SEL2(a, b, c) ((D_800E4140.f8E & 4) ? (!(D_800E4140.f5A & 4) ? (b) : (a)) : (c))
#define SEL(a, b, c) ((D_800E4140.f8E & 4) ? ((D_800E4140.f5A & 4) ? (a) : (b)) : (c))

void func_800DB34C(s32 a) {
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00404240; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFE793C; }
    func_80060960(&D_80173CC0, 53, 50, 213, SEL(112, 142, 157), 0, 0, 0, (a << 24) | 0x101010, (a << 24) | 0x505050, (a << 24) | 0x909090, (a << 24) | 0x606060);
    func_80060960(&D_80173CC0, 53, 50, 213, 1, 0, 0, 0, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF);
    func_80060960(&D_80173CC0, 53, SEL2(161, 191, 206), 213, 1, 0, 0, 0, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF);
    func_80060960(&D_80173CC0, 53, 51, 1, SEL(110, 140, 155), 0, 0, 0, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF);
    func_80060960(&D_80173CC0, 265, 51, 1, SEL(110, 140, 155), 0, 0, 0, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF, (a << 24) | 0xFFFFFF);
    func_80060960(&D_80173CC0, 51, 48, 217, 2, 0, 0, 0, (a / 2) << 24, (a / 2) << 24, (a / 2) << 24, (a / 2) << 24);
    func_80060960(&D_80173CC0, 51, SEL2(162, 192, 207), 217, 2, 0, 0, 0, (a / 2) << 24, (a / 2) << 24, (a / 2) << 24, (a / 2) << 24);
    func_80060960(&D_80173CC0, 51, 50, 2, SEL(112, 142, 157), 0, 0, 0, (a / 2) << 24, (a / 2) << 24, (a / 2) << 24, (a / 2) << 24);
    func_80060960(&D_80173CC0, 266, 50, 2, SEL(112, 142, 157), 0, 0, 0, (a / 2) << 24, (a / 2) << 24, (a / 2) << 24, (a / 2) << 24);
    func_8006114C(&D_80173CC0);
}
