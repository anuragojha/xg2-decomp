/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; u8 padC[0x1E0 - 0xC]; s32 f1E0; } CAM;
typedef struct { u8 a[16]; u8 b[16]; } LA;
typedef struct { u8 pad0[0x1C]; Gfx *P32 lod[3]; } MDL;
typedef struct { u8 pad0[0xC]; MDL *P32 fC; f32 x, y, z; } RF;
typedef struct {
    u8 pad0[0xC]; f32 x, y, z; Gfx *P32 f18; u8 pad1C[0x28 - 0x1C]; LA lt[2]; MT m; u8 padA8[0xC0 - 0xA8]; RF *P32 fC0;
    u8 padC4[0xD0 - 0xC4]; u8 fD0; u8 padD1[2]; u8 fD3; u8 padD4[0xE8 - 0xD4]; u16 fE8; u16 fEA; s16 fEC; u8 padEE[4]; s16 fF2;
} OB;
typedef struct { u8 pad0[0x38]; void *P32 f38; void *P32 f3C; void *P32 f40; void *P32 f44; } TX;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_8014D6F0[], D_8014D728[], D_8014D740[];
extern s32 D_8014D7A8[], D_8014D7B4[], D_8014D7C0[];
extern s32 D_8017C950, D_8017C958;
extern TX D_801747D0;
void func_80056C2C(MT *, void *, f32, f32, f32);
f32 sqrtf(f32);
#ifdef TARGET_PC
s32 xg2_no_lod(void); /* port/src/menu.cpp: Advanced > Disable LOD */
#endif
#define RAW(w0_, w1_) { Gfx *p = D_80178690++; p->w0 = (w0_); p->w1 = (w1_); }

void func_800FF198(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m;
    s32 *tbl;
    Gfx *dl;
    s32 lvl;
    f32 dx, dy, dz, d;

    o->f18 = D_80178690;
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    RAW(0xDA380003, (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64));
    RAW(0xDE000000, (u32)D_80093A98);
    RAW(0xDE000000, (u32)D_8014D6F0);
    RAW(0xDC08000A, (u32)o->lt[idx].a);
    RAW(0xDC08030A, (u32)o->lt[idx].b);
    dx = o->fC0->x - cam->x;
    dy = o->fC0->y - cam->y;
    dz = o->fC0->z - cam->z;
    if (cam->f1E0 != 0) {
        tbl = D_8014D7C0;
    } else if (D_8017C950 == 1) {
        tbl = D_8014D7A8;
    } else {
        tbl = D_8014D7B4;
    }
    d = sqrtf(dx * dx + dy * dy + dz * dz);
    if (d < 830.0f) {
        lvl = tbl[0];
    } else if (d < 2700.0f) {
        lvl = tbl[1];
    } else {
        lvl = tbl[2];
    }
    if (D_8017C958 != 0) {
        lvl = 0;
    }
#ifdef TARGET_PC
    if (xg2_no_lod()) {
        lvl = 0; /* the full model at any distance */
    }
#endif
    dl = 0;
    switch (lvl) {
    case 0:
        dl = o->fC0->fC->lod[0];
        break;
    case 1:
        dl = o->fC0->fC->lod[1];
        break;
    case 2:
        dl = o->fC0->fC->lod[2];
        break;
    }
    if (dl != 0) {
        switch (o->fEC) {
        case 1:
        case 3:
        case 4:
            RAW(0xDE000000, (u32)D_8014D728);
            RAW(0xFD900000, (u32)D_801747D0.f38);
            RAW(0xF5900000, 0x07014050);
            RAW(0xE6000000, 0);
            RAW(0xF3000000, 0x070FF400);
            RAW(0xE7000000, 0);
            RAW(0xF5800400, 0x00014050);
            RAW(0xF2000000, 0x0007C07C);
            RAW(0xF2000000 | (o->fE8 & 0xFFF), 0x0007C07C);
            RAW(0xF2000000 | ((o->fEA & 0xFFF) << 12), 0x010FC008);
            if (o->fF2 == 0) {
                RAW(0xFA000000, 0xC0404000 | o->fD3);
            } else if (o->fF2 == 1) {
                RAW(0xFA000000, 0x4040C000 | o->fD3);
            } else if (o->fF2 == 2) {
                RAW(0xFA000000, 0x40C04000 | o->fD3);
            } else if (o->fF2 == 3) {
                RAW(0xFA000000, 0x40C0C000 | o->fD3);
            }
            RAW(0xDE000000, (u32)dl);
            break;
        case 5:
        case 6:
        case 7:
            RAW(0xDE000000, (u32)D_8014D740);
            RAW(0xFD100000, (u32)D_801747D0.f3C);
            RAW(0xE8000000, 0);
            RAW(0xF5000100, 0x07000000);
            RAW(0xE6000000, 0);
            RAW(0xF0000000, 0x073FC000);
            RAW(0xE7000000, 0);
            RAW(0xFD100000, (u32)D_801747D0.f40);
            RAW(0xF5100000, 0x07014050);
            RAW(0xE6000000, 0);
            RAW(0xF3000000, 0x071FF200);
            RAW(0xE7000000, 0);
            RAW(0xF5080800, 0x00014050);
            RAW(0xF2000000, 0x0007C07C);
            RAW(0xFD100000, (u32)D_801747D0.f44);
            RAW(0xF5100080, 0x07014050);
            RAW(0xE6000000, 0);
            RAW(0xF3000000, 0x071FF200);
            RAW(0xE7000000, 0);
            RAW(0xF5080880, 0x01014050);
            RAW(0xF2000000, 0x0107C07C);
            RAW(0xF2000000 | ((o->fE8 & 0xFFF) << 12), 0x0007C07C);
            RAW(0xF2000000 | (o->fEA & 0xFFF), 0x0107C07C);
            RAW(0xFA000000, o->fD0);
            RAW(0xDE000000, (u32)dl);
            break;
        }
    }
    RAW(0xDF000000, 0);
}
