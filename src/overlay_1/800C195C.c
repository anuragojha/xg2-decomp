/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern f32 D_800E1F7C;
extern s32 D_800E4A48, D_800E4A4C, D_800E4A50, D_800E4A54, D_800E4A58, D_800E4A60;
extern u8 D_800B5E48[], D_80181EB0[];
void func_80065224(Gfx *P32 *);
void func_80065370(Gfx *P32 *, s32);
void func_80066574();
void func_8006541C(Gfx *P32 *);
void func_80065274(Gfx *P32 *);
void func_800C1764(s32, s32, s32, s32);
void func_80060960(Gfx *P32 *, s32, s32, s32, s32, s32, s32, s32, u32, u32, u32, u32);
void func_8006114C(Gfx *P32 *);

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void func_800C195C(s32 fade) {
    s32 a;

    if (fade != 0) {
        a = MAX(MIN(255.0f - D_800E1F7C * 2.0f, 255.0f), 0.0f);
    } else {
        a = 255;
    }
    func_80065224(&D_80173CC0);
    func_80065370(&D_80173CC0, 0);
    func_80066574(&D_80173CC0, D_800B5E48, 2, 16, 0xFFB0B090, 0xFF502010);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00100000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x0C184240; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC1219FF; g->w1 = 0xFF17FE3F; }
    if (D_800E4A48 != 0) {
        func_800C1764(D_800E4A48, D_800E4A4C, D_800E4A60, a);
    }
    func_8006541C(&D_80173CC0);
    if (D_800E4A50 != 0) {
        func_800C1764(D_800E4A50, D_800E4A54, D_800E4A60 == 0, a);
    }
    func_80065274(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)D_80181EB0; }
    if (D_800E4A58 > 0) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x00404240; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFE793C; }
        func_80060960(&D_80173CC0, 1, 36, (s16)D_800E4A58, 3, 0, 0, 0, ((a / 2) << 24) | 0x00FFFFFF, 0, 0, ((a / 2) << 24) | 0x00FFFFFF);
        func_8006114C(&D_80173CC0);
    }
}