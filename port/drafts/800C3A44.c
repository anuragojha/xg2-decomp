/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } Vtx;
typedef struct { u8 pad[4]; s8 tex; u8 cur; u8 pad6[2]; } TE;
typedef struct { s32 off; u8 pad[20]; } TX;
typedef struct { u8 pad[16]; TX e[1]; } TH;
typedef struct { f32 sa, sb; s32 c, d; f32 r0, r1, r2, z0, z1; s32 n, m, k; } PR;
typedef struct MN { s32 (*P32 fn)(s32, struct MN *, s32, void *, s32); s32 f4; s32 f8; TE *P32 fC; s32 f10; s32 f14[4]; u16 f24, f26, f28, f2A, f2C, f2E; s32 f30, f34, f38; } MN;
typedef struct { s32 f0, f4; f32 f8; s32 fC, f10, f14; f32 f18; s32 f1C, f20, f24, f28, f2C, f30; } ST;
extern MN *P32 D_800E1F68;
extern ST D_800E48A8[4];
extern f32 D_800E4978[4];
extern s32 D_800E4AB0[4], D_800E4AA0[4];
extern s32 D_800E4A9C, D_800E1F88, D_800E4988, D_800E4C7C, D_800E4C78;
extern f32 D_800E1F78;
u16 func_80063B0C(s32);
u16 func_80063730(s32);
s32 func_800639B0(u16 i);
void func_800619B0(u8 *d, u8 *s, u32 n);
f32 func_8007B5A8(f32);
f32 func_80079DB8(f32);
f32 func_800C541C(f32 x, s32 m);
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
#define gSPVertex(pkt, v, n, v0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL(n, 12, 8) | _SHIFTL((v0) + (n), 1, 7); _g->w1 = (u32)(v); }
#define gSPModifyVertex(pkt, vtx, where, val) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x02, 24, 8) | _SHIFTL(where, 16, 8) | _SHIFTL((vtx) * 2, 0, 16); _g->w1 = (u32)(val); }
#define TRI(v0, v1, v2) (_SHIFTL((v0) * 2, 16, 8) | _SHIFTL((v1) * 2, 8, 8) | _SHIFTL((v2) * 2, 0, 8))
#define gSP2Triangles(pkt, v00, v01, v02, f0, v10, v11, v12, f1) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(0x06, 24, 8) | TRI(v00, v01, v02); _g->w1 = TRI(v10, v11, v12); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPEndDisplayList(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDF000000; _g->w1 = 0; }
#define SEG(v) ((u32)(v) - sg)
#define ST(s, t) (_SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16))
#define FX(x) ((s32)((x) * 256.0f))

