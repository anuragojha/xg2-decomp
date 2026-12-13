/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gwords;
typedef union { Gwords words; } Gfx;
typedef struct { u16 w, h; s16 ox, oy; } GL;
typedef struct { u8 pad0[8]; u16 count; u16 type; s32 paloff; s32 glyphoff; u8 pad14[4]; } FH;
extern void *P32 D_80188E20;
extern s32 D_80188E24;
extern s16 D_80188E2A;
#ifdef TARGET_PC
extern s32 D_80188E28;
#define D_80188E2A (*(s16 *)&D_80188E28) /* the word's low half: N64 +2, PC +0 */
#endif
extern u32 D_80188E2C, D_80188E30, D_80188E34, D_80188E38;
extern f32 D_80178694, D_8017869C;
void func_800608C8(Gfx *P32 *, void *, s32, s32, s32, s32, s32);
void func_80060960(Gfx *P32 *gp, s16 x, s16 y, s16 w, s16 h, s16 z, s16 s, s16 t, u32 c0, u32 c1, u32 c2, u32 c3);
void func_8006114C(Gfx *P32 *);

#define _SHIFTL(v, s, w) ((unsigned int)(((unsigned int)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define gDma0p(pkt, c, s, l) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL((c), 24, 8) | _SHIFTL((l), 0, 24); _g->words.w1 = (unsigned int)(s); }
#define gImmp1(pkt, c, p) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL((c), 24, 8); _g->words.w1 = (unsigned int)(p); }
#define gDPNoParam(pkt, cmd) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(cmd, 24, 8); _g->words.w1 = 0; }
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->words.w1 = (unsigned int)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->words.w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12)); _g->words.w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12)); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12)); _g->words.w1 = (_SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12)); }
#define gDPLoadTLUTCmd(pkt, tile, count) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xF0, 24, 8); _g->words.w1 = _SHIFTL((tile), 24, 3) | _SHIFTL((count), 14, 10); }
#define gDPLoadTLUT_pal16(pkt, pal, dram) { gDPSetTextureImage(pkt, 0, 2, 1, dram); gDPNoParam(pkt, 0xE8); gDPSetTile(pkt, 0, 0, 0, (256 + (((pal) & 0xf) * 16)), 7, 0, 0, 0, 0, 0, 0, 0); gDPNoParam(pkt, 0xE6); gDPLoadTLUTCmd(pkt, 7, 15); gDPNoParam(pkt, 0xE7); }
#define gDPLoadTLUT_pal256(pkt, dram) { gDPSetTextureImage(pkt, 0, 2, 1, dram); gDPNoParam(pkt, 0xE8); gDPSetTile(pkt, 0, 0, 0, 256, 7, 0, 0, 0, 0, 0, 0, 0); gDPNoParam(pkt, 0xE6); gDPLoadTLUTCmd(pkt, 7, 255); gDPNoParam(pkt, 0xE7); }
#define gDPSetTextureLUT(pkt, type) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xE3, 24, 8) | _SHIFTL(32 - (14) - (2), 8, 8) | _SHIFTL((2) - 1, 0, 8); _g->words.w1 = (unsigned int)(type); }
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define TXL2WORDS_4b(txls) (MAX(1, ((txls) / 16)))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPNoParam(pkt, 0xE6); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); gDPNoParam(pkt, 0xE7); gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gDPLoadTextureBlock_8b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPNoParam(pkt, 0xE6); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 1) >> 1) - 1, CALC_DXT(width, 1)); gDPNoParam(pkt, 0xE7); gDPSetTile(pkt, fmt, 1, (((width) * 1) + 7) >> 3, 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gDPLoadTextureBlock_16b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPNoParam(pkt, 0xE6); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 0) >> 0) - 1, CALC_DXT(width, 2)); gDPNoParam(pkt, 0xE7); gDPSetTile(pkt, fmt, 2, (((width) * 2) + 7) >> 3, 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gSPScisTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(MAX((s16)(xh), 0), 12, 12) | _SHIFTL(MAX((s16)(yh), 0), 0, 12)); _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((s16)(xl), 0), 12, 12) | _SHIFTL(MAX((s16)(yl), 0), 0, 12)); gImmp1(pkt, 0xE1, (_SHIFTL(((s) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)(xl) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((t) - (((yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)(yl) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); gImmp1(pkt, 0xF1, (_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); }

void func_80073480(Gfx *P32 * P32 gp, u8 * P32 font, s32 idx, s16 x, s16 y, u32 sx, u32 sy, s32 flag) {
    s32 dsdx;
    s32 dtdy;
    FH *hdr;
    GL *g;
    GL *g8;
    GL *g16;
    void *pal;
    void *tex;
    u32 i;
    s32 px, py, pw, ph;

    dsdx = 0x04000000 / sx;
    dtdy = 0x04000000 / sy;
    hdr = (FH *)(font + idx * 24);
    if (hdr->type == 4) {
        if (flag == 0) {
            pal = font + hdr->paloff + 8;
            if (pal != D_80188E20) {
                if (D_80188E20 == 0) {
                    gDPNoParam((*gp)++, 0xE7);
                    gDPSetTextureLUT((*gp)++, 0x8000);
                }
                gDPLoadTLUT_pal16((*gp)++, 0, pal);
                D_80188E20 = pal;
            }
        }
        g = (GL *)(font + hdr->glyphoff);
        for (i = 0; i < hdr->count; i++) {
            px = x + (s32)(g->ox * (f32)sx / 16384.0f);
            py = y + (s32)(g->oy * (f32)sy / 16384.0f);
            pw = (g->w * sx + 0x3FFF) >> 14;
            ph = (g->h * sy + 0x3FFF) >> 14;
            tex = g + 1;
            if (D_80188E24 != 0) {
                func_800608C8(gp, tex, 4, flag, g->w, g->h, 0);
                func_80060960(gp, px >> 2, py >> 2, pw >> 2, ph >> 2, D_80188E2A, g->w, g->h, D_80188E2C, D_80188E30, D_80188E34, D_80188E38);
            } else {
                if (flag != 0) {
                    gDPLoadTextureBlock_4b((*gp)++, tex, 4, g->w, g->h, 0, 2, 2, 0, 0, 0, 0);
                } else {
                    gDPLoadTextureBlock_4b((*gp)++, tex, 2, g->w, g->h, 0, 2, 2, 0, 0, 0, 0);
                }
                gSPScisTextureRectangle((*gp)++, px * D_80178694, py * D_8017869C, (px + pw) * D_80178694, (py + ph) * D_8017869C, 0, 0, 0, dsdx / D_80178694, dtdy / D_8017869C);
            }
            g = (GL *)((u8 *)g + (((g->w + 1) >> 1) * g->h + 8));
        }
    } else if (hdr->type == 8) {
        if (flag == 0) {
            pal = font + hdr->paloff + 8;
            if (pal != D_80188E20) {
                if (D_80188E20 == 0) {
                    gDPNoParam((*gp)++, 0xE7);
                    gDPSetTextureLUT((*gp)++, 0x8000);
                }
                gDPLoadTLUT_pal256((*gp)++, pal);
                D_80188E20 = pal;
            }
        }
        g8 = (GL *)(font + hdr->glyphoff);
        for (i = 0; i < hdr->count; i++) {
            px = x + (s32)(g8->ox * (f32)sx / 16384.0f);
            py = y + (s32)(g8->oy * (f32)sy / 16384.0f);
            pw = (g8->w * sx + 0x3FFF) >> 14;
            ph = (g8->h * sy + 0x3FFF) >> 14;
            tex = g8 + 1;
            if (D_80188E24 != 0) {
                func_800608C8(gp, tex, 8, flag, g8->w, g8->h, 0);
                func_80060960(gp, px >> 2, py >> 2, pw >> 2, ph >> 2, D_80188E2A, g8->w, g8->h, D_80188E2C, D_80188E30, D_80188E34, D_80188E38);
            } else {
                if (flag != 0) {
                    gDPLoadTextureBlock_8b((*gp)++, tex, 4, g8->w, g8->h, 0, 2, 2, 0, 0, 0, 0);
                } else {
                    gDPLoadTextureBlock_8b((*gp)++, tex, 2, g8->w, g8->h, 0, 2, 2, 0, 0, 0, 0);
                }
                gSPScisTextureRectangle((*gp)++, px * D_80178694, py * D_8017869C, (px + pw) * D_80178694, (py + ph) * D_8017869C, 0, 0, 0, dsdx / D_80178694, dtdy / D_8017869C);
            }
            g8 = (GL *)((u8 *)g8 + (g8->w * g8->h + 8));
        }
    } else if (hdr->type == 16) {
        g16 = (GL *)(font + hdr->glyphoff);
        if (D_80188E20 != 0) {
            gDPNoParam((*gp)++, 0xE7);
            gDPSetTextureLUT((*gp)++, 0);
            D_80188E20 = 0;
        }
        for (i = 0; i < hdr->count; i++) {
            px = x + (s32)(g16->ox * (f32)sx / 16384.0f);
            py = y + (s32)(g16->oy * (f32)sy / 16384.0f);
            pw = (g16->w * sx + 0x3FFF) >> 14;
            ph = (g16->h * sy + 0x3FFF) >> 14;
            tex = g16 + 1;
            if (D_80188E24 != 0) {
                func_800608C8(gp, tex, 16, flag, g16->w, g16->h, 0);
                func_80060960(gp, px >> 2, py >> 2, pw >> 2, ph >> 2, D_80188E2A, g16->w, g16->h, D_80188E2C, D_80188E30, D_80188E34, D_80188E38);
            } else {
                gDPLoadTextureBlock_16b((*gp)++, tex, 0, g16->w, g16->h, 0, 2, 2, 0, 0, 0, 0);
                gSPScisTextureRectangle((*gp)++, px * D_80178694, py * D_8017869C, (px + pw) * D_80178694, (py + ph) * D_8017869C, 0, 0, 0, dsdx / D_80178694, dtdy / D_8017869C);
            }
            g16 = (GL *)((u8 *)g16 + (g16->w * g16->h * 2 + 8));
        }
    }
    if (D_80188E24 != 0) {
        func_8006114C(gp);
    }
}
