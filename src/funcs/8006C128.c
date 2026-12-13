/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct {
    f32 x, y, z;
    u8 pad0C[0x30 - 0xC];
    MT mt[2];
    s32 fB0;
    s32 fB4;
    u8 padB8[4];
    u8 fBC, fBD, fBE;
    u8 padBF[0xD0 - 0xBF];
    struct PL *P32 fD0;
    u8 padD4[0x134 - 0xD4];
    s32 f134;
    u8 pad138[0x148 - 0x138];
    f32 f148;
    u8 pad14C[0x1DC - 0x14C];
    s32 f1DC;
    s32 f1E0;
    s32 f1E4;
    u8 pad1E8[0x224 - 0x1E8];
    u16 f224;
    u8 pad226[2];
} CAM;
typedef struct { u8 b[0x78]; } LT;
typedef struct PL {
    u8 pad0[0xC];
    s32 *P32 fC;
    f32 x, y, z;
    u8 pad1C[0x190 - 0x1C];
    LT lt[2];
    u8 pad280[0x558 - 0x280];
    s32 f558;
    u8 pad55C[4];
    s32 f560;
    u8 pad564[0x57C - 0x564];
    f32 f57C;
    f32 f580;
    u8 pad584[4];
    u32 f588;
    u8 pad58C[0x598 - 0x58C];
    s32 f598;
    u8 pad59C[0x64C - 0x59C];
    s32 f64C;
    u8 pad650[0x668 - 0x650];
} PL;
typedef struct { u8 b[0xD4]; } SB;
typedef struct { s32 x0, y0, x1, y1; u8 pad[16]; } VP;
extern CAM D_80090EA0[];
extern PL D_80170880[];
extern SB D_8016BE58[];
extern VP D_8017C968[];
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_80091968, D_80092B88, D_8017C950, D_8017C958, D_80173C1C, D_80185DB8;
#ifdef TARGET_PC
s32 xg2_no_lod(void); /* port/src/menu.cpp: Advanced > Disable LOD */
s32 xg2_look_bits(void); /* port/src/menu.cpp: the look cheats that are Graphics options on PC, as their bits */
#define D_80092B88 (D_80092B88 | xg2_look_bits()) /* (this file only reads it) */
#endif
extern u8 D_80185DBC, D_80185DBD, D_80185DBE;
extern f32 D_80178694, D_8017869C;
typedef struct { MT m[2]; } MT2;
extern MT2 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_80093A28[], D_800939B8[], D_80093B98[], D_80093B10[];
extern s32 D_80093EB0[], D_80093E98[], D_80093EA4[];
f32 sqrtf(f32);
void func_80068D2C(s32, f32, s32, f32, s32);
void func_80069A60(PL *, CAM *, s32, LT *, f32, f32, s32, s32);
void func_8006AE78(SB *, CAM *, s32, LT *, s32, s32);
void func_800693BC(PL *, CAM *);
void func_800974CC(s32, s32);
void func_800A69B4(CAM *);
void func_800AD77C(CAM *);
void func_8013595C(CAM *);
void func_8013F3BC(CAM *);
void func_800676DC(s32);
void func_800A84D4(s32);
void func_8012A4CC(s32);
#ifdef TARGET_PC
/* 60 fps: the camera matrix is copied into the matrix buffer, not written there: tag the copy so the renderer
   blends it with last frame's (port/src/interp.cpp) */
void xg2_mtx_tag(void *m, void *caller);
#endif

void func_8006C128(s32 v, f32 t, s32 a2, PC_PARAM_AS(s32, f32, a3), s32 a4) { PC_PARAM_BITS(s32, f32, a3)
    CAM *cam;
    PL *p;
    s32 *tbl;
    s32 i, lod, far, c, m, n, r, gr, b, k;
    f32 fz, dx, dy, dz, d;

    if (D_80090EA0[v].f1E4 != 0) {
        D_80093B08 = D_80093A28;
    } else {
        D_80093B08 = D_800939B8;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B98; }
    far = D_80090EA0[v].fB0 * t;
    fz = D_80090EA0[v].f148;
    if (D_80092B88 & 1) {
        far /= 2;
    }
    c = D_80090EA0[v].f134;
    k = 255 - c;
    r = D_80090EA0[v].fBC * k / 255 + c;
    gr = D_80090EA0[v].fBD * k / 255 + c;
    b = D_80090EA0[v].fBE * k / 255 + c;
    i = 995 - (995 - D_80090EA0[v].fB4) / 16;
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB080000; g->w1 = ((128000 / (1000 - i)) << 16) | ((((500 - i) << 8) / (1000 - i)) & 0xFFFF); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF8000000;
      g->w1 = (r << 24) | ((gr & 0xFF) << 16) | ((b & 0xFF) << 8) | 0xFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE2001E01; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE3001001; g->w1 = 0x8000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB0E0000; g->w1 = D_80090EA0[v].f224; }
    ((MT *)(D_8017C7F0 + D_8017C118))[D_80091E70] = D_80090EA0[v].mt[D_80091E70];
#ifdef TARGET_PC
    xg2_mtx_tag(&D_8017C7F0[D_8017C118].m[D_80091E70], (void *)0x8006C128);
