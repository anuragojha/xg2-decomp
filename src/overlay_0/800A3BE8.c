/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_8018D630;
extern u8 *P32 D_8017C7F0;
extern u16 D_800E6990[];
extern char D_80096A2C[];
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void func_80065224(Gfx *P32 *);
void func_80065370(Gfx *P32 *, s32);
void func_80066574();
void func_80065274(Gfx *P32 *);
void func_80060960(Gfx *P32 *, s32, s32, s32, s32, s32, s32, s32, u32, u32, u32, u32);
void func_8006114C(Gfx *P32 *);

#define MAX(a, b) ((a) <= (b) ? (b) : (a))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))

void func_800A3BE8(void) {
    s32 t;
    u32 c;
    u32 col;
    u32 col2;

    if (D_800E6990[0] == 0) {
        return;
    }
    func_8007BA28(D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64, -90.0f, 0.0f, 0.0f, 0.65f, -10.0f, -7.0f, 4.0f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64); }
    func_80065224(&D_80173CC0);
    func_80065370(&D_80173CC0, 0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504E50; }
    t = MAX(MIN((D_8018D630 - 465) * 2, 255), 0);
    c = t / 2 + 128;
    col = c | (c << 8) | (c << 16) | 0xFF000000;
    func_80066574(&D_80173CC0, D_80096A2C, 0, 16, col, 0xFF808080, t, 0, -64, 1, 240, D_800E6990);
    func_80065274(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00504DD8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFE793C; }
    col2 = col | (col << 8) | (col << 16) | (t << 24);
    func_80060960(&D_80173CC0, -96, -44, 96, 2, 0, 0, 0, 0x00906050, col2, col2, 0x00906050);
    func_80060960(&D_80173CC0, 0, -44, 96, 2, 0, 0, 0, col2, 0x00906050, 0x00906050, col2);
    func_80060960(&D_80173CC0, -96, 28, 96, 2, 0, 0, 0, 0x00906050, col2, col2, 0x00906050);
    func_80060960(&D_80173CC0, 0, 28, 96, 2, 0, 0, 0, col2, 0x00906050, 0x00906050, col2);
    func_8006114C(&D_80173CC0);
}
