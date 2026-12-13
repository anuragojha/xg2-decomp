/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 a, b, c, d; } PS;
typedef struct {
    u8 pad0[8];
    s32 f08, f0C, f10, f14;
    u8 pad18[28];
    s32 f34;
    u8 pad38[20];
    s32 f4C, f50;
    u8 pad54[4];
    s32 f58, f5C;
    u8 pad60[8];
    PS *P32 pos;
    u8 pad6C[12];
    s32 f78, f7C;
} ST;
extern Gfx *P32 D_80173CC0;
extern ST D_80168F18;
extern u8 D_801528F0[];
s32 func_801042FC(s32, s32, s32, s32);
void func_801043B4(s32, s32, s32, s32);
void func_801044E8(s32, s32, s32);
#ifdef TARGET_PC
s32 xg2_hud_edge(void); /* port/src/ultra.cpp: widescreen, HUD at the screen edges (option) */
#define XG2_EDGE xg2_hud_edge()
#else
#define XG2_EDGE 0
#endif

void func_801054D8(void) {
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFF7F0000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD500000; g->w1 = (u32)D_801528F0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5500000; g->w1 = 0x07080200; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = 0x073430BB; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5401600; g->w1 = 0x00080200; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = 0x002BC048; }
    if (D_80168F18.f0C == 1 && D_80168F18.f14 == 1) {
        func_801042FC(D_80168F18.f58 + 1, D_80168F18.pos->a + 1, D_80168F18.pos->c + 15, 2);
    }
    if (D_80168F18.f08 == 1 && D_80168F18.f10 == 1) {
        func_801042FC(D_80168F18.f50, D_80168F18.pos->a + 35, D_80168F18.pos->c + 15, 2);
    }
    if (D_80168F18.f4C == 1) {
        func_801044E8(D_80168F18.f7C, 46 - XG2_EDGE, 16);
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF00; }
    if (D_80168F18.f34 == 1) {
        func_801043B4(D_80168F18.f5C, D_80168F18.pos->b - 45, D_80168F18.pos->d - 23, 2);
    }
    if (D_80168F18.f4C == 1) {
        func_801044E8(D_80168F18.f78, 193 + XG2_EDGE, 16);
        func_801042FC(10, 22 - XG2_EDGE, 16, 2);
    }
}