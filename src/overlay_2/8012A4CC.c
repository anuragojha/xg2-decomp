/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 x, y, w, h; u8 pad[16]; } RC;
typedef struct { u8 pad0[1352]; f32 f548; u8 pad54C[4]; u8 c[3]; u8 pad553[21]; void *P32 f568; u8 pad56C[252]; } PL;
extern Gfx *P32 D_80173CC0;
extern PL D_80170880[];
extern u8 D_80090EA0[];
extern s32 D_8017C950;
extern RC D_8017C968[];
extern u8 D_8015CF20[];
extern f32 D_80178694, D_8017869C;

#define _SHIFTL(v_, s_, w_) ((u32)(((u32)(v_) & ((0x01 << (w_)) - 1)) << (s_)))
#define gImmp1(pkt, c, p0) { Gfx *_g = (Gfx *)(pkt); _g->w0 = _SHIFTL(c, 24, 8); _g->w1 = (unsigned int)(p0); }
#define gSPTextureRectangle(pkt, xl, yl, xh, yh, tile, s0, t0, dsdx, dtdy) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12)); _g->w1 = (_SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12)); gImmp1(pkt, 0xE1, (_SHIFTL(s0, 16, 16) | _SHIFTL(t0, 0, 16))); gImmp1(pkt, 0xF1, (_SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16))); }

void func_8012A4CC(s32 n) {
    PL *p = &D_80170880[n];
    s32 i;
    RC *r;

    if (p->f548 == 0.0f) {
        return;
    }
    if (p->f568 == 0) {
        return;
    }
    i = (u32)((u8 *)p->f568 - D_80090EA0) / 552;
    if (i < 0 || i >= D_8017C950) {
        return;
    }
    r = &D_8017C968[i];
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015CF20; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (p->c[0] << 24) | (p->c[1] << 16) | (p->c[2] << 8) | ((u32)(p->f548 * 255.0f) & 0xFF); }
    gSPTextureRectangle(D_80173CC0++, (r->x << 2) * D_80178694, (r->y << 2) * D_8017869C, ((r->w + r->x) << 2) * D_80178694, ((r->h + r->y) << 2) * D_8017869C, 0, 0, 0, 0, 0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
}