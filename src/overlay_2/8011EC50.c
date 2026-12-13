/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } CAM;
typedef struct { u8 a[8]; u8 l[7][16]; } L7;
typedef struct { u8 pad0[0x7C]; f32 f7C; s32 f80; } EX;
typedef struct { u8 pad0[0xC]; f32 x, y, z; Gfx *P32 f18; u8 pad1C[0x28 - 0x1C]; L7 lt[2]; u8 pad118[0x130 - 0x118]; MT m[2]; u8 pad1B0[0x4F0 - 0x1B0]; u8 *P32 f4F0; u8 pad4F4[0x530 - 0x4F4]; s32 f530; u8 pad534[0x550 - 0x534]; EX ex; } OB;
typedef struct { u8 pad0[0xF8]; u8 *P32 fF8, *P32 fFC; } TX;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u32 D_80093B08;
extern u8 D_8015BBD0[], D_8015C1E8[], D_80093A98[];
extern TX D_801747D0;
extern u32 *P32 D_8017CA50[];
f32 func_801251C8(u8 *, OB *, CAM *, s32 *);
void func_800F1B64(void *, void *);
void func_800EE224(L7 *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE6000000; _g->w1 = 0; }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPLoadTileGeneric(pkt, c, tile, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadTextureTile_4b(pkt, timg, fmt, width, height, uls, ult, lrs, lrt, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 1, ((width) >> 1), timg); gDPSetTile(pkt, fmt, 1, (((((lrs) - (uls) + 1) >> 1) + 7) >> 3), 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadTileGeneric(pkt, 0xF4, 7, (uls) << 1, (ult) << 2, (lrs) << 1, (lrt) << 2); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, (((((lrs) - (uls) + 1) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadTileGeneric(pkt, 0xF2, 0, (uls) << 2, (ult) << 2, (lrs) << 2, (lrt) << 2); }
#define GMAX(a, b) ((a) > (b) ? (a) : (b))
#define GMIN(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS_4b(txls) GMAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL((GMIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadMultiBlock_4b(pkt, timg, tmem, rtile, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, tmem, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), tmem, rtile, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, rtile, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }

void func_8011EC50(CAM * P32 cam, OB * P32 b, s32 idx) {
    OB *o = b;
    MT m;
    u8 *src = o->f4F0;
    s32 ids[2] = { 0, 1 };
    s32 alpha;
    EX *e;
    Gfx *g;
    f32 k, x, y, z;
    s32 i;

    o->f18 = D_80178690;
    k = func_801251C8(src, o, cam, &alpha);
    e = &o->ex;
    if (k != 0.0f) {
        switch (o->f530) {
        case 1:
        case 6:
        case 7:
            g = D_80178690;
            break;
        default:
            g = D_80173CC0++;
            break;
        }
        func_800F1B64(o->lt, src + 944);
        func_800EE224(o->lt, o->x, o->y, o->z);
        { Gfx *_g = g++; _g->w0 = 0xDB020000; _g->w1 = 168; }
        { Gfx *_g = g++; _g->w0 = 0xDC08060A; _g->w1 = (u32)o->lt[idx].l[0]; }
        { Gfx *_g = g++; _g->w0 = 0xDC08090A; _g->w1 = (u32)o->lt[idx].l[1]; }
        { Gfx *_g = g++; _g->w0 = 0xDC080C0A; _g->w1 = (u32)o->lt[idx].l[2]; }
        { Gfx *_g = g++; _g->w0 = 0xDC080F0A; _g->w1 = (u32)o->lt[idx].l[3]; }
        { Gfx *_g = g++; _g->w0 = 0xDC08120A; _g->w1 = (u32)o->lt[idx].l[4]; }
        { Gfx *_g = g++; _g->w0 = 0xDC08150A; _g->w1 = (u32)o->lt[idx].l[5]; }
        { Gfx *_g = g++; _g->w0 = 0xDC08180A; _g->w1 = (u32)o->lt[idx].l[6]; }
        { Gfx *_g = g++; _g->w0 = 0xDC081B0A; _g->w1 = (u32)o->lt[idx].a; }
        { Gfx *_g = g++; _g->w0 = 0xDE000000; _g->w1 = D_80093B08; }
        gSPDisplayList(g++, D_8015BBD0);
        if (alpha == 255) {
            { Gfx *_g = g++; _g->w0 = 0xE200001C; _g->w1 = 0xC8113038; }
        }
        gDPSetPrimColor(g++, 0, 0, 255, 255, 255, alpha);
        x = o->x - cam->x;
        y = o->y - cam->y;
        z = o->z - cam->z;
        for (i = 0; i < 2; i++) {
            func_80056C2C(&o->m[i], D_8017C7F0 + (D_8017C118 + i) * 128 + idx * 64, x, y, z);
        }
        for (i = 0; i < 2; i++) {
            gSPMatrix(g++, D_8017C7F0 + D_8017C118++ * 128 + idx * 64, 3);
            gSPDisplayList(g++, D_8017CA50[25][ids[i]]);
        }
        if (e->f80 == 1 && o->f530 == 4) {
            alpha = k * 128.0f;
            gSPMatrix(D_80178690++, D_8017C7F0 + (D_8017C118 * 128 - 256) + idx * 64, 3);
            gSPDisplayList(D_80178690++, D_80093A98);
            gSPDisplayList(D_80178690++, D_8015C1E8);
            gDPLoadTextureTile_4b(D_80178690++, D_801747D0.fF8, 4, 32, 32, 0, 0, 31, 31, 0, 0, 0, 5, 5, 0, 0);
            gDPLoadMultiBlock_4b(D_80178690++, D_801747D0.fFC, 256, 1, 4, 32, 32, 0, 1, 1, 5, 5, 0, 0);
            { Gfx *_g = D_80178690++; _g->w0 = 0xFA000000; _g->w1 = alpha | 0xFFFFFF00; }
            gDPSetTileSize(D_80178690++, 1, 0, e->f7C, 0, 0);
            gSPDisplayList(D_80178690++, D_8017CA50[25][2]);
        }
        switch (o->f530) {
        case 1:
        case 6:
        case 7:
            D_80178690 = g;
            break;
        default:
            D_80173CC0 = g;
            break;
        }
    }
    { Gfx *_g = D_80178690++; _g->w0 = 0xDF000000; _g->w1 = 0; }
}