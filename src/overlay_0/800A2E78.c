/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 l[2][16]; } LA;
typedef struct { u8 pad0[4]; s16 f4; u8 pad6[0xE]; f32 f14, x, y, z; } OB;
typedef struct { void *P32 dl[3]; u8 padC[0x28]; f32 a[3]; f32 b[3]; } MD;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_8017C118, D_8017C114, D_80091E70, D_800B3320;
extern u8 *P32 D_8017C7F0;
extern LA D_8017C1B0[][2];
extern MD *P32 D_801822E0[];
extern f32 D_8018D648[3];
extern OB *P32 D_8018D644;
extern f32 D_8018D718, D_8018D71C, D_8018D720, D_8018D724, D_8018D728, D_8018D72C, D_8018D730, D_8018D734, D_8018D738;
f32 fabsf(f32);
s16 func_80058940(s32);
s32 func_800A194C(OB *);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007B820(void *, f32, f32, f32);
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPPopMatrix(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xD8380002; _g->w1 = 64; }
#define gSPEndDisplayList(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDF000000; _g->w1 = 0; }
#define gSPSegment(pkt, s, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDB060000 | ((s) * 4); _g->w1 = (u32)(b); }
#define gSPLookAtX(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08000A; _g->w1 = (u32)(l); }
#define gSPLookAtY(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08030A; _g->w1 = (u32)(l); }
#define gSPLookAt(pkt, la) { gSPLookAtX(pkt, la); gSPLookAtY(pkt, (u8 *)(la) + 16); }
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_800A2E78(OB * P32 o) {
    MT m;
    f32 save[3];
    MD *md;
    LA *la;
    u8 *m0, *m1, *m2;
    f32 s, k;

    m0 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m1 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    m2 = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    la = &D_8017C1B0[D_8017C114++][D_80091E70];
    if (o->f4 == 13) {
        md = D_801822E0[D_800B3320];
    } else if (o->f4 == 39) {
        md = D_801822E0[0];
    } else {
        md = D_801822E0[o->f4 - 14];
    }
    if (o->f4 == 39) {
        save[0] = o->x;
        save[1] = o->y;
        save[2] = o->z;
        s = o->f14;
        k = fabsf(s - 1.0f) * 0.01f;
        o->x += (func_80058940(256) - 128) * k;
        o->y += (func_80058940(256) - 128) * k;
        o->z += (func_80058940(256) - 128) * k;
        o->f14 = 1.0f;
        if (func_800A194C(o) == 0) {
            return;
        }
        D_8018D648[0] = o->x;
        D_8018D648[1] = o->y;
        D_8018D648[2] = o->z;
        o->x = save[0];
        o->y = save[1];
        o->z = save[2];
        o->f14 = s;
    } else {
        if (func_800A194C(o) == 0) {
            return;
        }
        D_8018D648[0] = o->x;
        D_8018D648[1] = o->y;
        D_8018D648[2] = o->z;
    }
    D_8018D644 = o;
    if (o->x == D_8018D718 && o->y == D_8018D71C && o->z == D_8018D720) {
        func_8007A6D8(&m, la, D_8018D718 - D_8018D730, D_8018D71C - D_8018D734, D_8018D720 - D_8018D738, o->x, o->y, o->z, D_8018D724, D_8018D728, D_8018D72C);
    } else {
        func_8007A6D8(&m, la, D_8018D718, D_8018D71C, D_8018D720, o->x, o->y, o->z, D_8018D724, D_8018D728, D_8018D72C);
    }
    gSPLookAt(D_80173CC0++, la);
    gSPSegment(D_80173CC0++, 4, D_80178690);
    gSPSegment(D_80173CC0++, 6, D_80178690);
    gSPSegment(D_80173CC0++, 7, D_80178690);
    gSPSegment(D_80173CC0++, 8, D_80178690);
    gSPEndDisplayList(D_80178690++);
    RAW(0xE200001C, 0xC8103078);
    RAW(0xFC127FFF, 0xFFFFF238);
    func_8007B820(m0, -(md->a[0] + md->b[0]) * 0.5f, -(md->a[1] + md->b[1]) * 0.5f, -(md->a[2] + md->b[2]) * 0.5f);
    func_8007B820(m1, md->a[0], md->a[1], md->a[2]);
    func_8007B820(m2, md->b[0], md->b[1], md->b[2]);
    gSPMatrix(D_80173CC0++, m0, 1);
    gSPDisplayList(D_80173CC0++, md->dl[0]);
    gSPMatrix(D_80173CC0++, m1, 0);
    gSPDisplayList(D_80173CC0++, md->dl[1]);
    gSPPopMatrix(D_80173CC0++);
    gSPMatrix(D_80173CC0++, m2, 0);
    gSPDisplayList(D_80173CC0++, md->dl[2]);
    gSPPopMatrix(D_80173CC0++);
}
