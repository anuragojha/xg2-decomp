/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; u8 pad0C[0xF4 - 0xC]; f32 fF4[3]; f32 f100[3]; 
#ifdef TARGET_PC /* the track-progress word (lap << 16 | progress) is an s32: on PC its low half comes first */
u8 pad10C[0x430 - 0x10C]; u16 f432; u16 f430;
#else
u8 pad10C[0x432 - 0x10C]; u16 f432;
#endif
 u8 pad434[0x558 - 0x434]; s32 f558; u8 pad55C[4]; s32 f560; u8 pad564[0x668 - 0x564]; } PL;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091968, D_80158A20;
extern PL D_80170880[];
extern u8 D_80158610[];
extern u8 *P32 D_80168FBC;
f32 sqrtf(f32);
void func_80103D14(s32 x, s32 y, u32 w, u32 h, f32 ang);
static inline f32 dot3(f32 *a, f32 *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

#define MIN(a, b) ((a) < (b) ? (a) : (b))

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


void func_801067F4(PL * P32 p) {
    s32 *gp49;
    f32 v[3];
    f32 len, d, a, t, x, y;
    s32 i, al;
    s16 dd;

    gDPLoadTextureBlock_4b(D_80173CC0++, D_80158610, 2, 16, 15, 0, 2, 2, 0, 0, 0, 0);
    for (i = 0; i < D_80091968; i++) {
        if (i == p->f560) {
            continue;
        }
        if (D_80170880[i].f558 != 0) {
            continue;
        }
        dd = (s16)(p->f432 - D_80170880[i].f432);
        if (dd >= 2048) {
            continue;
        }
        if (dd < -16) {
            continue;
        }
        v[1] = D_80170880[i].y - p->y;
        v[0] = D_80170880[i].x - p->x;
        v[2] = D_80170880[i].z - p->z;
        len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (len == 0.0f) {
            continue;
        }
        v[0] /= len;
        gp49 = &D_80158A20;
        v[1] /= len;
        v[2] /= len;
        if (0.1f < dot3(v, p->fF4)) {
            continue;
        }
        d = dot3(v, p->f100);
        a = d * 109.0f;
        if (a < -69.0f) {
            t = a + 69.0f;
            y = sqrtf(1600.0f - t * t);
        } else if (69.0f < a) {
            t = a - 69.0f;
            y = sqrtf(1600.0f - t * t);
        } else {
            y = 40.0f;
        }
        x = a + 160.0f;
        d = -d * 30.0f;
        y = y + 136.0f;
        gDPLoadTLUT_pal16(D_80173CC0++, 0, D_80168FBC + i * 32);
        al = MIN((*gp49) * ((2048 - dd) / 8) >> 8, 255);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = al & 0xFF; }
        func_80103D14(x, y, 16, 15, d);
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (u8)D_80158A20; }
}
