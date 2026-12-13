/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[12]; s32 fC; u8 pad10[16]; } IT;
extern Gfx *P32 D_80173CC0;
extern u16 D_800E410C;
extern s32 D_800E6DF0, D_800E6DE4;
IT *P32 func_800639B0(u16);
void func_80060960(Gfx *P32 *, s32, s32, s32, s32, s32, s32, s32, u32, u32, u32, u32);
void func_8006114C(Gfx *P32 *);
void func_800D73C4(IT *, s32, s32, s32);

void func_800D7EBC(void) {
    IT *list = func_800639B0(D_800E410C);
    s32 i;

    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00404240; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFE793C; }
    func_80060960(&D_80173CC0, 32, 212, 128, 14, 0, 0, 0,
                  ((D_800E6DF0 * 128 / 255) << 24) | 0x00E0C080, ((D_800E6DF0 * 96 / 255) << 24) | 0x00A040B0,
                  ((D_800E6DF0 * 96 / 255) << 24) | 0x00A040B0, ((D_800E6DF0 * 128 / 255) << 24) | 0x00E0C080);
    func_80060960(&D_80173CC0, 160, 212, 128, 14, 0, 0, 0,
                  ((D_800E6DF0 * 96 / 255) << 24) | 0x00A040B0, ((D_800E6DF0 * 64 / 255) << 24) | 0x00601010,
                  ((D_800E6DF0 * 64 / 255) << 24) | 0x00601010, ((D_800E6DF0 * 96 / 255) << 24) | 0x00A040B0);
    func_8006114C(&D_80173CC0);
    for (i = 0; i < D_800E6DE4; i++) {
        if (list[i].fC >= 0) {
            func_800D73C4(&list[i], 1, D_800E6DF0, 0);
        }
    }
}