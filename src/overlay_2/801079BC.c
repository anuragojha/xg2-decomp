/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 x, y, z, w; } P4;
typedef struct { u8 u, v, w, h; } RC;
typedef struct { u8 pad0[0x10]; s32 f10, f14; u8 pad18[0x2C - 0x18]; s32 f2C; u8 pad30[4]; s32 f34; u8 pad38[4]; s32 f3C, f40, f44, f48, f4C; u8 pad50[0x68 - 0x50]; P4 *P32 f68; s32 f6C; } HS;
typedef struct { u8 pad0[0x2E4]; s32 f2E4; s16 f2E8[1]; } OB;
extern Gfx *P32 D_80173CC0;
extern HS D_80168F18;
extern s32 D_80158A20, D_8016BE54;
extern u8 D_801541E0[], D_80154200[], D_80154BB0[], D_80154610[], D_80157D60[], D_80157D80[];
extern u8 D_80157820[], D_80157840[], D_80158100[], D_80158120[], D_80158290[], D_801582B0[], D_80158530[], D_80158550[];
void func_801029D4(s32, s32, RC *);
void func_80102E40(void *, s32, s32, u32, u32);
#ifdef TARGET_PC
s32 xg2_hud_edge(void); /* port/src/ultra.cpp: widescreen, HUD at the screen edges (option) */
#define XG2_EDGE xg2_hud_edge()
#else
#define XG2_EDGE 0
#endif

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define GMAX(a, b) ((a) > (b) ? (a) : (b))
#define GMIN(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS_4b(txls) GMAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE6000000; _g->w1 = 0; }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPTileSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE8000000; _g->w1 = 0; }
#define gDPLoadTLUTCmd(pkt, tile, count) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF0, 24, 8); _g->w1 = _SHIFTL((tile), 24, 3) | _SHIFTL((count), 14, 10); }
#define gDPLoadTLUT_pal16(pkt, pal, dram) { gDPSetTextureImage(pkt, 0, 2, 1, dram); gDPTileSync(pkt); gDPSetTile(pkt, 0, 0, 0, (256 + (((pal) & 0xf) * 16)), 7, 0, 0, 0, 0, 0, 0, 0); gDPLoadSync(pkt); gDPLoadTLUTCmd(pkt, 7, 15); gDPPipeSync(pkt); }
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL((GMIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }

void func_801079BC(OB * P32 p) {
    RC r;
    s32 i, y, n, x;

    gDPPipeSync(D_80173CC0++);
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (D_80158A20 / 3) & 0xFF; }
    gDPLoadTLUT_pal16(D_80173CC0++, 0, D_801541E0);
    gDPLoadTextureBlock_4b(D_80173CC0++, D_80154200, 2, 80, 26, 0, 2, 2, 0, 0, 0, 0);
    if (D_80168F18.f34 == 1) {
        r.w = 48;
        r.h = 24;
        r.u = 32;
        r.v = 0;
        func_801029D4(D_80168F18.f68->y - 46, D_80168F18.f68->w - 24, &r);
    }
    if (D_80168F18.f14 == 1) {
        r.v = 0;
        r.u = 0;
        r.w = 32;
        r.h = 24;
        func_801029D4(D_80168F18.f68->x, D_80168F18.f68->z + 12, &r);
    }
    if (D_80168F18.f10 == 1) {
        r.v = 0;
        r.u = 0;
        r.w = 32;
        r.h = 24;
        func_801029D4(D_80168F18.f68->x + 34, D_80168F18.f68->z + 12, &r);
    }
    if (D_80168F18.f40 == 1) {
        func_80102E40(D_80154BB0, D_80168F18.f68->y - 99, D_80168F18.f68->w - 36, 80, 30);
    }
    if (D_80168F18.f44 == 1) {
        func_80102E40(D_80154610, D_80168F18.f68->x + 14, D_80168F18.f68->w - 36, 96, 30);
    }
    if (D_80168F18.f2C == 1) {
        gDPLoadTLUT_pal16(D_80173CC0++, 0, D_80157D60);
        func_80102E40(D_80157D80, 278 + XG2_EDGE, 64, 16, 112);
    }
    if (D_80168F18.f3C == 1 && D_80168F18.f6C == 0) {
        gDPLoadTLUT_pal16(D_80173CC0++, 0, D_80157820);
        gDPLoadTextureBlock_4b(D_80173CC0++, D_80157840, 2, 32, 32, 0, 2, 2, 0, 0, 0, 0);
        y = D_80168F18.f68->z + 85;
        r.v = 0;
        r.u = 0;
        r.w = 32;
        r.h = 32;
        for (i = 0; i < p->f2E4; i++) {
            if (p->f2E8[i] != -1) {
                func_801029D4(D_80168F18.f68->x - 3, y, &r);
            }
            y += 24;
        }
    }
    if (D_80168F18.f48 == 1) {
        gDPLoadTLUT_pal16(D_80173CC0++, 0, D_80158100);
        gDPLoadTextureBlock_4b(D_80173CC0++, D_80158120, 2, 48, 15, 0, 2, 2, 0, 0, 0, 0);
        r.w = 48;
        r.h = 15;
        r.u = 0;
        r.v = 0;
        func_801029D4(D_80168F18.f68->x - 1, D_80168F18.f68->z + 12, &r);
    }
    if (D_80168F18.f4C == 1) {
        gDPLoadTLUT_pal16(D_80173CC0++, 0, D_80158290);
        gDPLoadTextureBlock_4b(D_80173CC0++, D_801582B0, 2, 80, 16, 0, 2, 2, 0, 0, 0, 0);
        r.w = 80;
        r.h = 16;
        r.u = 0;
        r.v = 0;
        func_801029D4(124, 205, &r);
    }
    gDPPipeSync(D_80173CC0++);
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (u8)D_80158A20; }
    if (D_80168F18.f4C == 1) {
        if (D_8016BE54 >= 8) n = 7; else n = D_8016BE54;
        gDPLoadTLUT_pal16(D_80173CC0++, 0, D_80158530);
        gDPLoadTextureBlock_4b(D_80173CC0++, D_80158550, 2, 16, 8, 0, 2, 2, 0, 0, 0, 0);
        r.h = 8;
        r.w = 8;
        r.v = 0;
        r.u = 0;
        x = 128;
        for (i = 0; i < n; i++) {
            func_801029D4(x, 209, &r);
            x += 9;
        }
    }
}
