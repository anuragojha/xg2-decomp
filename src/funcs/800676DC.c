/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { V3 p; u8 padC[0x40 - 0xC]; V3 dir; u8 pad4C[0x440 - 0x4C]; s32 f440; u8 pad444[0x450 - 0x444]; s32 f450; u8 pad454[0x558 - 0x454]; s32 f558; s32 f55C; s32 f560; u8 pad564[0x668 - 0x564]; } RC_;
typedef struct { V3 p; s32 *P32 fC_unused; } X_;
typedef struct RC { V3 p; s32 *P32 fC; u8 pad10[0x40 - 0x10]; V3 dir; u8 pad4C[0x440 - 0x4C]; s32 f440; u8 pad444[0x450 - 0x444]; s32 f450; u8 pad454[0x558 - 0x454]; s32 f558; u8 pad55C[0x560 - 0x55C]; s32 f560; u8 pad564[0x668 - 0x564]; } RC;
typedef struct { V3 a; V3 b; u8 pad18[0x30 - 0x18]; MT m[2]; u8 padB0[0xD0 - 0xB0]; RC *P32 fD0; u8 fD4[8]; u8 fDC[8]; u8 padE4[0x124 - 0xE4]; u8 f124[8]; u8 pad12C[0x1E4 - 0x12C]; s32 f1E4; u8 pad1E8[0x228 - 0x1E8]; } PL;
typedef struct { s32 x, y, w, h; f32 sx, sy, cx, cy; } VP;
typedef struct { u8 pad[0x16D8]; s32 f16D8; u8 pad16DC[0x16F4 - 0x16DC]; s32 f16F4; s32 f16F8[8]; } GS;
extern Gfx *P32 D_80173CC0;
extern PL D_80090EA0[];
extern RC D_80170880[];
extern GS D_80182EA8;
extern VP D_8017C968[];
extern s32 D_8017C958, D_80091E70, D_80091968;
void func_80057A94(MT *, MT *);
void func_80065224(Gfx *P32 *);
void func_80065274(Gfx *P32 *);
u32 func_80063F18(s32);
void func_80066574(Gfx *P32 *, const char *, s32, s32, ...);
void func_800577A8(MT *, V3 *, V3 *);
#ifdef TARGET_PC
f32 xg2_wide_factor(void); /* port/src/ultra.cpp: picture width / 4:3 width (1 at 4:3) */
#endif
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define gDPSetPrimDepth(pkt, z, dz) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xEE000000; _g->w1 = _SHIFTL(z, 16, 16) | _SHIFTL(dz, 0, 16); }

void func_800676DC(s32 p) {
    MT m;
    V3 v;
    V3 d;
    V3 w;
    PL *pl;
    RC *r;
    s32 i;
    s32 a;
    f32 h;

    pl = &D_80090EA0[p];
    if (D_80182EA8.f16D8 == 2 || pl->fD0 == 0) {
        return;
    }
    d.x = pl->b.x - pl->a.x;
    d.y = pl->b.y - pl->a.y;
    d.z = pl->b.z - pl->a.z;
    func_80057A94(&pl->m[D_80091E70], &m);
    func_80065224(&D_80173CC0);
    func_80063F18(0);
    func_80066574(&D_80173CC0, "/mzc", 0, 5, 0x00FFFFFF);
    RAW(0xE7000000, 0);
    RAW(0xE200001C, 0x00504A50);
    RAW(0xE2001D00, 4);
    for (i = 0; i < D_80091968; i++) {
        r = &D_80170880[i];
        if (r->f450 != 0) {
            continue;
        }
        if (i == pl->fD0->f560) {
            continue;
        }
        h = 32.0f;
        if (*r->fC == 0) {
            h = 64.0f;
        }
        v.x = r->p.x + r->dir.x * h - pl->a.x;
        v.y = r->p.y + r->dir.y * h - pl->a.y;
        v.z = r->p.z + r->dir.z * h - pl->a.z;
        w.x = -v.x;
        w.y = -v.y;
        w.z = -v.z;
        if (w.x * d.x + w.y * d.y + w.z * d.z >= 0.0f) {
            goto fail;
        }
        func_800577A8(&m, &v, &v);
        if (v.x <= -1.0f || v.x >= 1.0f || v.y <= -1.0f || v.y >= 1.0f || v.z <= 0.0f || v.z >= 1.0f) {
            goto fail;
        }
        if (D_8017C958 != 0) {
            pl->fD4[i] = v.z < 0.999f;
            pl->fDC[i] = v.z < 0.999f;
        } else {
            do {
                pl->fD4[i] = v.z < 0.99f;
                if (D_80182EA8.f16F4 != 0) {
                    pl->fDC[i] = v.z < 0.97f;
                } else {
                    pl->fDC[i] = 0;
                }
            } while (0);
        }
        if (D_80090EA0[p].f1E4 != 0) {
            v.x = D_8017C968[p].cx - v.x * D_8017C968[p].sx;
        } else {
            v.x = D_8017C968[p].cx + v.x * D_8017C968[p].sx;
        }
        v.y = D_8017C968[p].cy - v.y * D_8017C968[p].sy;
        if (!(v.x >= D_8017C968[p].x - 24) || !(v.x < D_8017C968[p].x + D_8017C968[p].w + 24) || !(v.y >= D_8017C968[p].y - 6) || !(v.y < D_8017C968[p].y + D_8017C968[p].h + 6)) {
            goto fail;
        }
#ifdef TARGET_PC
        /* widescreen: the marker is drawn flat (2D, kept in the 4:3 middle) at a place taken from the 3D view,
           which the port widens to the whole screen; move it out from the centre to stay over its bike */
        v.x = 160.0f + (v.x - 160.0f) * xg2_wide_factor();
#endif
        if (pl->f124[i] == 0) {
            continue;
        }
        a = pl->f124[i] * (255 - r->f558) / 255;
        if (a <= 0) {
            continue;
        }
        RAW(0xE7000000, 0);
        gDPSetPrimDepth(D_80173CC0++, (MIN(v.z, 1.0f) <= 0.0f ? 0.0f : MIN(v.z, 1.0f)) * 32767.0f, 0);
        if (D_80182EA8.f16F4 == 2) {
            func_80066574(&D_80173CC0, "lrd", a, (s32)v.x, (s32)v.y, 1, 1, r->f440);
        } else {
            func_80066574(&D_80173CC0, "lra", a, (s32)v.x, (s32)v.y, 1, 1, D_80182EA8.f16F8[i] + 21);
        }
        continue;
    fail:
        pl->fD4[i] = 0;
        pl->fDC[i] = 0;
    }
    RAW(0xE7000000, 0);
    RAW(0xE2001D00, 0);
    func_80065274(&D_80173CC0);
}
