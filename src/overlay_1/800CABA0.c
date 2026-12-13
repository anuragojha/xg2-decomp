/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 pad0[0xC]; s32 pal; s32 tex; u8 pad14[4]; } TE;
typedef struct { u16 w, h; } TH;
typedef struct { u8 pad0[0x530]; s32 w, h; } OB;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern u8 D_800E4A95, D_800E4A96, D_800E4A97;
void func_80056A90(MT *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80057884(MT *, void *);
void func_800D9EB0(OB *, s32, s32, s32, s32, s32, s32, s32);

#define _SHIFTL(v, s, w) (((u32)(v) & ((0x01 << (w)) - 1)) << (s))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void func_800CABA0(OB * P32 o, u8 * P32 base, s32 idx) {
    MT m1;
    MT m2;
    MT m3;
    u8 *mtx;
    TE *te;
    TH *th;
    u8 *pal;

    mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    func_80056A90(&m1, -160.0f, -120.0f, 0.0f);
    func_80056E5C(&m2, 0.4f, 0.45f, 0.0f);
    func_80056EA8(&m1, &m2, &m3);
    func_80057884(&m3, mtx);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)mtx; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC127ECC; g->w1 = 0xF0FFFC38; }
    te = (TE *)(base + idx * 24);
    th = (TH *)(base + te->tex);
    pal = base + te->pal + 8;
    o->w = th->w;
    o->h = th->h;
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)pal; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x073FC000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD900000; g->w1 = (u32)((u8 *)th + 8); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5900000; g->w1 = 0x07080200; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = (_SHIFTL(7, 24, 3) | (_SHIFTL(MIN((((th->w) * (th->h) + 1) >> 1) - 1, 2047), 12, 12)) | _SHIFTL(CALC_DXT(th->w, 1), 0, 12)); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5880000 | ((((th->w + 7) >> 3) & 0x1FF) << 9); g->w1 = 0x00080200; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = ((((th->w - 1) << 2) & 0xFFF) << 12) | (((th->h - 1) << 2) & 0xFFF); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80178690; }
    func_800D9EB0(o, 0, 0, 1, 0, D_800E4A97, D_800E4A96, D_800E4A95);
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD8380002; g->w1 = 64; }
}
