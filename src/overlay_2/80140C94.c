/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } CAM;
typedef struct { u8 a[8]; u8 l[7][16]; } L7;
typedef struct { L7 lt[2]; u8 padF0[0x108 - 0xF0]; MT m[3]; u8 pad1C8[0x240 - 0x1C8]; f32 f240, f244, f248, f24C, f250, f254; u8 pad258[0x27E - 0x258]; s16 f27E; u8 pad280[2]; s16 f282, f284; u8 pad286[0x298 - 0x286]; f32 x, y, z; Gfx *P32 f2A4; } OB;
typedef struct { u8 pad0[0xE8]; u8 *P32 fE8, *P32 fEC; } TX;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u32 D_80093B08;
extern u8 D_80160320[], D_80160350[], D_80093A98[];
extern TX D_801747D0;
extern u32 *P32 D_8017CA50[];
void func_800EE224(L7 *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);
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
#define gDPLoadMultiBlock_4b(pkt, timg, tmem, rtile, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, tmem, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), tmem, rtile, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, rtile, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }

void func_80140C94(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m;
    f32 ax, ay, az, bx, by, bz;

    o->f2A4 = D_80178690;
    func_800EE224(o->lt, o->x, o->y, o->z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 168; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)o->lt[idx].l[0]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)o->lt[idx].l[1]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080C0A; g->w1 = (u32)o->lt[idx].l[2]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080F0A; g->w1 = (u32)o->lt[idx].l[3]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08120A; g->w1 = (u32)o->lt[idx].l[4]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08150A; g->w1 = (u32)o->lt[idx].l[5]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08180A; g->w1 = (u32)o->lt[idx].l[6]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC081B0A; g->w1 = (u32)o->lt[idx].a; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_80093B08; }
    gSPDisplayList(D_80173CC0++, D_80160320);
    ax = o->f240 - cam->x;
    ay = o->f244 - cam->y;
    az = o->f248 - cam->z;
    bx = o->f24C - cam->x;
    by = o->f250 - cam->y;
    bz = o->f254 - cam->z;
    func_80056C2C(&o->m[0], D_8017C7F0 + D_8017C118 * 128 + idx * 64, ax, ay, az);
    func_80056C2C(&o->m[0], D_8017C7F0 + (D_8017C118 * 128 + 128) + idx * 64, bx, by, bz);
    if (o->f27E != 0) {
        func_80056C2C(&o->m[1], D_8017C7F0 + (D_8017C118 * 128 + 256) + idx * 64, ax, ay, az);
        func_80056C2C(&o->m[2], D_8017C7F0 + (D_8017C118 * 128 + 384) + idx * 64, bx, by, bz);
    }
    gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + idx * 64, 3);
    gSPDisplayList(D_80173CC0++, D_8017CA50[24][1]);
    gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + idx * 64, 3);
    gSPDisplayList(D_80173CC0++, D_8017CA50[24][2]);
    if (o->f27E != 0) {
        gSPDisplayList(D_80178690++, D_80093A98);
        gSPDisplayList(D_80178690++, D_80160350);
        gDPLoadTextureBlock_4b(D_80178690++, D_801747D0.fE8, 4, 32, 32, 0, 0, 0, 5, 5, 0, 0);
        gDPLoadMultiBlock_4b(D_80178690++, D_801747D0.fEC, 256, 1, 4, 128, 32, 0, 1, 1, 7, 5, 0, 0);
        gDPSetTileSize(D_80178690++, 0, -o->f282, 0, 0, 0);
        gDPSetTileSize(D_80178690++, 1, 0, o->f284, 0, 0);
        gSPMatrix(D_80178690++, D_8017C7F0 + D_8017C118++ * 128 + idx * 64, 3);
        gSPDisplayList(D_80178690++, D_8017CA50[24][3]);
        gSPMatrix(D_80178690++, D_8017C7F0 + D_8017C118++ * 128 + idx * 64, 3);
        gSPDisplayList(D_80178690++, D_8017CA50[24][4]);
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}