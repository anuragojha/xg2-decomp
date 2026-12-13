/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { void *P32 key; u16 id; u8 *P32 tex; } CE;
typedef struct { u8 a[8]; u8 l[3][16]; } L3;
typedef struct { u8 l[2][16]; } LA;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_800E4A98, D_80092B5C;
extern u8 *P32 D_8017C7F0;
extern u16 D_800E49A4;
extern CE D_800E49E8[8];
extern L3 D_800E1F90;
extern LA D_8017C1B0;
u8 *P32 func_800639B0(u16);
void func_80063878(u16);
s32 func_800639FC(void *);
u16 func_800DA8E8(s32, s32);
f32 func_8007B5A8(f32);
f32 func_80079DB8(f32);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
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
#define gDPLoadTLUTCmd(pkt, tile, count) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF0, 24, 8); _g->w1 = _SHIFTL((tile), 24, 3) | _SHIFTL((count), 14, 10); }
#define gDPTileSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE8000000; _g->w1 = 0; }
#define gDPLoadTLUT_pal256(pkt, dram) { gDPSetTextureImage(pkt, 0, 2, 1, dram); gDPTileSync(pkt); gDPSetTile(pkt, 0, 0, 0, 256, 7, 0, 0, 0, 0, 0, 0, 0); gDPLoadSync(pkt); gDPLoadTLUTCmd(pkt, 7, 255); gDPPipeSync(pkt); }
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_800C1BE4(void * P32 key) {
    MT m;
    CE tmp;
    u8 *tex;
    u8 *mtx;
    s32 i, j;
    f32 t;

    tex = func_800639B0(D_800E49A4);
    mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    for (i = 0; i < 8; i++) {
        if (D_800E49E8[i].key == key) {
            break;
        }
    }
    if (i < 8) {
        if (i > 0) {
            tmp = D_800E49E8[i];
            for (j = i; j > 0; j--) {
                D_800E49E8[j] = D_800E49E8[j - 1];
            }
            D_800E49E8[0] = tmp;
        }
    } else {
        if (D_800E49E8[7].id != 0) {
            func_80063878(D_800E49E8[7].id);
        }
        for (i = 7; i > 0; i--) {
            D_800E49E8[i] = D_800E49E8[i - 1];
        }
        D_800E49E8[0].key = key;
        D_800E49E8[0].id = func_800DA8E8(func_800639FC(key), 0);
        D_800E49E8[0].tex = func_800639B0(D_800E49E8[0].id);
    }
    t = (255 - D_800E4A98) * 0.003921569f;
    t = t * t;
    func_8007BA28(mtx, func_8007B5A8(D_80092B5C * 0.011111111f) * 10.0f + 180.0f, D_80092B5C, func_80079DB8(D_80092B5C * 0.016666668f) * 10.0f, 0.09f, 310.0f - t * 30.0f, t * 20.0f + 20.0f, t * 120.0f + 256.0f);
    RAW(0xDA380003, (u32)mtx);
    if (D_800E4A98 < 255) {
        RAW(0xD9FFFFFF, 0x400);
        RAW(0xFCFFFFFF, 0xFFFFFDFE);
        RAW(0xE200001C, 0x5F5A3078);
        RAW(0xDE000000, (u32)D_800E49E8[0].tex);
        gDPPipeSync(D_80173CC0++);
        RAW(0xE200001C, 0x00504DD8);
    } else {
        RAW(0xE200001C, 0x00442078);
    }
    RAW(0xFC127E24, 0xFFFFFBFD);
    RAW(0xFB000000, _SHIFTL(D_800E4A98, 0, 8) | 0xFFFFFF00);
    RAW(0xD9FFFFFF, 0x00060000);
    RAW(0xD7000002, 0x08000800);
    RAW(0xDB020000, 72);
    RAW(0xDC08060A, (u32)D_800E1F90.l[0]);
    RAW(0xDC08090A, (u32)D_800E1F90.l[1]);
    RAW(0xDC080C0A, (u32)D_800E1F90.l[2]);
    RAW(0xDC080F0A, (u32)D_800E1F90.a);
    func_8007A6D8(&m, &D_8017C1B0, 160.0f, 60.0f, -406.0f, 250.0f, 60.0f, 0.0f, 0.0f, -1.0f, 0.0f);
    RAW(0xDC08000A, (u32)D_8017C1B0.l[0]);
    RAW(0xDC08030A, (u32)D_8017C1B0.l[1]);
    gDPLoadTLUT_pal256(D_80173CC0++, tex + 1024);
    gDPLoadTextureBlock(D_80173CC0++, tex, 2, 1, 2, 1, 1, 1, 1, 32, 32, 0, 0, 0, 5, 5, 0, 0);
    RAW(0xDE000000, (u32)D_800E49E8[0].tex);
    gDPPipeSync(D_80173CC0++);
    RAW(0xD9FBFFFF, 0);
    RAW(0xD7000002, 0xFFFFFFFF);
}