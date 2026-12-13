/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gwords;
typedef union { Gwords words; } Gfx;
typedef struct { u8 w, h, base, pad; void *P32 tex; } SPR;
extern s32 D_80182E80, D_80182E6C, D_80182E7C, D_801823F8, D_80182404;
extern SPR *P32 D_801823F4;
extern s16 D_80182E7A, D_80182E9A;
extern s32 D_80182E98;
#ifdef TARGET_PC
extern s32 D_80182E78;
#define D_80182E7A (*(s16 *)&D_80182E78) /* the word's low half: N64 +2, PC +0 */
extern s32 D_80182E98;
#define D_80182E9A (*(s16 *)&D_80182E98) /* the word's low half: N64 +2, PC +0 */
#endif
extern f32 D_80178694, D_8017869C;
void func_800608C8(Gfx *P32 *, void *, u8, u8, u16, u16, u16);
void func_80060960(Gfx *P32 *gp, s16 x, s16 y, s16 w, s16 h, s16 z, s16 s, s16 t, u32 c0, u32 c1, u32 c2, u32 c3);
void func_8006114C(Gfx *P32 *);

#define _SHIFTL(v, s, w) ((unsigned int)(((unsigned int)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define gImmp1(pkt, c, p) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL((c), 24, 8); _g->words.w1 = (unsigned int)(p); }
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->words.w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }
#define gSPScisTextureRectangle(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(MAX((s16)(xh), 0), 12, 12) | _SHIFTL(MAX((s16)(yh), 0), 0, 12)); _g->words.w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((s16)(xl), 0), 12, 12) | _SHIFTL(MAX((s16)(yl), 0), 0, 12)); gImmp1(pkt, 0xE1, (_SHIFTL(((s) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)(xl) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((t) - (((yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)(yl) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); gImmp1(pkt, 0xF1, (_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); }
#define TXL2WORDS_4b(txls) (MAX(1, ((txls) / 16)))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(0, 0, 12); _g->words.w1 = (unsigned int)(timg); } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(0, 9, 9) | _SHIFTL(0, 0, 9); _g->words.w1 = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xE6, 24, 8); _g->words.w1 = 0; } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xF3, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12)); _g->words.w1 = (_SHIFTL(7, 24, 3) | _SHIFTL((MIN((((width) * (height) + 3) >> 2) - 1, 2047)), 12, 12) | _SHIFTL(CALC_DXT_4b(width), 0, 12)); } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xE7, 24, 8); _g->words.w1 = 0; } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(0, 19, 2) | _SHIFTL(((((width) >> 1) + 7) >> 3), 9, 9) | _SHIFTL(0, 0, 9); _g->words.w1 = _SHIFTL(0, 24, 3) | _SHIFTL(pal, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); } { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(0xF2, 24, 8) | _SHIFTL((0), 12, 12) | _SHIFTL((0), 0, 12)); _g->words.w1 = (_SHIFTL(0, 24, 3) | _SHIFTL((((width) - 1) << 2), 12, 12) | _SHIFTL((((height) - 1) << 2), 0, 12)); } }

u16 func_8006421C(Gfx *P32 * P32 gp, SPR * P32 spr, u32 scale, s16 x, s16 y, u32 col) {
    u16 w;
    u16 h;
    s16 base;
    u32 lo;
    u32 pal;
    u32 c1, c2;

    pal = col >> 28;
    w = (spr->w * scale) >> 16;
    h = (spr->h * scale) >> 16;
    base = (spr->base * scale) >> 16;
    lo = 0x04000000 / scale;
    if (!(x >= -320 && x <= 640 && y >= -240 && y <= 480)) {
        return w;
    }
    {
        if (D_80182E80 != 0) {
            c1 = col | 0xFF000000;
            c2 = (D_80182E6C != 0xFF00FF) ? D_80182E6C | 0xFF000000 : c1;
            if (D_801823F4 != spr || D_80182404 != pal) {
                func_800608C8(gp, spr->tex, 4, 0, (spr->w + 15) & ~15, spr->h, pal & 0xFF);
                D_801823F4 = spr;
                D_80182404 = pal & 0xFF;
            }
            if (D_80182E7C != 0) {
                func_80060960(gp, x + D_80182E9A, (y - base) + D_80182E9A, w, h, D_80182E7A, spr->w, spr->h, 0x80000000, 0x80000000, 0x80000000, 0x80000000);
                func_8006114C(gp);
            }
            func_80060960(gp, x, y - base, w, h, D_80182E7A, spr->w, spr->h, c1, c1, c2, c2);
            if (D_80182E7C != 0) {
                func_8006114C(gp);
            }
        } else {
            if (D_801823F4 != spr || D_80182404 != pal) {
                gDPLoadTextureBlock_4b((*gp)++, spr->tex, 2, (spr->w + 15) & 0xFFF0, spr->h, pal, 2, 2, 0, 0, 0, 0);
                D_801823F4 = spr;
                D_80182404 = pal;
            }
            if (D_80182E7C != 0) {
                gDPSetPrimColor((*gp)++, 0, 0, 0, 0, 0, 128);
                gSPScisTextureRectangle((*gp)++, (s32)(((x + D_80182E98) * 4) * D_80178694), (s32)((((y - base) + D_80182E98) * 4) * D_8017869C), (s32)(((x + (s16)w - 1) * 4) * D_80178694), (s32)((((y - base) + (s16)h - 1) * 4) * D_8017869C), 0, 8, 0, (s16)(lo / D_80178694), (s16)(lo / D_8017869C));
                gDPSetPrimColor((*gp)++, 0, 0, col & 0xFF, (col >> 8) & 0xFF, (col >> 16) & 0xFF, 255);
            } else if (D_801823F8 != col) {
                gDPSetPrimColor((*gp)++, 0, 0, col & 0xFF, (col >> 8) & 0xFF, (col >> 16) & 0xFF, 255);
                D_801823F8 = col;
            }
            gSPScisTextureRectangle((*gp)++, (s32)((x * 4) * D_80178694), (s32)(((y - base) * 4) * D_8017869C), (s32)(((x + (s16)w - 1) * 4) * D_80178694), (s32)((((y - base) + (s16)h - 1) * 4) * D_8017869C), 0, 8, 0, (s16)(lo / D_80178694), (s16)(lo / D_8017869C));
        }
    }
    return w;
}
