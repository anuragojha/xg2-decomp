/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 col[3], pad3, colc[3], pad7; s8 dir[3], padB; u8 padC[4]; } LT;
typedef struct { u8 col[3], pad3, colc[3], pad7; LT l[7]; } L7;
typedef struct { u8 c[3]; f32 sp, ph; } LS;
typedef struct FN { void *P32 (*P32 fn)(void *, struct FN *, s32, s32, s32); } FN;
typedef struct { s32 n; f32 y, s; } ST;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_800E4A98, D_80092B5C, D_800E4C7C;
extern u8 *P32 D_8017C7F0;
extern u16 D_800E49A4;
extern f32 D_800E1F78, D_800E48B0, D_800E4978;
extern FN *P32 D_800E1F68;
extern L7 D_800E47D8;
extern LS D_800E3648[5];
extern ST D_800E4998;
extern u8 D_800E3108[];
u8 *P32 func_800639B0(u16);
void func_800C1BE4(void *);
f32 func_8007B5A8(f32);
f32 func_80079DB8(f32);
void func_8007B55C(MT *, f32, f32, f32);
void func_8007BA28(MT *, f32, f32, f32, f32, f32, f32, f32);
void func_8007AC38(MT *, MT *, void *);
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
#define gDPSetEnvColor(pkt, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xFB000000; _g->w1 = (_SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8)); }

void func_800C249C(void * P32 p) {
    MT m1, m2;
    u8 *tex;
    u8 *mtx;
    void *r;
    LT *l;
    LS *s;
    s32 i;

    tex = func_800639B0(D_800E49A4);
    mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    if (D_800E4998.n > 0) {
        D_800E4A98 = D_800E4C7C * D_800E1F78 * D_800E4998.n * 0.003921569f;
        r = PC_FN(D_800E1F68->fn)(p, D_800E1F68, 3, 0, 0);
        if (r != 0) {
            func_800C1BE4(r);
        }
        D_800E47D8.col[0] = D_800E47D8.colc[0] = 0;
        D_800E47D8.col[1] = D_800E47D8.colc[1] = 0;
        D_800E47D8.col[2] = D_800E47D8.colc[2] = 0;
        D_800E47D8.l[0].col[0] = D_800E47D8.l[0].colc[0] = 150;
        D_800E47D8.l[0].col[1] = D_800E47D8.l[0].colc[1] = 0;
        D_800E47D8.l[0].col[2] = D_800E47D8.l[0].colc[2] = 150;
        D_800E47D8.l[0].dir[0] = 90;
        D_800E47D8.l[0].dir[1] = 90;
        D_800E47D8.l[0].dir[2] = 0;
        D_800E47D8.l[1].col[0] = D_800E47D8.l[1].colc[0] = 50;
        D_800E47D8.l[1].col[1] = D_800E47D8.l[1].colc[1] = 150;
        D_800E47D8.l[1].col[2] = D_800E47D8.l[1].colc[2] = 150;
        D_800E47D8.l[1].dir[0] = 0;
        D_800E47D8.l[1].dir[1] = -127;
        D_800E47D8.l[1].dir[2] = 0;
        for (i = 0; i < 5; i++) {
            D_800E47D8.l[i + 2].col[0] = D_800E47D8.l[i + 2].colc[0] = D_800E3648[i].c[0];
            D_800E47D8.l[i + 2].col[1] = D_800E47D8.l[i + 2].colc[1] = D_800E3648[i].c[1];
            D_800E47D8.l[i + 2].col[2] = D_800E47D8.l[i + 2].colc[2] = D_800E3648[i].c[2];
            D_800E47D8.l[i + 2].dir[0] = 0;
            D_800E47D8.l[i + 2].dir[1] = func_8007B5A8(D_80092B5C * D_800E3648[i].sp + D_800E3648[i].ph) * 127.0f;
            D_800E47D8.l[i + 2].dir[2] = func_80079DB8(D_80092B5C * D_800E3648[i].sp + D_800E3648[i].ph) * 127.0f;
        }
        func_8007B55C(&m1, D_800E4998.s, 1.0f, D_800E4998.s);
        func_8007BA28(&m2, 0.0f, 180.0f, D_800E4998.y + -120.0f, 0.3f, 140.0f, 120.0f, 0.0f);
        func_8007AC38(&m1, &m2, mtx);
        RAW(0xDA380003, (u32)mtx);
        RAW(0xE3000A01, 0x00100000);
        RAW(0xE200001C, 0x0C1841C8);
        RAW(0xFC114A04, 0xFFFFFFF8);
        RAW(0xE3001001, 0x8000);
        RAW(0xE3001801, 128);
        RAW(0xD7000002, 0x80008000);
        RAW(0xD9FFFFFF, 0x00020400);
        gDPSetEnvColor(D_80173CC0++, 0, 0, 0, D_800E4998.n);
        RAW(0xDB020000, 168);
        RAW(0xDC08060A, (u32)&D_800E47D8.l[0]);
        RAW(0xDC08090A, (u32)&D_800E47D8.l[1]);
        RAW(0xDC080C0A, (u32)&D_800E47D8.l[2]);
        RAW(0xDC080F0A, (u32)&D_800E47D8.l[3]);
        RAW(0xDC08120A, (u32)&D_800E47D8.l[4]);
        RAW(0xDC08150A, (u32)&D_800E47D8.l[5]);
        RAW(0xDC08180A, (u32)&D_800E47D8.l[6]);
        RAW(0xDC081B0A, (u32)&D_800E47D8);
        gDPLoadTLUT_pal256(D_80173CC0++, tex + 1024);
        gDPLoadTextureBlock(D_80173CC0++, tex, 2, 1, 2, 1, 1, 1, 1, 32, 32, 0, 0, 0, 5, 5, 0, 0);
        gDPSetTile(D_80173CC0++, 2, 1, 4, 0, 1, 0, 0, 5, 1, 0, 5, 1);
        gDPSetTileSize(D_80173CC0++, 0, (D_80092B5C & 0x1FF) / 4 + (D_800E48B0 + D_800E4978) * 0.35555556f, -(D_80092B5C & 0x7F), 0, 0);
        gDPSetTileSize(D_80173CC0++, 1, -(D_80092B5C & 0x1FF) / 4 - (D_800E48B0 + D_800E4978) * 0.35555556f, -(D_80092B5C & 0xFF) / 2, 0, 0);
        RAW(0xDE000000, (u32)D_800E3108);
        gDPPipeSync(D_80173CC0++);
        RAW(0xD7000002, 0xFFFFFFFF);
        RAW(0xE3001801, 64);
        RAW(0xD9FDFFFF, 0);
    }
}