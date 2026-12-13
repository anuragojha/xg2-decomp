/* CC_FLAGS: -fforce-addr */ typedef struct {
    u32 w0, w1;
}
Gfx;
typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
}
Vtx;
typedef struct {
    u8 w, h, fmt, pad;
    u8 *P32 tex;
    u8 *P32 tlut;
}
TX;
typedef struct {
    Gfx *P32 load;
    Gfx *P32 tlut;
}
TD;
typedef struct {
    u32 ptr;
    s32 x, y, z;
}
LS;
typedef struct {
    s16 x, y, z;
}
MV;
typedef struct {
    s16 s, t;
}
ST;
typedef struct {
    s32 pos[3];
    s32 min[3];
    s32 max[3];
    Gfx *P32 dl;
}
OB;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C;
}
HD;
typedef struct {
    s32 f0, f4;
    void *P32 f8;
    s32 fC, f10, f14;
    OB *P32 f18;
    s32 f1C, f20, f24;
    u8 pad[0xA8 - 0x28];
}
TRK;
typedef struct {
    s32 off;
    s16 w, h;
}
BE;
typedef struct {
    s32 tlut;
    s32 pad;
    BE e[1];
}
BK;
extern s32 D_80091FD0, D_80091FCC, D_8017C950, D_80092B88;
#ifdef TARGET_PC
s32 xg2_look_bits(void); /* port/src/menu.cpp: the look cheats that are Graphics options on PC, as their bits */
#define D_80092B88 (D_80092B88 | xg2_look_bits()) /* (this file only reads it) */
#endif
extern u8 D_800921F8[], D_800923F8[];
extern Vtx *P32 D_80173C80;
extern Gfx *P32 D_801786A8, *P32 D_80178698;
extern BK *P32 D_8017CCAC, *P32 D_8017CCB0;
extern s32 D_8004B9C8[];
s32 func_8004D380();
void func_8004D1C8(u8 *, void *, s32);
void *P32 func_8004D4A8(s32);
void func_8005BDB4(u8 *, void *, s32);
s32 func_8004D434(s32 size);
void func_800502B8(u8 *);
u8 func_800502D4(void);
s16 func_800502F4(void);
s32 func_80050328(s32 a0);
void func_8005AB28(void);
void func_8004F4AC(void *, void *);
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))
#define TXL2WORDS_4b(txls) MAX(1, ((txls) / 16))
#define CALC_DXT_4b(width) (((1 << 11) + TXL2WORDS_4b(width) - 1) / TXL2WORDS_4b(width))
#define gDPSetTextureImage(pkt, f, s, w, i) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(f, 21, 3) | _SHIFTL(s, 19, 2) | _SHIFTL((w) - 1, 0, 12); _g->w1 = (u32)(i); }
#define gDPSetTile(pkt, fmt, siz, line, tmem, tile, palette, cmt, maskt, shiftt, cms, masks, shifts) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(fmt, 21, 3) | _SHIFTL(siz, 19, 2) | _SHIFTL(line, 9, 9) | _SHIFTL(tmem, 0, 9); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(palette, 20, 4) | _SHIFTL(cmt, 18, 2) | _SHIFTL(maskt, 14, 4) | _SHIFTL(shiftt, 10, 4) | _SHIFTL(cms, 8, 2) | _SHIFTL(masks, 4, 4) | _SHIFTL(shifts, 0, 4); }
#define gDPLoadSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE6000000; _g->w1 = 0; }
#define gDPPipeSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE7000000; _g->w1 = 0; }
#define gDPTileSync(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE8000000; _g->w1 = 0; }
#define gDPLoadBlock(pkt, tile, uls, ult, lrs, dxt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(tile, 24, 3) | _SHIFTL((MIN(lrs, 2047)), 12, 12) | _SHIFTL(dxt, 0, 12); }
#define gDPSetTileSize(pkt, t, uls, ult, lrs, lrt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(uls, 12, 12) | _SHIFTL(ult, 0, 12); _g->w1 = _SHIFTL(t, 24, 3) | _SHIFTL(lrs, 12, 12) | _SHIFTL(lrt, 0, 12); }
#define gDPLoadTLUTCmd(pkt, tile, count) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xF0, 24, 8); _g->w1 = _SHIFTL((tile), 24, 3) | _SHIFTL((count), 14, 10); }
#define gDPLoadTLUT_pal16(pkt, pal, dram) { gDPSetTextureImage(pkt, 0, 2, 1, dram); gDPTileSync(pkt); gDPSetTile(pkt, 0, 0, 0, (256 + (((pal) & 0xF) * 16)), 7, 0, 0, 0, 0, 0, 0, 0); gDPLoadSync(pkt); gDPLoadTLUTCmd(pkt, 7, 15); gDPPipeSync(pkt); }
#define gDPLoadTLUT_pal256(pkt, dram) { gDPSetTextureImage(pkt, 0, 2, 1, dram); gDPTileSync(pkt); gDPSetTile(pkt, 0, 0, 0, 256, 7, 0, 0, 0, 0, 0, 0, 0); gDPLoadSync(pkt); gDPLoadTLUTCmd(pkt, 7, 255); gDPPipeSync(pkt); }
#define gDPLoadTextureBlock(pkt, timg, fmt, siz, sizlb, incr, shft, bytes, lineb, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, sizlb, 1, timg); gDPSetTile(pkt, fmt, sizlb, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + incr) >> shft) - 1, CALC_DXT(width, bytes)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, siz, ((((width) * lineb) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gDPLoadTextureBlock_4b(pkt, timg, fmt, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, 2, 1, timg); gDPSetTile(pkt, fmt, 2, 0, 0, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + 3) >> 2) - 1, CALC_DXT_4b(width)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, 0, ((((width) >> 1) + 7) >> 3), 0, 0, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, 0, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gDPLoadMultiBlock(pkt, timg, tmem, rtile, fmt, siz, sizlb, incr, shft, bytes, lineb, width, height, pal, cms, cmt, masks, maskt, shifts, shiftt) { gDPSetTextureImage(pkt, fmt, sizlb, 1, timg); gDPSetTile(pkt, fmt, sizlb, 0, tmem, 7, 0, cmt, maskt, shiftt, cms, masks, shifts); gDPLoadSync(pkt); gDPLoadBlock(pkt, 7, 0, 0, (((width) * (height) + incr) >> shft) - 1, CALC_DXT(width, bytes)); gDPPipeSync(pkt); gDPSetTile(pkt, fmt, siz, ((((width) * lineb) + 7) >> 3), tmem, rtile, pal, cmt, maskt, shiftt, cms, masks, shifts); gDPSetTileSize(pkt, rtile, 0, 0, ((width) - 1) << 2, ((height) - 1) << 2); }
#define gDPSetTextureLUT(pkt, t) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xE3001001; _g->w1 = (t); }
#define gDPSetPrimColor(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8); _g->w1 = _SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(a, 0, 8); }
#define gDPSetCombine(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPEndDisplayList(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDF000000; _g->w1 = 0; }
#define gSPVertex(pkt, v, n, v0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7); _g->w1 = (u32)(v); }
#define gSPCullDisplayList(pkt, vs, ve) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x03, 24, 8) | _SHIFTL((vs) * 2, 0, 16); _g->w1 = _SHIFTL((ve) * 2, 0, 16); }
#define gSPModifyVertex(pkt, vtx, where, val) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x02, 24, 8) | _SHIFTL(where, 16, 8) | _SHIFTL((vtx) * 2, 0, 16); _g->w1 = (u32)(val); }
#define TRI(a, b, c) (_SHIFTL((a) * 2, 16, 8) | _SHIFTL((b) * 2, 8, 8) | _SHIFTL((c) * 2, 0, 8))
#define gSP1Triangle(pkt, a, b, c, f) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x05, 24, 8) | TRI(a, b, c); _g->w1 = 0; }
#define gSP2Triangles(pkt, a, b, c, f, d, e, h, f1) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x06, 24, 8) | TRI(a, b, c); _g->w1 = TRI(d, e, h); }
#define TA(t) (((t) >> 10) & 0x1F)
#define TB(t) (((t) >> 5) & 0x1F)
#define TC(t) ((t) & 0x1F)
#define CMB0(pkt) gDPSetCombine(pkt, 0xFC127FFF, 0xFFFFF238)
#define CMB1(pkt) gDPSetCombine(pkt, 0xFC327FFF, 0xFFFFFC38)
s32 func_800503F8(s32 idx, u8 * P32 file, TRK *P32 * P32 out, s32 keep) {
    HD h;
    s32 rec[10];
    s16 bx[2];
    s16 by[2];
    s16 bz[2];
    u8 *texdata;
    TX *tx;
    s32 i;
    LS *lst;
    OB *o;
    u8 *rp;
    Gfx *dl;
    u8 *blk;
    TRK *trk;
    ST *pal;
    MV *mv;
    s32 cmb;
    s32 mask;
    Gfx *dlstart;
    TD *td;
    s32 isdemo;
    TX *t;
    OB *objs;
    TD *d;
    Gfx *g;
    Vtx *vtx;
    u8 *tl;
    u8 *p;
    s32 k, fl;
    u8 n, q;
    s16 t1, t2;
    BK *bk;
    BE *be;
    u8 r, gg, bb;
    s32 q_244;
    mask = D_80091FD0 | (D_80091FD0 << 4);
    isdemo = D_8017C950 == 1;
    func_8004D380();
    func_8004D1C8(file, &h, 80);
    PC_HOOK(xg2_swap32s(&h, 20));
    tx = func_8004D4A8(h.f14 * 12);
    func_8005BDB4(file + h.f10, tx, h.f14 * 12);
    PC_HOOK(for (i = 0; i < h.f14; i++) xg2_swap32s(&tx[i].tex, 2));
    PC_HOOK(xg2_heap_kind(tx, h.f14 * 12, 4));
    cmb = 0;
    p = func_8004D4A8(h.f1C);
    func_8005BDB4(file + h.f18, p, h.f1C);
    PC_HOOK(xg2_heap_kind(p, h.f1C, 1));
    td = func_8004D4A8(h.f14 * 8);
    g = dlstart = PC_ADDR(func_8004D380());
    texdata = p;
    for (i = 0; i < h.f14; i++) {
        t = &tx[i];
        d = &td[i];
        if (D_80092B88 & 2) {
            t->tex = D_800921F8;
            t->tlut = D_800923F8;
            d->tlut = g;
            gDPLoadTLUT_pal16(g++, 0, t->tlut);
            d->load = g;
            gDPLoadTextureBlock_4b(g++, t->tex, 0, 32, 32, 0, 0, 0, 5, 5, 0, 0);
            gSPEndDisplayList(g++);
            continue;
        }
        t->tex += (u32)texdata;
        t->tlut += (u32)texdata;
        switch (t->fmt) {
            case 1:             d->tlut = g;
            gDPLoadTLUT_pal256(g++, t->tlut);
            d->load = g;
            gDPLoadTextureBlock(g++, t->tex, 0, 1, 2, 1, 1, 1, 1, t->w, t->h, 0, 0, 0, func_80050328(t->w), func_80050328(t->h), 0, 0);
            gSPEndDisplayList(g++);
            break;
            case 2:             d->tlut = g;
            gDPLoadTLUT_pal16(g++, 0, t->tlut);
            d->load = g;
            gDPLoadTextureBlock_4b(g++, t->tex, 0, t->w, t->h, 0, 0, 0, func_80050328(t->w), func_80050328(t->h), 0, 0);
            gSPEndDisplayList(g++);
            break;
            case 3:             d->tlut = g;
            d->load = g;
            gDPSetTextureLUT(g++, 0);
            gDPLoadTextureBlock(g++, t->tex, 0, 2, 2, 0, 0, 2, 2, t->w, t->h, 0, 0, 0, func_80050328(t->w), func_80050328(t->h), 0, 0);
            gSPEndDisplayList(g++);
            break;
        }
    }
    func_8004D434((u8 *)g - (u8 *)dlstart);
    blk = func_8004D4A8(h.f24);
    func_8005BDB4(file + h.f20, blk, h.f24);
    PC_HOOK(xg2_convert_track_blk(blk, h.f24, h.f34 - h.f20));
    p = blk + h.f34 - h.f20;
    pal = func_8004D4A8(h.f3C * 4);
    func_8005BDB4(file + h.f38, pal, h.f3C);
    PC_HOOK(xg2_swap16s(pal, h.f3C / 2));
    PC_HOOK(xg2_heap_kind(pal, h.f3C * 4, 2));
    lst = func_8004D4A8(h.f28 * 16);
    vtx = func_8004D4A8((h.f8 * 8 + h.f2C) * 16);
    PC_HOOK(xg2_heap_kind(vtx, (h.f8 * 8 + h.f2C) * 16, 3));
    if (keep) {
        D_80173C80 = vtx;
    }
    mv = func_8004D4A8(h.f30 * 6);
    PC_HOOK(xg2_heap_kind(mv, h.f30 * 6, 2));
    objs = func_8004D4A8(h.f8 * 40);
    *(LS *P32 *)(p + 0x44) = lst;
    trk = func_8004D4A8(168);
    trk->f0 = 0;
    trk->f4 = 0;
    trk->f8 = p;
    trk->f18 = objs;
    trk->f1C = h.f8;
    trk->f20 = h.f48;
    trk->f24 = h.f4C;
    o = objs;
    rp = file + h.f4;
    func_800502B8(file + h.f40);
    g = dl = PC_ADDR(func_8004D380());
    for (i = 0; i < h.f8; o++, i++) {
        func_8005AB28();
        func_8004D1C8(rp, rec, 40);
        PC_HOOK(xg2_swap32s(rec, 10));
        if (D_80091FCC == 0) {
            o->pos[0] = rec[0];
            o->min[0] = rec[3];
            o->max[0] = rec[6];
        } else {
            o->pos[0] = -rec[0];
            o->min[0] = -rec[6];
            o->max[0] = -rec[3];
        }
        rp += 40;
        tl = 0;
        o->pos[1] = rec[1];
        o->min[1] = rec[4];
        o->max[1] = rec[7];
        o->pos[2] = rec[2];
        o->min[2] = rec[5];
        o->max[2] = rec[8];
        o->dl = g;
        bx[0] = o->min[0] - o->pos[0];
        bx[1] = o->max[0] - o->pos[0];
        by[0] = o->min[1] - o->pos[1];
        by[1] = o->max[1] - o->pos[1];
        bz[0] = o->min[2] - o->pos[2];
        bz[1] = o->max[2] - o->pos[2];
        gSPVertex(g++, vtx, 8, 0);
        gSPCullDisplayList(g++, 0, 8);
        for (k = 0; k < 8; k++, vtx++) {
            vtx->ob[0] = bx[k & 1];
            vtx->ob[1] = by[(k & 2) >> 1];
            vtx->ob[2] = bz[(k >> 2) & 1];
            vtx->flag = 0;
            vtx->tc[0] = 0;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0;
            vtx->cn[1] = 0;
            vtx->cn[2] = 0;
            vtx->cn[3] = 0;
        }
        for (;;) {
            k = func_800502D4();
            if (k == 0) {
                break;
            }
            switch (k) {
                case 1:                 n = func_800502D4();
                gSPVertex(g++, vtx, n, 0);
                lst->ptr = (u32)vtx & 0x7FFFFFFF;
                lst->x = o->pos[0];
                lst->y = o->pos[1];
                lst->z = o->pos[2];
                lst++;
                for (; n != 0; vtx++, n--) {
                    if (D_80091FCC == 0) {
                        vtx->ob[0] = func_800502F4();
                    } else {
                        vtx->ob[0] = -func_800502F4();
                    }
                    vtx->ob[1] = func_800502F4();
                    vtx->ob[2] = func_800502F4();
                    vtx->flag = 0;
                    {
                        q_244 = func_800502D4();
                        vtx->tc[0] = pal[q_244].s;
                        vtx->tc[1] = pal[q_244].t;
                    }
                    vtx->cn[0] = func_800502D4();
                    vtx->cn[1] = func_800502D4();
                    vtx->cn[2] = func_800502D4();
                    vtx->cn[3] = 0;
                }
                break;
                case 2:                 q = func_800502D4();
                if (tl != tx[q].tlut) {
                    tl = tx[q].tlut;
                    gSPDisplayList(g++, td[q].tlut);
                } else {
                    gSPDisplayList(g++, td[q].load);
                }
                break;
                case 3:                 r = func_800502D4();
                gg = func_800502D4();
                bb = func_800502D4();
                gDPSetPrimColor(g++, 0, 0, r, gg, bb, 0x80);
                break;
                case 4:                 fl = func_800502D4();
                t1 = func_800502F4();
                if ((isdemo || (fl & 8)) && (fl & D_80091FD0)) {
                    if (D_80091FCC == 0) {
                        gSP1Triangle(g++, TA(t1), TB(t1), TC(t1), 0);
                    } else {
                        gSP1Triangle(g++, TB(t1), TA(t1), TC(t1), 0);
                    }
                }
                break;
                case 5:                 fl = func_800502D4();
                t1 = func_800502F4();
                t2 = func_800502F4();
                if ((isdemo || (fl & 0x88)) && (fl & mask)) {
                    if ((fl & mask) == mask) {
                        if (D_80091FCC == 0) {
                            gSP2Triangles(g++, TA(t1), TB(t1), TC(t1), 0, TA(t2), TB(t2), TC(t2), 0);
                        } else {
                            gSP2Triangles(g++, TB(t1), TA(t1), TC(t1), 0, TB(t2), TA(t2), TC(t2), 0);
                        }
                    } else if (D_80091FCC == 0) {
                        if (fl & D_80091FD0) {
                            gSP1Triangle(g++, TA(t1), TB(t1), TC(t1), 0);
                        } else {
                            gSP1Triangle(g++, TA(t2), TB(t2), TC(t2), 0);
                        }
                    } else {
                        if (fl & D_80091FD0) {
                            gSP1Triangle(g++, TB(t1), TA(t1), TC(t1), 0);
                        } else {
                            gSP1Triangle(g++, TB(t2), TA(t2), TC(t2), 0);
                        }
                    }
                }
                break;
                case 6:                 gDPPipeSync(g++);
                CMB0(g++);
                cmb = 0;
                break;
                case 7:                 gDPPipeSync(g++);
                CMB1(g++);
                cmb = 1;
                break;
                case 8:                 n = func_800502D4();
                lst->ptr = (u32)mv | 0x80000000;
                lst->x = o->pos[0];
                lst->y = o->pos[1];
                lst->z = o->pos[2];
                lst++;
                for (; n != 0; n--, mv++) {
                    if (D_80091FCC == 0) {
                        mv->x = func_800502F4();
                    } else {
                        mv->x = -func_800502F4();
                    }
                    mv->y = func_800502F4();
                    mv->z = func_800502F4();
                }
                break;
                case 9:                 n = func_800502D4();
                q = func_800502D4();
                gSPModifyVertex(g++, n, 0x14, ((pal[q].s / 2) << 16) | (pal[q].t / 2));
                break;
                case 10:                 gSPDisplayList(g++, D_801786A8);
                break;
                case 11:                 if (cmb == 0) {
                    CMB0(g++);
                } else {
                    CMB1(g++);
                }
                gDPSetTileSize(g++, 0, 0, 0, 0, 0);
                tl = 0;
                break;
                case 12:                 q = func_800502D4();
                bk = D_8017CCAC;
                p = (u8 *)bk + bk->tlut;
                if (tl != p) {
                    tl = p;
                    gDPLoadTLUT_pal256(g++, tl);
                }
                if (D_8017CCAC->e[q].w * D_8017CCAC->e[q].h <= 2048) {
                    gDPLoadTextureBlock(g++, (u8 *)D_8017CCAC + D_8017CCAC->e[q].off, 0, 1, 2, 1, 1, 1, 1, D_8017CCAC->e[q].w, D_8017CCAC->e[q].h, 0, 0, 0, func_80050328(D_8017CCAC->e[q].w), func_80050328(D_8017CCAC->e[q].h), 0, 0);
                }
                break;
                case 13:                 q = func_800502D4();
                bk = D_8017CCB0;
                p = (u8 *)bk + bk->tlut;
                if (tl != p) {
                    tl = p;
                    gDPLoadTLUT_pal256(g++, tl);
                }
                if (D_8017CCB0->e[q].w * D_8017CCB0->e[q].h <= 2048) {
                    gDPLoadTextureBlock(g++, (u8 *)D_8017CCB0 + D_8017CCB0->e[q].off, 0, 1, 2, 1, 1, 1, 1, D_8017CCB0->e[q].w, D_8017CCB0->e[q].h, 0, 0, 0, func_80050328(D_8017CCB0->e[q].w), func_80050328(D_8017CCB0->e[q].h), 0, 0);
                }
                break;
                case 14:             case 15:             case 16:             case 17:                 break;
                case 18:                 gSPDisplayList(g++, D_80178698);
                break;
                case 19:                 gDPSetTileSize(g++, 0, 0, 0, 0, 0);
                if (cmb == 0) {
                    CMB0(g++);
                } else {
                    CMB1(g++);
                }
                break;
                case 20:                 gDPSetCombine(g++, 0xFC127FFF, 0xFFFFF438);
                q = func_800502D4();
                gDPSetTextureLUT(g++, 0);
                gDPLoadTextureBlock(g++, tx[q].tex, 0, 2, 2, 0, 0, 2, 2, tx[q].w, tx[q].h, 0, 0, 0, func_80050328(tx[q].w), func_80050328(tx[q].h), 0, 0);
                q = func_800502D4();
                gDPLoadMultiBlock(g++, tx[q].tex, 256, 1, 4, 1, 2, 1, 1, 1, 1, tx[q].w, tx[q].h, 0, 0, 0, func_80050328(tx[q].w), func_80050328(tx[q].h), 0, 0);
                break;
                default:                 N64_BREAK();
                break;
            }
        }
        gSPEndDisplayList(g++);
    }
    func_8005AB28();
    func_8004D434((u8 *)g - (u8 *)dl);
    *out = trk;
    func_8004F4AC(trk->f8, blk);
    func_8004D380();
    if (h.f0 != 0) {
        return D_8004B9C8[idx] + h.f0;
    }
    return 0;
}
