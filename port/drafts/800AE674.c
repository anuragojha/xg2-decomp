typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 x, y, z; u16 flag; s16 s, t; u8 n[3]; u8 a; } Vtx;
typedef struct { s16 m[9]; s16 pad; s32 t[3]; } BM;
typedef struct { Gfx *P32 dl; s32 *P32 nv; s16 *P32 map; s16 (*P32 pos)[3]; s16 (*P32 tc)[2]; s8 (*P32 nrm)[3]; s32 f18; u16 *P32 skin; } SM;
typedef struct { s32 off; s32 f4; s32 f8; } AE;
extern Gfx *P32 D_80173CC0;
extern Vtx *P32 D_80178690;
extern BM *P32 D_8018F310;
extern SM *P32 D_8018F280[];
extern Vtx *P32 D_8018F2C0[];
extern AE *P32 D_8018F270;
extern u8 D_8018F2D0[];
void func_800B0B6C(s32, s32, s32, s32, s32, s32, void *);
#define gSPDisplayList(pkt, d) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(d); }
#define gSPSegment(pkt, s, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDB060000 | ((s) * 4); _g->w1 = (u32)(b); }

void func_800AE674(s32 id, s32 anim, s32 a2, s32 slot) {
    s8 * n;
    struct { s16 tmp[3]; BM mtx[34]; s16 pos[256][3]; u8 nrm[256][3]; } b;
    Vtx *vtx, *vt;
    u16 *p;
    u16 *skin;
    s32 f18;
    BM *mx;
    s32 nb, cnt, v, w, i;
    s32 x, y, z;

    D_8018F310 = b.mtx;
    /* (each matrix's pad halfword: nothing writes it (800AFF68), but 800B08A0 copies whole matrices into a global.
     * The N64 copies whatever its stack held there; each PC build would copy its own leftovers) */
    PC_DEFINED({ s32 k; for (k = 0; k < 34; k++) b.mtx[k].pad = 0; })
    skin = D_8018F280[id]->skin;
    f18 = D_8018F280[id]->f18;
    vtx = D_80178690;
    if (slot >= 0 && D_8018F2C0[slot] != 0) {
        gSPSegment(D_80173CC0++, 8, D_8018F2C0[slot]);
        gSPDisplayList(D_80173CC0++, D_8018F280[id]->dl);
        return;
    }
    if (anim >= 0) {
        anim = (s32)D_8018F270 + D_8018F270[anim].off;
    }
    p = skin + 4;
    nb = (s16)skin[3];
    D_80178690 += *D_8018F280[id]->nv;
    func_800B0B6C(f18, anim, a2, 0, 0, 0, D_8018F2D0);
    while (nb-- != 0) {
        do {
            cnt = p[0];
        } while (0);
        v = p[3];
        mx = &D_8018F310[(s16)p[2] + 1];
        for (; cnt != 0; cnt--, v++) {
            {
                s32 xx, yy, zz;
                xx = D_8018F280[id]->pos[v][0];
                yy = D_8018F280[id]->pos[v][1];
                zz = D_8018F280[id]->pos[v][2];
                b.pos[v][0] = ((mx->m[0] * xx + mx->m[1] * yy + mx->m[2] * zz) >> 12) + (mx->t[0] >> 4);
                b.pos[v][1] = ((mx->m[3] * xx + mx->m[4] * yy + mx->m[5] * zz) >> 12) + (mx->t[1] >> 4);
                b.pos[v][2] = ((mx->m[6] * xx + mx->m[7] * yy + mx->m[8] * zz) >> 12) + (mx->t[2] >> 4);
            }
            x = D_8018F280[id]->nrm[v][0] * 31.746031f;
            y = D_8018F280[id]->nrm[v][2] * -31.746031f;
            z = D_8018F280[id]->nrm[v][1] * 31.746031f;
            b.nrm[v][0] = (mx->m[0] * x + mx->m[1] * y + mx->m[2] * z) >> 12;
            b.nrm[v][1] = (mx->m[3] * x + mx->m[4] * y + mx->m[5] * z) >> 12;
            b.nrm[v][2] = (mx->m[6] * x + mx->m[7] * y + mx->m[8] * z) >> 12;
        }
        cnt = p[1];
        p += 4;
        for (; cnt != 0; cnt--) {
            v = *p++;
            w = *p++;
            {
                s32 xx, yy, zz;
                xx = D_8018F280[id]->pos[v][0];
                yy = D_8018F280[id]->pos[v][1];
                zz = D_8018F280[id]->pos[v][2];
                b.tmp[0] = ((mx->m[0] * xx + mx->m[1] * yy + mx->m[2] * zz) >> 12) + (mx->t[0] >> 4);
                b.tmp[1] = ((mx->m[3] * xx + mx->m[4] * yy + mx->m[5] * zz) >> 12) + (mx->t[1] >> 4);
                b.tmp[2] = ((mx->m[6] * xx + mx->m[7] * yy + mx->m[8] * zz) >> 12) + (mx->t[2] >> 4);
            }
            b.pos[v][0] = (b.tmp[0] * (0x10000 - w) + b.pos[v][0] * w) >> 16;
            b.pos[v][1] = (b.tmp[1] * (0x10000 - w) + b.pos[v][1] * w) >> 16;
            b.pos[v][2] = (b.tmp[2] * (0x10000 - w) + b.pos[v][2] * w) >> 16;
        }
    }
    {
    s16 (*pp)[3]; u8 (*nn)[3];
    for (v = 0; v < *D_8018F280[id]->nv; v++) {
        pp = b.pos; nn = b.nrm;
        vtx[v].x = pp[D_8018F280[id]->map[v]][0];
        vtx[v].y = pp[D_8018F280[id]->map[v]][1];
        vtx[v].z = pp[D_8018F280[id]->map[v]][2];
        vtx[v].s = D_8018F280[id]->tc[v][0] * 2;
        vtx[v].t = D_8018F280[id]->tc[v][1] * 2;
        vtx[v].n[0] = -nn[D_8018F280[id]->map[v]][0];
        vtx[v].n[1] = -nn[D_8018F280[id]->map[v]][1];
        vtx[v].n[2] = -nn[D_8018F280[id]->map[v]][2];
    }
    }
    gSPSegment(D_80173CC0++, 8, vtx);
    gSPDisplayList(D_80173CC0++, D_8018F280[id]->dl);
    if (slot >= 0) {
        D_8018F2C0[slot] = vtx;
    }
}
