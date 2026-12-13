/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { V3 a; V3 b; u8 pad18[0xB0 - 0x18]; s32 fB0; s32 fB4; u8 padB8[0x1E4 - 0xB8]; s32 f1E4; u8 pad1E8[0x228 - 0x1E8]; } PL;
typedef struct { u8 pad0[0xC]; s32 mn[3]; s32 mx[3]; Gfx *P32 dl; } EN;
typedef struct { u8 pad0[0x18]; EN *P32 f18; s32 f1C; s32 f20; s32 f24; } OB_unused;
typedef struct { u8 pad0[0x18]; EN *P32 ents; u8 pad1C[4]; s32 idx; s32 cnt; } OB;
typedef struct LN { struct LN *P32 next; u8 pad4[0x84 - 4]; OB *P32 obj; } LN;
extern Gfx *P32 D_80173CC0;
extern PL D_80090EA0[];
extern Gfx D_80093B98[], D_80093A28[], D_800939B8[], D_80093B10[];
extern s32 D_801786B8;
extern LN *P32 D_80174BF8;
extern s32 D_80170874;
extern s32 D_8017C118, D_80091E70;
extern u8 *P32 D_8017C7F0;
void func_8013AB6C(void *, EN *, PL *, OB *, s32);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }
#define gSPFogPosition(pkt, mn, mx) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDB080000; _g->w1 = (((u32)(128000 / ((mx) - (mn))) & 0xFFFF) << 16) | ((u32)((500 - (mn)) * 256 / ((mx) - (mn))) & 0xFFFF); }

void func_80068D2C(s32 p, f32 scale) {
    f32 xs[2];
    f32 ys[2];
    f32 zs[2];
    V3 v;
    V3 d;
    s32 rad;
    LN *ln;
    OB *o;
    EN *e;
    s32 j;
    s32 k;

    gSPDisplayList(D_80173CC0++, D_80093B98);
    if (D_80090EA0[p].f1E4 != 0) {
        gSPDisplayList(D_80173CC0++, D_80093A28);
    } else {
        gSPDisplayList(D_80173CC0++, D_800939B8);
    }
    gSPDisplayList(D_80173CC0++, D_80093B10);
    rad = D_80090EA0[p].fB0 * scale;
    if (D_80090EA0[p].fB4 > 990) {
        gSPFogPosition(D_80173CC0++, 990, 1000);
        RAW(0xE7000000, 0);
        if (D_801786B8 != 0) {
            RAW(0xE200001C, 0x0C184A50);
        } else {
            RAW(0xE200001C, 0x0C1849D8);
        }
    } else {
        j = 995 - (995 - D_80090EA0[p].fB4) / 16;
        gSPFogPosition(D_80173CC0++, j, 1000);
        if (D_801786B8 != 0) {
            RAW(0xE200001C, 0xC8104A50);
        } else {
            RAW(0xE200001C, 0xC81049D8);
        }
    }
    d.x = D_80090EA0[p].b.x - D_80090EA0[p].a.x;
    d.y = D_80090EA0[p].b.y - D_80090EA0[p].a.y;
    d.z = D_80090EA0[p].b.z - D_80090EA0[p].a.z;
    RAW(0xE3001A01, 48);
    RAW(0xE3001801, 192);
    RAW(0xE7000000, 0);
    for (ln = D_80174BF8; ln != 0; ln = ln->next) {
        o = ln->obj;
        e = &o->ents[o->idx];
        for (j = 0; j < o->cnt; j++) {
            if (e->mn[0] - D_80090EA0[p].a.x < rad && e->mn[1] - D_80090EA0[p].a.y < rad && e->mn[2] - D_80090EA0[p].a.z < rad &&
                -rad < e->mx[0] - D_80090EA0[p].a.x && -rad < e->mx[1] - D_80090EA0[p].a.y && -rad < e->mx[2] - D_80090EA0[p].a.z) {
                xs[0] = e->mn[0] - D_80090EA0[p].a.x;
                xs[1] = e->mx[0] - D_80090EA0[p].a.x;
                ys[0] = e->mn[1] - D_80090EA0[p].a.y;
                ys[1] = e->mx[1] - D_80090EA0[p].a.y;
                zs[0] = e->mn[2] - D_80090EA0[p].a.z;
                zs[1] = e->mx[2] - D_80090EA0[p].a.z;
                for (k = 0; k < 8; k++) {
                    v.x = xs[k & 1];
                    v.y = ys[(k & 2) >> 1];
                    v.z = zs[(k & 4) >> 2];
                    if (d.x * v.x + d.y * v.y + d.z * v.z >= 0.0f) {
                        func_8013AB6C(D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64, e, &D_80090EA0[p], o, D_80170874);
                        gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64, 3);
                        gSPDisplayList(D_80173CC0++, e->dl);
                        D_8017C118++;
                        break;
                    }
                }
            }
            e++;
        }
    }
    RAW(0xE3001801, 64);
    RAW(0xE7000000, 0);
}
