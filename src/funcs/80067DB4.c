/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { MT m[2]; } MT2;
typedef struct {
    u8 pad0[0x398];
    f32 f398, f39C, f3A0;
    u8 pad3A4[0x648 - 0x3A4];
    f32 f648;
} PL;
typedef struct {
    f32 x, y, z;
    f32 fC, f10, f14;
    f32 f18, f1C, f20;
    u8 pad24[0x30 - 0x24];
    MT mt[2];
    s32 fB0;
    s32 fB4;
    u8 padB8[4];
    u8 fBC, fBD, fBE;
    u8 padBF[0xD0 - 0xBF];
    PL *P32 fD0;
    u8 padD4[0x134 - 0xD4];
    s32 f134;
    u8 pad138[0x144 - 0x138];
    f32 f144;
    f32 f148;
    u8 pad14C[0x1D8 - 0x14C];
    u8 f1D8, f1D9, f1DA, f1DB;
    s32 f1DC;
    s32 f1E0;
    s32 f1E4;
    u8 pad1E8[0x220 - 0x1E8];
    f32 f220;
    u16 f224;
    u8 pad226[2];
} CAM;
typedef struct { s32 x0, y0, x1, y1; u8 pad[16]; } VP;
typedef struct { u8 pad0[0xC]; s32 mn[3]; s32 mx[3]; u32 dl; } BX;
typedef struct { u8 pad0[0x18]; BX *P32 bx; u8 pad1C[4]; s32 n; } OB;
typedef struct ND { struct ND *P32 next; u8 pad4[0x80]; OB *P32 ob; } ND;
extern CAM D_80090EA0[];
extern VP D_8017C968[];
extern Gfx *P32 D_80173CC0, *P32 D_80174BE8, *P32 D_80173D0C, *P32 D_80178698;
extern s32 D_8017C118, D_80091E70, D_80091E74, D_80092B88, D_80185DB8, D_80170874;
#ifdef TARGET_PC
s32 xg2_look_bits(void); /* port/src/menu.cpp: the look cheats that are Graphics options on PC, as their bits */
#define D_80092B88 (D_80092B88 | xg2_look_bits()) /* (this file only reads it) */
#endif
extern MT2 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_80093A28[], D_800939B8[], D_80093B98[], D_80093B10[];
extern MT D_80185D78;
extern ND *P32 D_80174BF8;
f32 sqrtf(f32);
void func_800AAEFC(PC_DECL_AS(u8, s32), PC_DECL_AS(u8, s32), VP *, CAM *, f32, s32, s32, s32, s32, s32);
void func_800AAFD0(PC_DECL_AS(u8, s32), PC_DECL_AS(u8, s32), CAM *, f32, s32, s32, s32, s32, s32);
void func_8007B55C(MT *, f32, f32, f32);
void func_8007B118(MT *, u16 *, f32, f32, f32, f32, f32);
void func_8007B30C(MT *, f32, f32, f32, f32);
void func_8007ABD8(MT *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_8007A210(MT *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007AC38(MT *, MT *, MT *);
s32 func_80058940(s32);
void func_8013AB6C(MT *, BX *, CAM *, OB *, s32);
#ifdef TARGET_PC
/* 60 fps: the camera matrix is copied into the matrix buffer, not written there: tag the copy so the renderer
   blends it with last frame's (port/src/interp.cpp) */
void xg2_mtx_tag(void *m, void *caller);
#endif

void func_80067DB4(s32 v, f32 t, s32 a2, f32 fz) {
    MT mp;
    MT ms;
    f32 dir[3];
    f32 c[3];
    f32 cx[2];
    f32 cy[2];
    f32 cz[2];
    MT mr;
    f32 up[3];
    u16 pn;
    s32 far;
    s32 r, g, b, k, n, m, i, j;
    f32 add, f;
    PL *pl;
    ND *nd;
    OB *ob;
    BX *bx;
    Gfx *tp;

    D_80090EA0[v].f220 = t;
    if (D_80090EA0[v].f1E4 != 0) {
        D_80093B08 = D_80093A28;
    } else {
        D_80093B08 = D_800939B8;
    }
    D_80185DB8 = 0;
    n = D_80090EA0[v].f134;
    k = 255 - n;
    r = D_80090EA0[v].fBC * k / 255 + n;
    g = D_80090EA0[v].fBD * k / 255 + n;
    b = D_80090EA0[v].fBE * k / 255 + n;
    if (D_80090EA0[v].f1E0 == 0) {
        if (D_80090EA0[v].f1DC == 4) {
            add = D_80090EA0[v].f144;
        } else {
            pl = D_80090EA0[v].fD0;
            f = sqrtf(pl->f398 * pl->f398 + pl->f39C * pl->f39C + pl->f3A0 * pl->f3A0) * 0.25f;
            add = D_80090EA0[v].f144 * f;
            if (pl != 0) {
                add += pl->f648 * 25.0f;
            }
        }
        if (D_80092B88 & 0x20) {
            fz += add * 5.0f;
        } else {
            fz += add;
        }
    }
    fz = ((fz <= 350.0f ? fz : 350.0f) <= 10.0f) ? 10.0f : (fz <= 350.0f ? fz : 350.0f);
    D_80090EA0[v].f148 = fz;
    func_800AAEFC(PC_NUM_AS(u8, D_80090EA0[v].f1D8), PC_NUM_AS(u8, D_80090EA0[v].f1D9), &D_8017C968[v], &D_80090EA0[v], fz, r, g, b, D_80090EA0[v].f134, 1);
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xE3000A01; gp->w1 = 0; }
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xDE000000; gp->w1 = (u32)D_80093B98; }
    func_8007B55C(&ms, 1.0f, 1.0f, 1.0f);
    far = D_80090EA0[v].fB0 * t;
    if (D_80092B88 & 1) {
        far /= 2;
    }
    if (D_80090EA0[v].f1E0 != 0) {
        func_8007B118(&mp, &pn, fz, 2.1111112f, 100.0f, far, 0.2f);
    } else {
        func_8007B118(&mp, &pn, fz, (f32)D_8017C968[v].x1 / (f32)D_8017C968[v].y1, 40.0f, far, 0.2f);
    }
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xDB0E0000; gp->w1 = pn; }
    D_80090EA0[v].f224 = pn;
    func_8007B30C(&D_80185D78, 0.0f, 0.0f, 1.0f, 0.0f);
    up[0] = D_80090EA0[v].f18;
    up[1] = D_80090EA0[v].f1C;
    up[2] = D_80090EA0[v].f20;
    if (D_80092B88 & 0x10) {
        func_8007B30C(&mr, -D_80091E74, D_80090EA0[v].fC - D_80090EA0[v].x, D_80090EA0[v].f10 - D_80090EA0[v].y, D_80090EA0[v].f14 - D_80090EA0[v].z);
        func_8007ABD8(&mr, up[0], up[1], up[2], &up[0], &up[1], &up[2]);
    }
    func_8007A210(&D_80090EA0[v].mt[D_80091E70], 0.0f, 0.0f, 0.0f, D_80090EA0[v].fC - D_80090EA0[v].x, D_80090EA0[v].f10 - D_80090EA0[v].y, D_80090EA0[v].f14 - D_80090EA0[v].z, up[0], up[1], up[2]);
    func_8007AC38(&D_80090EA0[v].mt[D_80091E70], &ms, &D_80090EA0[v].mt[D_80091E70]);
    func_8007AC38(&D_80090EA0[v].mt[D_80091E70], &mp, &D_80090EA0[v].mt[D_80091E70]);
    ((MT *)(D_8017C7F0 + D_8017C118))[D_80091E70] = D_80090EA0[v].mt[D_80091E70];
