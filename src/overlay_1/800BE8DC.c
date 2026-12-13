/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad[4]; s32 f4; } TS;
extern Gfx *P32 D_80173CC0;
extern TS *P32 D_800E46B0[];
extern s32 D_800E46B8, D_80182E88;
extern u16 D_800E1B90[];
extern u8 D_80182078[], D_80181EB0[], D_800B59CC[], D_800B59D4[], D_800B59C0[], D_800B59C8[];
void func_80065224(G *P32 *a0);
void func_80065370(Gfx *P32 *, s32);
s32 func_80066574(s32 arg0, u8 *fmt, ...);
u16 func_80065560(u16 *s);
void func_80065274(G *P32 *a0);

void func_800BE8DC(void) {
    u8 *str;
    Gfx *P32 *gp;
    s32 t, a, x, i;
    s32 a_44;
    u16 buf[2];
    u8 *fmt;

    t = D_800E46B0[D_800E46B8]->f4 - 100;
    if (t < 0) {
        t = 0;
    }
    if (t <= 0) {
        return;
    }
    func_80065224(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504A50; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0x6FFF0000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0xFFFFFFFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FCFFFF; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)D_80182078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)D_80181EB0; }
    fmt = D_800B59CC;
    a = t * 12;
    if (a >= 256) {
        a = 255;
    }
    func_80066574(&D_80173CC0, fmt, 5, 0x00808080, a, 216, 85, 1, 1, D_800B59D4);
    func_80065370(&D_80173CC0, 0);
    func_80066574(&D_80173CC0, D_800B59C0, 13, 2, 0x00808080, 0x00404040);
    x = (320 - func_80065560(D_800E1B90)) / 2 - 13;
    for (i = 0; D_800E1B90[i] != 0; i++) {
        gp = &D_80173CC0;
        do {
            str = D_800B59C8;
            buf[0] = D_800E1B90[i];
            buf[1] = 0;
        } while (0);
        a_44 = (t - i) * 16;
        if (a_44 > 0) {
            if (a_44 >= 256) {
                a_44 = 255;
            }
            func_80066574(gp, str, a_44, x, 150, 1, 1, buf);
        }
        x += func_80065560(buf) + D_80182E88;
    }
    func_80065274(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
}