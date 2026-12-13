/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 x, y, z, w; } P4;
typedef struct { u8 pad0[8]; s32 f8, fC, f10, f14; u8 pad18[0x44 - 0x18]; s32 f44; u8 pad48[0x54 - 0x48]; s32 f54; u8 pad58[0x68 - 0x58]; P4 *P32 f68; } HS;
typedef struct { u8 pad0[0x30C]; f32 f30C; u8 pad310[8]; f32 f318; } PL;
extern Gfx *P32 D_80173CC0;
extern HS D_80168F18;
extern s32 D_80091E74;
extern f32 D_80178694, D_8017869C;
extern u8 D_80153350[];
void func_8010438C(s32, s32, s32);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define GMAX(a, b) ((a) > (b) ? (a) : (b))
#define GMIN(a, b) ((a) < (b) ? (a) : (b))
#define FMAX0(a) ((a) >= 0 ? (a) : 0)
#define TXL2WORDS_4b(txls) GMAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE6000000; _g->w1 = 0; }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL((GMIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gDPScisFillRectangle(pkt, ulx, uly, lrx, lry) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xF6, 24, 8) | _SHIFTL(FMAX0(lrx), 14, 10) | _SHIFTL(FMAX0(lry), 2, 10)); _g->w1 = (_SHIFTL(FMAX0(ulx), 14, 10) | _SHIFTL(FMAX0(uly), 2, 10)); }

void func_801049EC(PL * P32 p) {
    f32 a, b;

    gDPLoadTextureBlock_4b(D_80173CC0++, D_80153350, 2, 48, 27, 0, 2, 2, 0, 0, 0, 0);
    if (D_80168F18.fC == 1 && D_80168F18.f14 == 1) {
        func_8010438C(D_80168F18.f68->x, D_80168F18.f68->z, 1);
    }
    if (D_80168F18.f8 == 1) {
        if (D_80168F18.f10 == 1) {
            func_8010438C(D_80168F18.f68->x + 34, D_80168F18.f68->z, 0);
        } else {
            func_8010438C(D_80168F18.f68->x + 42, D_80168F18.f68->z, D_80168F18.f54);
        }
    }
    func_8010438C(D_80168F18.f68->y - 16, D_80168F18.f68->w - 4, 8);
    if (D_80168F18.f44 == 0) {
        a = p->f30C * 0.2f;
        b = p->f318 * 0.2f;
        func_8010438C(D_80168F18.f68->x, D_80168F18.f68->w - 19, 6);
        func_8010438C(D_80168F18.f68->x, D_80168F18.f68->w - 9, 7);
        gDPPipeSync(D_80173CC0++);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFDFAFD; }
        if (5.0f < a) {
            Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0x007FFF00;
        } else if (D_80091E74 & 8) {
            Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFF000000;
        } else {
            Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF00;
        }
        gDPScisFillRectangle(D_80173CC0++, (D_80168F18.f68->x + 10) * D_80178694, (D_80168F18.f68->w - 17) * D_8017869C, ((D_80168F18.f68->x + 10) + a) * D_80178694, (D_80168F18.f68->w - 15) * D_8017869C);
        gDPPipeSync(D_80173CC0++);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0x7FFF0000; }
        gDPScisFillRectangle(D_80173CC0++, (D_80168F18.f68->x + 10) * D_80178694, (D_80168F18.f68->w - 7) * D_8017869C, ((D_80168F18.f68->x + 10) + b) * D_80178694, (D_80168F18.f68->w - 5) * D_8017869C);
        gDPPipeSync(D_80173CC0++);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF00; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC119A23; g->w1 = 0xFF37FFFF; }
    }
}