#ifdef TARGET_PC
    xg2_mtx_tag(&D_8017C7F0[D_8017C118].m[D_80091E70], (void *)0x80067DB4);
#endif
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xDA380007; gp->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; D_8017C118++; }
    func_800AAFD0(PC_NUM_AS(u8, D_80090EA0[v].f1DA), PC_NUM_AS(u8, D_80090EA0[v].f1DB), &D_80090EA0[v], fz, r, g, b, D_80090EA0[v].f134, 1);
    if (D_80090EA0[v].fB4 >= 991) {
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xDB080000; gp->w1 = 0x3200CF00; }
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xE7000000; gp->w1 = 0; }
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xE200001C; gp->w1 = 0x0C183078; }
    } else {
        i = 995 - (995 - D_80090EA0[v].fB4) / 16;
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xDB080000; gp->w1 = ((128000 / (1000 - i)) << 16) | ((((500 - i) << 8) / (1000 - i)) & 0xFFFF); }
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xE200001C; gp->w1 = 0xC8103078; }
    }
    tp = D_80174BE8;
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xF8000000; gp->w1 = (r << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | 0xFF; }
    { Gfx *gp = tp++; gp->w0 = 0xF2000000 | ((u32)(f32)D_80091E74 & 0xFFF); gp->w1 = 0; }
    { Gfx *gp = tp++; gp->w0 = 0xF2000000 | (((u32)(D_80091E74 * 1.5f) & 0xFFF) << 12); gp->w1 = 0x01000000; }
    {
        Gfx *gp = D_80173D0C;
        gp->w0 = 0xF2000000 | (((u32)(2.0f * D_80091E74) & 0xFFF) << 12);
        gp->w1 = 0;
    }
    tp = D_80178698;
