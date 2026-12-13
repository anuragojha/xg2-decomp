/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad[4]; s32 f4; } TS;
extern Gfx *P32 D_80173CC0;
extern TS *P32 D_800E46B0[];
extern s32 D_800E46B8, D_80182E88;
extern u16 D_800E1B68[], D_800E46E0;
extern u8 D_80182078[], D_80181EB0[], D_800B59C0[], D_800B59C8[];
void func_80073368(Gfx *P32 *);
void func_800733A8(G *P32 *gfx);
s32 func_800639B0(u16 i);
void func_80074E6C(Gfx *P32 *, void *, s32, s32, s32, s32);
void func_80065224(G *P32 *a0);
void func_80065370(Gfx *P32 *, s32);
s32 func_80066574(s32 arg0, u8 *fmt, ...);
u16 func_80065560(u16 *s);
void func_80065274(G *P32 *a0);

void func_800BE5A0(void) {
    u8 *str;
    Gfx *P32 *gp;
    s32 t, a, x, i;
    s32 d;
    u16 c;
    u16 buf[2];

    t = D_800E46B0[D_800E46B8]->f4 - 250;
    if (t < 0) {
        t = 0;
    }
    if (t <= 0) {
        return;
    }
    func_80073368(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504A50; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = ((t * 8 < 256) ? t * 8 : 255) | 0xFFFFFF00; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 4; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xEE000000; g->w1 = 0x3FFF0000; }
    func_80074E6C(&D_80173CC0, func_800639B0(D_800E46E0), 0, 1024, 288, 0x10000);
    func_800733A8(&D_80173CC0);
    func_80065224(&D_80173CC0);
    func_80065370(&D_80173CC0, 0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504A50; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0xFFFFFFFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FCFFFF; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)D_80182078; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)D_80181EB0; }
    func_80066574(&D_80173CC0, D_800B59C0, 13, 3, 0x00808080, 0x00404040);
    x = (320 - func_80065560(D_800E1B68)) / 2 - 12;
    for (i = 0; D_800E1B68[i] != 0; i++) {
        c = D_800E1B68[i];
        d = t - i;
        gp = &D_80173CC0;
        do {
            str = D_800B59C8;
            buf[1] = 0;
            buf[0] = c;
        } while (0);
        a = d * 12;
        if (a > 0) {
            if (a >= 256) {
                a = 255;
            }
            func_80066574(gp, str, a, x, 148, 1, 1, buf);
        }
        x += func_80065560(buf) + D_80182E88;
    }
    func_80065274(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001D00; g->w1 = 0; }
}