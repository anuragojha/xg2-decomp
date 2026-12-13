/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 pad0[0x60]; s32 f60; u8 pad64[0x78 - 0x64]; } EN;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_80092B5C, D_800E462C;
extern u8 *P32 D_8017C7F0;
extern u16 D_800E466C, D_800E466E;
extern EN D_800E4448[];
extern f32 D_800E4638[];
extern u8 D_800E1080[];
u8 *P32 func_800639B0(u16);
void func_8007B55C(MT *, f32, f32, f32);
void func_8007B820(MT *, f32, f32, f32);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void func_8007AC38(MT *, MT *, void *);
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE6000000; _g->w1 = 0; }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadTextureBlock(pkt, timg, fmt, siz, sizlb, incr, shft, bytes, lineb, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, sizlb, 1, timg); gDPSetTile(pkt, fmt, sizlb, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + incr) >> shft) - 1, CALC_DXT(width, bytes)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, siz, ((((width) * lineb) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define CMAX(a, b) ((a) <= (b) ? (b) : (a))
#define CMIN(a, b) ((a) <= (b) ? (a) : (b))
#define gDPSetEnvColor(pkt, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xFB000000; _g->w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }
#define gDPLoadMultiBlock(pkt, timg, tmem, rtile, fmt, siz, sizlb, incr, shft, bytes, lineb, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, sizlb, 1, timg); gDPSetTile(pkt, fmt, sizlb, 0, tmem, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + incr) >> shft) - 1, CALC_DXT(width, bytes)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, siz, ((((width) * lineb) + 7) >> 3), tmem, rtile, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, rtile, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }

void func_800B766C(s32 a, s32 b, s32 idx) {
    MT mA, mB;
    u8 *m1, *m2;
    u8 *t1, *t2;
    s32 t, c;

    m1 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m2 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    t1 = func_800639B0(D_800E466C);
    t2 = func_800639B0(D_800E466E);
    if (D_800E4448[idx].f60 != 0) {
        t = D_80092B5C - D_800E4448[idx].f60;
        if (t >= 85) {
            D_800E4448[idx].f60 = 0;
            c = t = 0;
        } else {
            c = CMAX(CMIN(255 - t * 3, 255), 0);
            t = c * c * c / 131072 + 128;
        }
    } else {
        c = t = 0;
    }
    func_8007BA28(m1, 180.0f, 0.0f, 0.0f, 0.188f, 0.0f, 0.0f, 0.0f);
    if (D_800E462C == 0) {
        func_8007B55C(&mA, 1.0f, 1.0f, -1.0f);
        func_8007B820(&mB, 0.0f, 0.0f, -21.0f);
        func_8007AC38(&mA, &mB, m2);
    }
    gDPPipeSync(D_80173CC0++);
    RAW(0xE3000A01, 0x00100000);
    RAW(0xD7000002, 0x80008000);
    RAW(0xE3001001, 0);
    RAW(0xE200001C, 0x0C1849D8);
    RAW(0xFCFF97FF, 0xFF16A43F);
    RAW(0xE3001801, 128);
    gDPLoadTextureBlock(D_80173CC0++, t1, 4, 1, 2, 1, 1, 1, 1, 32, 32, 0, 0, 0, 5, 5, 0, 1);
    gDPLoadMultiBlock(D_80173CC0++, t2, 256, 1, 4, 1, 2, 1, 1, 1, 1, 32, 32, 0, 0, 0, 5, 5, 0, 0);
    gDPSetTileSize(D_80173CC0++, 0, 0, t, 0, 0);
    gDPSetTileSize(D_80173CC0++, 1, (CMAX(CMIN(b / 2, 64), -64) + 4) + D_800E4638[idx] * 0.35555556f, 0, 0, 0);
    gDPSetEnvColor(D_80173CC0++, 0xB0, 0xE0, 0xFF, a / 4 + a * c / 512);
    gDPSetPrimColor(D_80173CC0++, 0, 0, 0, 0, 0, c * 7 / 8);
    RAW(0xDA380000, (u32)m1);
    RAW(0xDE000000, (u32)D_800E1080);
    if (D_800E462C == 0) {
        RAW(0xD9FFFFFF, 512);
        RAW(0xD9FFFBFF, 0);
        gDPPipeSync(D_80173CC0++);
        gDPSetEnvColor(D_80173CC0++, 0xB0, 0xE0, 0xFF, a / 8 + a * c / 512);
        gDPSetPrimColor(D_80173CC0++, 0, 0, 0, 0, 0, c * 7 / 8);
        RAW(0xDA380001, (u32)m2);
        RAW(0xDE000000, (u32)D_800E1080);
        RAW(0xD9FFFFFF, 1024);
        RAW(0xD9FFFDFF, 0);
    }
    RAW(0xD8380002, 64);
    gDPPipeSync(D_80173CC0++);
    RAW(0xE3001801, 0);
    RAW(0xD7000002, 0xFFFFFFFF);
}