#ifdef TARGET_PC
    /* (two random numbers in one expression: C fixes no order; the N64 draws the left one first. tools/evalorder.py) */
    { Gfx *gp = tp++; u32 s = (func_80058940(256) & 0xFFF) << 12; gp->w0 = 0xF2000000 | s | (func_80058940(256) & 0xFFF); gp->w1 = 0; }
#else
    { Gfx *gp = tp++; gp->w0 = 0xF2000000 | ((func_80058940(256) & 0xFFF) << 12) | (func_80058940(256) & 0xFFF); gp->w1 = 0; }
#endif
    { Gfx *gp = tp++; gp->w0 = 0xFB000000; gp->w1 = func_80058940(256) & 0xFF; }
    ((MT *)(D_8017C7F0 + D_8017C118))[D_80091E70] = D_80090EA0[v].mt[D_80091E70];
#ifdef TARGET_PC
    xg2_mtx_tag(&D_8017C7F0[D_8017C118].m[D_80091E70], (void *)0x80067DB5);
#endif
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xDA380007; gp->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; D_8017C118++; }
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xDA380003; gp->w1 = (u32)&D_80185D78; }
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xDE000000; gp->w1 = (u32)D_80093B10; }
    if (D_80090EA0[v].f1E4 != 0) {
        Gfx *gp = D_80173CC0++; gp->w0 = 0xD9FFFFFF; gp->w1 = 0x200;
    } else {
        Gfx *gp = D_80173CC0++; gp->w0 = 0xD9FFFFFF; gp->w1 = 0x400;
    }
    if (D_80092B88 & 1) {
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xE7000000; gp->w1 = 0; }
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xE3001201; gp->w1 = 0; }
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xE200001C; gp->w1 = 0x0C193078; }
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xF9000000; gp->w1 = 0x10101010; }
        { Gfx *gp = D_80173CC0++; gp->w0 = 0xE2001E01; gp->w1 = 1; }
    }
    dir[0] = D_80090EA0[v].fC - D_80090EA0[v].x;
    dir[1] = D_80090EA0[v].f10 - D_80090EA0[v].y;
    dir[2] = D_80090EA0[v].f14 - D_80090EA0[v].z;
    if (D_80092B88 & 1) {
        far /= 2;
    }
    for (nd = D_80174BF8; nd != 0; nd = nd->next) {
        ob = nd->ob;
        bx = ob->bx;
        for (i = 0; i < ob->n; bx++, i++) {
            if (bx->mn[0] - D_80090EA0[v].x < far && bx->mn[1] - D_80090EA0[v].y < far && bx->mn[2] - D_80090EA0[v].z < far
                && -far < bx->mx[0] - D_80090EA0[v].x && -far < bx->mx[1] - D_80090EA0[v].y && -far < bx->mx[2] - D_80090EA0[v].z) {
                cx[0] = bx->mn[0] - D_80090EA0[v].x;
                cx[1] = bx->mx[0] - D_80090EA0[v].x;
                cy[0] = bx->mn[1] - D_80090EA0[v].y;
                cy[1] = bx->mx[1] - D_80090EA0[v].y;
                cz[0] = bx->mn[2] - D_80090EA0[v].z;
                cz[1] = bx->mx[2] - D_80090EA0[v].z;
                for (j = 0; j < 8; j++) {
                    c[0] = cx[j & 1];
                    c[1] = cy[(j & 2) >> 1];
                    c[2] = cz[(j & 4) >> 2];
                    if (dir[0] * c[0] + dir[1] * c[1] + dir[2] * c[2] >= 0.0f) {
                        func_8013AB6C(&D_8017C7F0[D_8017C118].m[D_80091E70], bx, &D_80090EA0[v], ob, D_80170874);
                        { Gfx *gp = D_80173CC0++; gp->w0 = 0xDA380003; gp->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; }
                        { Gfx *gp = D_80173CC0++; gp->w0 = 0xDE000000; gp->w1 = bx->dl; }
                        D_8017C118++;
                        break;
                    }
                }
            }
        }
    }
    D_80093B08 = D_800939B8;
    { Gfx *gp = D_80173CC0++; gp->w0 = 0xE7000000; gp->w1 = 0; }
}
