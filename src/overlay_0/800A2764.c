/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z, lx, ly, lz; } CAM;
typedef struct { u8 pad0[0x14]; f32 f14, f18, f1C, f20; f32 a[3]; f32 b[3]; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_800B3328, D_80091FCC;
extern u8 *P32 D_8017C7F0;
extern CAM *P32 D_8018D610;
extern void *P32 D_8018D614, *P32 D_8018D618;
extern f32 D_8018D634, D_8018D638, D_8018D63C;
extern u8 D_80093A98[], D_800B4DD0[], D_800B53C0[], D_800B4040[];
void func_8009F020(f32, f32, f32, f32, f32, f32, f32 *, f32 *, f32 *);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, void *);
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
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_800A2764(OB * P32 o, f32 p1, f32 p2, f32 p3, f32 p4, s32 r, s32 g, s32 b, s32 a) {
    MT m1, m2, m3;
    f32 c[3];
    f32 u[3];
    f32 v[3];
    f32 x, y, z;

    u[0] = o->a[0];
    u[1] = o->a[1];
    u[2] = o->a[2];
    v[0] = o->b[0];
    v[1] = o->b[1];
    v[2] = o->b[2];
    if (D_800B3328 != 0) {
        x = -o->f18 - D_8018D634 + D_8018D610->x;
        y = -o->f20 - D_8018D638 + D_8018D610->y;
        z = -o->f1C - D_8018D63C + D_8018D610->z;
        if (D_80091FCC != 0) {
            u[0] = -u[0];
            v[0] = -v[0];
            x = -x;
        }
    } else {
        x = -o->f18;
        y = -o->f20;
        z = -o->f1C;
    }
    x += u[0] * p3 * o->f14;
    y += u[2] * p3 * o->f14;
    z += u[1] * p3 * o->f14;
    x += v[0] * p2 * o->f14;
    y += v[2] * p2 * o->f14;
    z += v[1] * p2 * o->f14;
    func_8009F020(u[0], u[1], u[2], v[0], v[1], v[2], &c[0], &c[1], &c[2]);
    x += c[0] * p1 * o->f14;
    y += c[2] * p1 * o->f14;
    z += c[1] * p1 * o->f14;
    func_80056E5C(&m1, p4 * o->f14, p4 * o->f14, p4 * o->f14);
    func_80058294(&m2, D_8018D610->x - D_8018D610->lx, D_8018D610->y - D_8018D610->ly, D_8018D610->z - D_8018D610->lz, x - D_8018D610->x, y - D_8018D610->y, z - D_8018D610->z);
    func_80056EA8(&m1, &m2, &m3);
    func_80056ADC(&m3, &m2, x - D_8018D610->x, y - D_8018D610->y, z - D_8018D610->z);
    func_80057884(&m2, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
    if (D_800B3328 == 0) {
        gSPMatrix(D_80173CC0++, D_8018D618, 7);
    }
    gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64, 3);
    gDPSetPrimColor(D_80173CC0++, 0, 0, r, g, b, a);
    gSPDisplayList(D_80173CC0++, D_80093A98);
    RAW(0xFC6117FF, 0x3FFDFE38);
    RAW(0xE200001C, 0xC81049D8);
    RAW(0xE3001001, 0);
    gDPLoadTextureTile_4b(D_80173CC0++, D_800B4DD0, 4, 32, 32, 0, 0, 31, 31, 0, 0, 0, 5, 5, 0, 0);
    gDPLoadMultiBlock_4b(D_80173CC0++, D_800B53C0, 256, 1, 4, 32, 32, 0, 0, 0, 5, 5, 0, 0);
    gSPDisplayList(D_80173CC0++, D_800B4040);
    gDPPipeSync(D_80173CC0++);
    RAW(0xD9FFFFFF, 0x00020400);
    RAW(0xE200001C, 0xC8103078);
    RAW(0xFC127FFF, 0xFFFFF238);
    RAW(0xE3001001, 0x8000);
    RAW(0xD7000002, 0x80008000);
    if (D_800B3328 == 0) {
        gSPMatrix(D_80173CC0++, D_8018D614, 7);
    }
}