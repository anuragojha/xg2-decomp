/* CC_FLAGS: -fforce-addr */ typedef struct {
    u32 w0, w1;
}
Gfx;
typedef struct {
    s32 x, y, w, h;
    f32 sx, sy, cx, cy;
}
VW;
typedef struct {
    u8 pad0[0x1E4];
    s32 f1E4;
    u8 pad1E8[0x228 - 0x1E8];
}
PL;
extern Gfx *P32 D_80173CC0;
extern f32 D_80178694, D_8017869C;
extern VW D_8017C968[];
extern PL D_80090EA0[];
f32 func_800A78A8(f32, f32);
#ifdef TARGET_PC
f32 xg2_wide_factor(void); /* port/src/ultra.cpp: picture width / 4:3 width (1 at 4:3) */
#endif
#define MAX(a, b) ((a) <= (b) ? (b) : (a))
#define GMAX(a, b) ((a) > (b) ? (a) : (b))
#define GMIN(a, b) ((a) < (b) ? (a) : (b))
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX_TXL(a, b) GMAX(a, b)
#define TXL2WORDS_4b(txls) GMAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE6000000; _g->w1 = 0; }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL((GMIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (u32)(p0); }
#define gSPScisTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(GMAX((s16)(xh), 0), 12, 12) | _SHIFTL(GMAX((s16)(yh), 0), 0, 12)); _g->w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(GMAX((s16)(xl), 0), 12, 12) | _SHIFTL(GMAX((s16)(yl), 0), 0, 12)); gImmp1(pkt, 0xE1, (_SHIFTL(((s) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (GMAX((((s16)(xl) * (s16)(dsdx)) >> 7), 0)) : (GMIN((((s16)(xl) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((t) - (((yl) < 0) ? (((s16)(dtdy) < 0) ? (GMAX((((s16)(yl) * (s16)(dtdy)) >> 7), 0)) : (GMIN((((s16)(yl) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); gImmp1(pkt, 0xF1, (_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); }
void func_800A78E8(f32 k, u8 * P32 tex, f32 cx, f32 cy, s32 alpha, s32 w, s32 h, s32 idx) {
    f32 dx, dy, x, y;
    f32 y_c45;
    Gfx * g;
    dx = cx - cx * k;
    do {
        dy = cy - cy * k;
        if (D_80090EA0[idx].f1E4 != 0) {
            x = D_8017C968[idx].cx - dx * D_8017C968[idx].sx;
        } else {
            x = D_8017C968[idx].cx + dx * D_8017C968[idx].sx;
        }
        y = D_8017C968[idx].cy - dy * D_8017C968[idx].sy;
        if (x < D_8017C968[idx].x - 24 || D_8017C968[idx].x + D_8017C968[idx].w + 24 < x || y < D_8017C968[idx].y - 24 || D_8017C968[idx].y + D_8017C968[idx].h + 24 < y) {
            return;
        }
        alpha = MAX(0.0f, 96.0f - func_800A78A8(dx, dy) * 80.0f) * alpha * 0.00390625f;
#ifdef TARGET_PC
        /* widescreen: x comes from the game's 3D view, which the port widens to the whole screen, but this
           rectangle is flat 2D, which stays in the 4:3 middle; move it out from the centre to match the 3D */
        x = 160.0f + (x - 160.0f) * xg2_wide_factor();
#endif
        gDPPipeSync(D_80173CC0++);
        {
            g = D_80173CC0++;
            g->w0 = 0xFA000000;
            g->w1 = alpha | 0xFFFFFF00;
        }
        gDPLoadTextureBlock_4b(D_80173CC0++, tex, 2, w, h, 0, 2, 2, 0, 0, 0, 0);
        y_c45 = y;
#ifdef TARGET_PC
        {   /* as below, but x is not clipped at 0: left of the 4:3 area is still on screen in widescreen (the
               renderer reads the rectangle's x as signed there) */
            s32 xl = (s32)((x - w / 2) * (D_80178694 * 4.0f)), xh = (s32)((x + w / 2) * (D_80178694 * 4.0f));
            s32 yl = (s32)((y_c45 - w / 2) * (D_8017869C * 4.0f)), yh = (s32)((y_c45 + h / 2) * (D_8017869C * 4.0f));
            s16 dsdx = 1024.0f / D_80178694, dtdy = 1024.0f / D_8017869C;
            s32 t = yl < 0 ? -GMIN((yl * dtdy) >> 7, 0) : 0;
            g = D_80173CC0++;
            g->w0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(GMAX(yh, 0), 0, 12);
            g->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(GMAX(yl, 0), 0, 12);
            gImmp1(D_80173CC0++, 0xE1, _SHIFTL(0, 16, 16) | _SHIFTL(t, 0, 16));
            gImmp1(D_80173CC0++, 0xF1, _SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16));
        }
#else
        gSPScisTextureRectangle(D_80173CC0++, (x - w / 2) * (D_80178694 * 4.0f), (y_c45 - w / 2) * (D_8017869C * 4.0f), (x + w / 2) * (D_80178694 * 4.0f), (y_c45 + h / 2) * (D_8017869C * 4.0f), 0, 0, 0, 1024.0f / D_80178694, 1024.0f / D_8017869C);
#endif
    } while (0);
}