#endif
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)&D_8017C7F0[D_8017C118].m[D_80091E70]; D_8017C118++; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B10; }
    if (D_80090EA0[v].f1E4 != 0) {
        Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x200;
    } else {
        Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400;
    }
    for (i = 0; i < D_80091968; i++) {
        if (D_80170880[i].f598 == 1) {
            continue;
        }
        switch (D_80170880[i].f588) {
        case 2:
        case 3:
        case 5:
            break;
        case 0:
        case 1:
        case 4:
            dx = D_80170880[i].x - D_80090EA0[v].x;
            dy = D_80170880[i].y - D_80090EA0[v].y;
            dz = D_80170880[i].z - D_80090EA0[v].z;
            if (D_80090EA0[v].f1E0 != 0) {
                tbl = D_80093EB0;
            } else if (D_8017C950 == 1 || D_8017C958 != 0) {
                tbl = D_80093E98;
            } else {
                tbl = D_80093EA4;
            }
            d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (D_8017C958 != 0) {
                if (d < 1630.0f) {
                    lod = 0;
                } else if (d < 2200.0f) {
                    lod = 1;
                } else if (d < 3100.0f) {
                    lod = 2;
                } else {
                    lod = 3;
                }
            } else if (d < 830.0f) {
                lod = tbl[0];
            } else if (d < 2700.0f) {
                lod = tbl[1];
            } else {
                lod = tbl[2];
            }
#ifdef TARGET_PC
            if (xg2_no_lod()) {
                lod = 0; /* the full model at any distance */
            }
#endif
            if (d < far) {
                if (&D_80170880[i] == D_80090EA0[v].fD0) {
                    if (D_80090EA0[v].f1DC != 1) {
                        switch (D_80170880[i].f64C) {
                        case 0:
                            func_80069A60(&D_80170880[i], &D_80090EA0[v], D_80170880[i].f558 * 3 / 4, &D_80170880[i].lt[D_80091E70], D_80170880[i].f57C, D_80170880[i].f580, lod, D_80170880[i].f560);
                            break;
                        case 1:
                            if (*D_80170880[i].fC == 0) {
                                func_80069A60(&D_80170880[i], &D_80090EA0[v], D_80170880[i].f558 * 3 / 4, &D_80170880[i].lt[D_80091E70], D_80170880[i].f57C, D_80170880[i].f580, lod, D_80170880[i].f560);
                            } else {
                                func_8006AE78(&D_8016BE58[i], &D_80090EA0[v], D_80170880[i].f558 * 3 / 4, &D_80170880[i].lt[D_80091E70], lod, D_80170880[i].f560);
                            }
                            break;
                        }
                    }
                } else {
                    switch (D_80170880[i].f64C) {
                    case 0:
                        func_80069A60(&D_80170880[i], &D_80090EA0[v], D_80170880[i].f558, &D_80170880[i].lt[D_80091E70], D_80170880[i].f57C, D_80170880[i].f580, lod, D_80170880[i].f560);
                        break;
                    case 1:
                        if (*D_80170880[i].fC == 0) {
                            func_80069A60(&D_80170880[i], &D_80090EA0[v], D_80170880[i].f558 * 3 / 4, &D_80170880[i].lt[D_80091E70], D_80170880[i].f57C, D_80170880[i].f580, lod, D_80170880[i].f560);
                        } else {
                            func_8006AE78(&D_8016BE58[i], &D_80090EA0[v], D_80170880[i].f558, &D_80170880[i].lt[D_80091E70], lod, D_80170880[i].f560);
                        }
                        break;
                    }
                }
            }
            if (d < far && &D_80170880[i] == D_80090EA0[v].fD0) {
                func_800693BC(&D_80170880[i], &D_80090EA0[v]);
            }
            break;
        }
    }
    if (D_80173C1C != 0) {
        func_8013F3BC(&D_80090EA0[v]);
    }
    func_800AD77C(&D_80090EA0[v]);
    if (D_80090EA0[v].f1E0 == 0 && D_8017C958 == 0) {
        func_8013595C(&D_80090EA0[v]);
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    func_800A69B4(&D_80090EA0[v]);
    func_800974CC(v, D_80091E70);
    func_80068D2C(v, t, a2, fz, a4);
    func_800676DC(v);
    func_800A84D4(v);
    if (D_80090EA0[v].fD0 != 0) {
        func_8012A4CC(D_80090EA0[v].fD0->f560);
    }
    n = D_80185DB8;
    if (n > 0) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3001801; g->w1 = 0x40; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x504340; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFCFFFFFF; g->w1 = 0xFFFDF6FB; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (D_80185DBC << 24) | (D_80185DBD << 16) | (D_80185DBE << 8) | (n & 0xFF); }
        { Gfx *g = D_80173CC0++;
          g->w0 = 0xE4000000 | (((u32)((D_8017C968[v].x0 + D_8017C968[v].x1) * 4 * D_80178694) & 0xFFF) << 12) | ((u32)((D_8017C968[v].y0 + D_8017C968[v].y1) * 4 * D_8017869C) & 0xFFF);
          g->w1 = (((u32)(D_8017C968[v].x0 * 4 * D_80178694) & 0xFFF) << 12) | ((u32)(D_8017C968[v].y0 * 4 * D_8017869C) & 0xFFF); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE1000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF1000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x100000; }
    }
    D_80093B08 = D_800939B8;
}