static inline f32 calc(s32 i) { s32 o = 360 / D_800E1F68->f10 / 2 - 60; return func_800C541C(D_800E1F68->f14[i] * 360 / D_800E1F68->f10 - o, 360); }
void func_800C3A44(s32 a0, MN * P32 mn) {
    PR p;
    TH *hdr;
    s32 flag;
    s32 i, k, j;
    s32 lim, n, cnt, w, h, nseg, hi;
    Gfx *g;
    Vtx *vtx, *vp;
    f32 *nrm;
    f32 a, s, c, u, ua, ub, sc;
    TE *e;
    u8 *tex;
    s32 gsz, vsz, nv, q, o;
    s32 gsz_c109;
    s32 o_255;
    u32 sg;

    f32 q_319;
    PC_FN(mn->fn)(a0, mn, 0, 0, 0);
    flag = PC_FN(D_800E1F68->fn)(a0, D_800E1F68, 22, 0, -1);
    D_800E4A9C = 1;
    D_800E1F78 = 0;
    D_800E1F88 = 1 - D_800E1F88;
    for (i = 0; i < 4; i++) {
        D_800E4978[i] += D_800E48A8[i].f8;
        D_800E48A8[i].f0 = 0;
        D_800E48A8[i].f4 = 0;
        D_800E48A8[i].f8 = calc(i);
        D_800E48A8[i].fC = 0;
        D_800E48A8[i].f10 = 0;
        D_800E48A8[i].f14 = 0;
        D_800E48A8[i].f18 = calc(i);
        D_800E48A8[i].f1C = 0;
        D_800E48A8[i].f20 = 0;
        D_800E48A8[i].f24 = 0;
        D_800E48A8[i].f28 = 0;
        D_800E48A8[i].f2C = 0;
        D_800E48A8[i].f30 = 0;
        D_800E4978[i] -= D_800E48A8[i].f8;
        D_800E4AB0[i] = 0;
        D_800E4AA0[i] = mn->f14[i];
    }
    D_800E4988 = 0;
    D_800E4C7C = 0;
    D_800E4C78 = mn->f14[0];
    mn->f24 = func_80063B0C(mn->f8);
    hdr = PC_ADDR(func_800639B0(mn->f24));
    cnt = mn->f10;
    w = ((u16 *)((u8 *)hdr + hdr->e[0].off))[0];
    h = ((u16 *)((u8 *)hdr + hdr->e[0].off))[1];
    p.d = 0;
    p.c = 0;
    p.r0 = 56.0f;
    p.r1 = 88.0f;
    p.r2 = 48.0f;
    p.z0 = 2.0f;
    p.z1 = -2.0f;
    p.sa = p.sb = (f32)h / w * 12.0f / cnt;
    p.n = 32;
    p.m = 0;
    p.k = 0;
    PC_FN(mn->fn)(a0, mn, 15, &p, 0);
    lim = (p.n + cnt / 2) / cnt;
    n = lim * cnt;
    mn->f38 = n;
    mn->f30 = n * 8;
    gsz = n + cnt * 2 + n * 4 + 1;
    gsz = (cnt * 7 + gsz) * 8;
    gsz_c109 = gsz;
    if (flag) {
        vsz = mn->f30 * 140;
    } else {
        vsz = mn->f30 * 44;
    }
    mn->f26 = func_80063730(gsz_c109);
    mn->f28 = func_80063730(vsz);
    g = PC_ADDR(func_800639B0(mn->f26));
    vtx = PC_ADDR(func_800639B0(mn->f28));
    nrm = (f32 *)(flag ? vtx + mn->f30 * 8 : vtx + mn->f30 * 2);
    for (i = 0; i < mn->f38; i++) {
        sg = (u32)vtx - 0x09000000;
        if (i == 0) {
            gSPVertex(g++, 0x09000000, 16, 0);
        } else {
            if (i == mn->f38 - 1) {
                vp = vtx;
            } else {
                vp = vtx + i * 8 + 8;
            }
            if (i & 1) {
                gSPVertex(g++, SEG(vp), 8, 0);
            } else {
                gSPVertex(g++, SEG(vp), 8, 8);
            }
        }
        if (i % lim == 0) {
            o = i / lim;
            if (o > 0) {
                o = cnt - o;
            }
            e = &mn->fC[o];
            tex = (u8 *)hdr + hdr->e[e->tex].off + 8;
            e->cur = e->tex;
            gDPLoadTextureBlock(g++, tex, 2, 1, 2, 1, 1, 1, 1, w, h, 0, 2, 2, 0, 0, 0, 0);
            ua = (0 - w * 16) * p.sa + w * 16;
            sc = (0 - w * 16) * p.sb + w * 16;
            if (i & 1) {
                gSPModifyVertex(g++, 13, 0x14, ST(sc, (h + p.d) << 5));
                gSPModifyVertex(g++, 14, 0x14, ST(ua, (0 - p.c) << 5));
            } else {
                gSPModifyVertex(g++, 5, 0x14, ST(sc, (h + p.d) << 5));
                gSPModifyVertex(g++, 6, 0x14, ST(ua, (0 - p.c) << 5));
            }
        }
        if (i & 1) {
            gSP2Triangles(g++, 0, 4, 12, 0, 0, 12, 8, 0);
            gSP2Triangles(g++, 1, 10, 2, 0, 1, 9, 10, 0);
            gSP2Triangles(g++, 3, 15, 7, 0, 3, 11, 15, 0);
            gSP2Triangles(g++, 5, 6, 14, 0, 5, 14, 13, 0);
        } else {
            gSP2Triangles(g++, 0, 12, 4, 0, 0, 8, 12, 0);
            gSP2Triangles(g++, 1, 2, 10, 0, 1, 10, 9, 0);
            gSP2Triangles(g++, 3, 7, 15, 0, 3, 15, 11, 0);
            gSP2Triangles(g++, 5, 14, 6, 0, 5, 13, 14, 0);
        }
    }
    gSPEndDisplayList(g++);
    for (i = 0; i < mn->f38; i++) {
        f32 a_b;
        f32 s_b;
        f32 c_b;
        a_b = i * 3.1415927f * 2.0f / mn->f38;
        s_b = func_8007B5A8(a_b);
        c_b = -func_80079DB8(a_b);
        for (k = 0; k < 8; vtx++, nrm += 3, k++) {
            vtx->ob[0] = s_b * FX((k & 2) ? p.r1 : p.r0);
            vtx->ob[1] = c_b * FX((k & 2) ? p.r1 : p.r0);
            vtx->ob[2] = FX((k & 4) ? p.z1 : p.z0);
            vtx->flag = 0;
            if (k == 5 || k == 6) {
                hi = i % lim;
                if (hi != 0) {
                    u = hi * (w << 5) / lim;
                } else {
                    u = w << 5;
                }
                sc = (k == 6) ? p.sa : p.sb;
                vtx->tc[0] = (u - w * 16) * sc + w * 16;
                vtx->tc[1] = (k == 6 ? -p.c : p.d + h) << 5;
                nrm[0] = 0;
                nrm[1] = 0;
                nrm[2] = -1.0f;
            } else if (k == 1 || k == 2) {
                vtx->tc[0] = vtx->tc[1] = 0;
                nrm[0] = 0;
                nrm[1] = 0;
                nrm[2] = 1.0f;
            } else if (k == 3 || k == 7) {
                vtx->tc[0] = vtx->tc[1] = 0;
                nrm[0] = s_b;
                nrm[1] = c_b;
                nrm[2] = 0;
            } else {
                vtx->tc[0] = vtx->tc[1] = 0;
                nrm[0] = -s_b;
                nrm[1] = -c_b;
                nrm[2] = 0;
            }
        }
    }
    func_800619B0(vtx, PC_ADDR(func_800639B0(mn->f28)), mn->f30 * 16);
    if (flag) {
        vtx += mn->f30;
        for (i = 1; i < 4; i++) {
            func_800619B0(vtx, PC_ADDR(func_800639B0(mn->f28)), mn->f30 * 32);
            vtx += mn->f30 * 2;
        }
    }
    if (p.k) {
        nseg = (p.m * 2 + 23) / (p.m * 2) * (2 * p.m);
    } else {
        nseg = 24;
        if (p.m) {
            nseg = p.m;
        }
    }
    mn->f34 = nseg * 4 + 4;
    vsz = mn->f34 * ((flag ? 8 : 2) * 16 + 12);
    mn->f2E = func_80063730(vsz);
    vtx = PC_ADDR(func_800639B0(mn->f2E));
    nrm = (f32 *)(flag ? vtx + mn->f34 * 8 : vtx + mn->f34 * 2);
    mn->f2A = func_80063730((nseg / 2 + 2) * 8);
    g = PC_ADDR(func_800639B0(mn->f2A));
    gSPVertex(g++, 0x09000000, nseg + 1, 0);
    for (i = 0; i < nseg; i += 2) {
        gSP2Triangles(g++, 0, (i + 1) % nseg + 1, i % nseg + 1, 0, 0, (i + 2) % nseg + 1, (i + 1) % nseg + 1, 0);
    }
    gSPEndDisplayList(g++);
    o = nseg * 3 / 2;
    mn->f2C = func_80063730((p.k ? o + p.m + 5 : o + 4) * 8);
    g = PC_ADDR(func_800639B0(mn->f2C));
    gSPVertex(g++, (nseg + 1) * 16 + 0x09000000, nseg + 1, 0);
    for (i = 0; i < nseg; i += 2) {
        if (p.k) {
            q = nseg / p.m;
            if (i % q == 0) {
                gSPDisplayList(g++, (i / q + 10) << 24);
            }
        }
        gSP2Triangles(g++, 0, i % nseg + 1, (i + 1) % nseg + 1, 0, 0, (i + 1) % nseg + 1, (i + 2) % nseg + 1, 0);
    }
    if (p.k) {
        gSPDisplayList(g++, (p.m + 10) << 24);
    }
    for (i = 0; i < nseg; i++) {
        k = i % (nseg / 2);
        if (k == 0) {
            o_255 = (nseg + 1) * 32;
            if (i != 0) {
                o_255 += nseg * 16;
            }
            gSPVertex(g++, o_255 + 0x09000000, nseg + 2, 0);
        }
        gSP2Triangles(g++, k * 2, k * 2 + 2, k * 2 + 1, 0, k * 2 + 1, k * 2 + 2, k * 2 + 3, 0);
    }
    gSPEndDisplayList(g++);
    vtx->ob[0] = 0;
    vtx->ob[1] = 0;
    vtx->ob[2] = FX(p.z1);
    vtx->flag = 0;
    vtx->tc[0] = 0;
    vtx->tc[1] = 0;
    vtx++;
    nrm[0] = 0;
    nrm[1] = 0;
    nrm[2] = -1.0f;
    nrm += 3;
    for (i = 0; i < nseg; vtx++, nrm += 3, i++) {
        f32 a_b;
        f32 s_b;
        f32 c_b;
        a_b = i * 3.1415927f * 2.0f / nseg;
        s_b = func_8007B5A8(a_b);
        c_b = func_80079DB8(a_b);
        vtx->ob[0] = s_b * FX(p.r2);
        vtx->ob[1] = -c_b * FX(p.r2);
        vtx->ob[2] = FX(p.z1);
        vtx->flag = 0;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0;
        nrm[0] = 0;
        nrm[1] = 0;
        nrm[2] = -1.0f;
    }
    vtx->ob[0] = 0;
    vtx->ob[1] = 0;
    vtx->ob[2] = FX(p.z0);
    vtx->flag = 0;
    vtx->tc[0] = 0;
    vtx->tc[1] = 0;
    vtx++;
    nrm[0] = 0;
    nrm[1] = 0;
    nrm[2] = 1.0f;
    nrm += 3;
    for (i = 0; i < nseg; vtx++, nrm += 3, i++) {
        a = i * 3.1415927f * 2.0f / nseg;
        s = func_8007B5A8(a);
        c = func_80079DB8(a);
        vtx->ob[0] = s * FX(p.r2);
        vtx->ob[1] = -c * FX(p.r2);
        vtx->ob[2] = FX(p.z0);
        vtx->flag = 0;
        vtx->tc[0] = 2048;
        if (p.k && i % (nseg / p.m) != 0) {
            vtx->tc[1] = 384;
        } else {
            vtx->tc[1] = 0;
        }
        nrm[0] = 0;
        nrm[1] = 0;
        nrm[2] = 1.0f;
    }
    for (i = 0; i <= nseg; i++) {
        {
            q_319 = i * 3.1415927f * 2.0f / nseg;
            s = func_8007B5A8(q_319);
            c = -func_80079DB8(q_319);
        }
        for (gsz_c109 = 0; gsz_c109 < 2; vtx++, nrm += 3, gsz_c109++) {
            vtx->ob[0] = s * FX(p.r2);
            vtx->ob[1] = c * FX(p.r2);
            vtx->ob[2] = FX(gsz_c109 ? p.z0 : p.z1);
            vtx->flag = 0;
            vtx->tc[0] = 0;
            vtx->tc[1] = 0;
            nrm[0] = s;
            nrm[1] = c;
            nrm[2] = 0;
        }
    }
    func_800619B0(vtx, PC_ADDR(func_800639B0(mn->f2E)), mn->f34 * 16);
    if (flag) {
        vtx += mn->f34;
        for (i = 1; i < 4; i++) {
            func_800619B0(vtx, PC_ADDR(func_800639B0(mn->f2E)), mn->f34 * 32);
            vtx += mn->f34 * 2;
        }
    }
}
