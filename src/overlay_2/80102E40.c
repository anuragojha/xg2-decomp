/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern f32 D_80178694, D_8017869C;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE6000000; _g->w1 = 0; }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPLoadTileGeneric(pkt, c, tile, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadTextureTile(pkt, timg, fmt, siz, width, height, uls, ult, lrs, lrt, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, siz, width, timg); gDPSetTile(pkt, fmt, siz, (((((lrs) - (uls) + 1) * 1) + 7) >> 3), 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadTileGeneric(pkt, 0xF4, 7, (uls) << 2, (ult) << 2, (lrs) << 2, (lrt) << 2); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, siz, (((((lrs) - (uls) + 1) * 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadTileGeneric(pkt, 0xF2, 0, (uls) << 2, (ult) << 2, (lrs) << 2, (lrt) << 2); }
#define gDPLoadTextureTile_4b(pkt, timg, fmt, width, height, uls, ult, lrs, lrt, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 1, ((width) >> 1), timg); gDPSetTile(pkt, fmt, 1, (((((lrs) - (uls) + 1) >> 1) + 7) >> 3), 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadTileGeneric(pkt, 0xF4, 7, (uls) << 1, (ult) << 2, (lrs) << 1, (lrt) << 2); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, (((((lrs) - (uls) + 1) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadTileGeneric(pkt, 0xF2, 0, (uls) << 2, (ult) << 2, (lrs) << 2, (lrt) << 2); }
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (u32)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); gImmp1(pkt, 0xE1, (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))); gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

void func_80102E40(u8 * P32 tex, s32 x, s32 y, u32 w, u32 h) {
    u32 rows, rem;
    s32 n, i, sz;
    s32 x0, x1, y0, y1;

    sz = w * h / 2;
    if (sz > 2048) {
        rows = 2048 / (w / 2);
        n = h / rows;
        rem = h - rows * n;
    } else {
        rows = h;
        n = 1;
        rem = 0;
    }
    for (i = 0; i < n; i++) {
        gDPLoadTextureTile_4b(D_80173CC0++, tex, 2, w, rows, 0, 0, w - 1, rows - 1, 0, 2, 2, 0, 0, 0, 0);
        x0 = x * 4;
        x1 = (x + w) * 4;
        y0 = y * 4;
        y1 = (y + rows) * 4;
        gSPTextureRectangle(D_80173CC0++, x0 * D_80178694, y0 * D_8017869C, x1 * D_80178694, y1 * D_8017869C, 0, 0, 0, 1024.0f / D_80178694, 1024.0f / D_8017869C);
        y += rows;
        tex += w / 2 * rows;
    }
    if (rem != 0) {
        gDPLoadTextureTile_4b(D_80173CC0++, tex, 2, w, rem, 0, 0, w - 1, rem - 1, 0, 2, 2, 0, 0, 0, 0);
        x0 = x * 4;
        y0 = y * 4;
        x1 = (x + w) * 4;
        y1 = (y + rem) * 4;
        gSPTextureRectangle(D_80173CC0++, x0 * D_80178694, y0 * D_8017869C, x1 * D_80178694, y1 * D_8017869C, 0, 0, 0, 1024.0f / D_80178694, 1024.0f / D_8017869C);
    }
}
