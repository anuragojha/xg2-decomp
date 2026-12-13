/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; u8 pad0C[0xB4 - 0xC]; s32 fB4; } CAM;
typedef struct { u8 pad0[0xC]; f32 x, y, z; Gfx *P32 f18; u8 pad1C[0xC]; f32 f28, f2C, f30, f34, f38, f3C; u32 f40, f44; u8 f48, f49, f4A; } OB;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118, D_800B2A20;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_800B2D00[], D_800B2D28[];
void func_80056E5C(MT *, f32, f32, f32);
void func_800568E8(MT *, f32);
void func_80056850(MT *, f32);
void func_80056980(MT *, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);

#define _SHIFTL(v, s, w) (((u32)(v) & ((0x01 << (w)) - 1)) << (s))
#define gSPFogPosition(pkt, min, max) { Gfx *_g = (pkt); _g->w0 = 0xDB080000; _g->w1 = (_SHIFTL((128000 / ((max) - (min))), 16, 16) | _SHIFTL(((500 - (min)) * 256 / ((max) - (min))), 0, 16)); }

void func_8009BB50(CAM * P32 cam, OB * P32 o_A, s32 idx) { OB * o = o_A;
    MT m1;
    MT m2;
    MT m3;
    MT *p;
    f32 k;
    s32 fmin;

    o->f18 = D_80178690;
    { Gfx *g = D_80178690++; g->w0 = 0xDB080000; g->w1 = 0x3200CF00; }
    p = &m3;
    func_80056E5C(p, o->f28, o->f2C, o->f30);
    if (D_800B2A20 != 0) {
        k = 90.0f;
        func_800568E8(&m1, k);
        func_80056EA8(p, &m1, &m2);
        p = &m2;
        func_80056850(&m1, k);
        func_80056EA8(p, &m1, p);
        func_80056980(&m1, k);
        func_80056EA8(p, &m1, p);
        func_80058294(&m1, o->f34, o->f38, o->f3C, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    } else {
        func_80058294(&m1, o->x - cam->x, 0.0f, o->z - cam->z, o->f34, o->f38, o->f3C);
    }
    func_80056EA8(p, &m1, &m1);
    func_80056C2C(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B2D00; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (o->f48 << 24) | (o->f49 << 16) | (o->f4A << 8) | 0xFF; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = o->f40; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5100000; g->w1 = 0x07018050; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x075FF100; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5101000; g->w1 = 0x00018050; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0007C0BC; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = o->f44; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900180; g->w1 = 0x07018050; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x0717F400; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800580; g->w1 = 0x01018050; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C0BC; }
    { Gfx *g = D_80178690++; g->w0 = 0x01004008; g->w1 = (u32)D_800B2D28; }
    { Gfx *g = D_80178690++; g->w0 = 0x06000204; g->w1 = 0x406; }
    fmin = 995 - (995 - cam->fB4) / 16;
    gSPFogPosition(D_80178690++, fmin, 1000);
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
