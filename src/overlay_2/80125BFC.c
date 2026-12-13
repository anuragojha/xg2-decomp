/* CC_FLAGS: -fforce-addr */
#define GMAX(a, b) ((a) > (b) ? (a) : (b))
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s16 x, y, z, f; s16 s, t; u8 c[4]; } Vtx;
typedef struct { f32 x, y, z; } CAM;
typedef struct { f32 x, y, z; } P3;
typedef struct { MT m; u8 pad40[0x58 - 0x40]; Vtx *P32 f58; P3 tr[16]; s16 n[3][16][3]; u8 pad23C[0x24C - 0x23C]; f32 f24C, f250, f254; u8 pad258[0x25E - 0x258]; s16 cnt, head; u8 pad262[4]; s16 f266, f268; u8 pad26A[0x298 - 0x26A]; f32 x, y, z; Gfx *P32 f2A4; } OB;
typedef struct { u8 pad0[4]; u8 *P32 f4; u8 pad8[0x1C - 8]; u8 *P32 f1C; } TX;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u32 D_80093B08;
extern u8 D_8015C400[], D_8015C420[], D_80093A98[], D_8015CFD8[], D_8015D088[];
extern TX D_801747D0;
extern u32 *P32 D_8017CA50[];
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
void func_80056B80(u32 *m, f32 x, f32 y, f32 z);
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
#define gSPVertex(pkt, v, n, v0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL((n), 12, 8) | _SHIFTL((v0) + (n), 1, 7); _g->w1 = (u32)(v); }
#define TXL2WORDS_4b(txls) GMAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPLoadMultiBlock_4b(pkt, timg, tmem, rtile, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, tmem, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), tmem, rtile, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, rtile, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }

void func_80125BFC(CAM * P32 cam, OB * P32 arg_A, s32 idx) {
    MT m1, m2;
    u16 tt[4] = { 1792, 256, 256, 256 };
    OB *o = arg_A;
    Vtx *vtx = 0;
    Vtx *v;
    P3 *p;
    f32 a, d;
    s32 i, j, k, s;

    if (o->f266 == 1) {
        o->f2A4 = D_80178690;
        { Gfx *_g = D_80178690++; _g->w0 = 0xDF000000; _g->w1 = 0; }
        return;
    }
    if (o->f268 != idx) {
        vtx = (Vtx *)D_80178690;
        D_80178690 += 128;
    }
    o->f2A4 = D_80178690;
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + idx * 64, 3);
    { Gfx *_g = D_80173CC0++; _g->w0 = 0xDE000000; _g->w1 = D_80093B08; }
    gSPDisplayList(D_80173CC0++, D_8015C400);
    gSPDisplayList(D_80173CC0++, D_8017CA50[14][8]);
    if (o->f268 != idx) {
        a = 5.0f;
        d = o->f250;
        j = o->head;
        o->f268 = idx;
        o->f58 = vtx;
        {
            s32 nj = j + 1;
            if (nj >= o->cnt) {
                nj = 0;
            }
            j = nj;
        }
        for (i = 0; i < o->cnt; i++) {
            if (i == 0) {
                s = 12160;
            } else if (i == 15) {
                s = 128;
            } else {
                s = (15 - i) * 768;
            }
            v = &vtx[i * 4];
            v->x = o->tr[j].x;
            v->y = o->tr[j].y;
            v->z = o->tr[j].z;
            v->s = s;
            v->t = tt[0];
            for (k = 0; k < 3; k++) {
                vtx[i * 4 + k + 1].x = o->tr[j].x + o->n[k][j][0] * a * 0.00024414062f;
                vtx[i * 4 + k + 1].y = o->tr[j].y + o->n[k][j][1] * a * 0.00024414062f;
                vtx[i * 4 + k + 1].z = o->tr[j].z + o->n[k][j][2] * a * 0.00024414062f;
                vtx[i * 4 + k + 1].s = s;
                vtx[i * 4 + k + 1].t = tt[k + 1];
            }
            a += d;
            if (o->f24C <= a) {
                d = o->f254;
            }
            j++;
            if (j >= o->cnt) {
                j = 0;
            }
        }
    }
    gSPDisplayList(D_80178690++, D_80093A98);
    gSPDisplayList(D_80178690++, D_8015C420);
    gDPLoadTextureBlock(D_80178690++, D_801747D0.f1C, 0, 2, 2, 0, 0, 2, 2, 96, 16, 0, 0, 0, 7, 4, 0, 0);
    gDPLoadMultiBlock_4b(D_80178690++, D_801747D0.f4, 384, 1, 4, 96, 16, 0, 0, 0, 7, 4, 0, 0);
    { Gfx *_g = D_80178690++; _g->w0 = 0xD7000002; _g->w1 = 0x40004000; }
    func_80056B80(D_8017C7F0 + D_8017C118 * 128 + idx * 64, arg_A->x - cam->x, arg_A->y - cam->y, arg_A->z - cam->z);
    gSPMatrix(D_80178690++, D_8017C7F0 + D_8017C118++ * 128 + idx * 64, 3);
    gSPVertex(D_80178690++, o->f58, 32, 0);
    gSPDisplayList(D_80178690++, D_8015CFD8);
    gSPVertex(D_80178690++, o->f58 + 28, 32, 0);
    gSPDisplayList(D_80178690++, D_8015CFD8);
    gSPVertex(D_80178690++, o->f58 + 56, 8, 0);
    gSPDisplayList(D_80178690++, D_8015D088);
    { Gfx *_g = D_80178690++; _g->w0 = 0xDF000000; _g->w1 = 0; }
}