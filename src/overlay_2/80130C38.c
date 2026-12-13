/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } CAM;
typedef struct { u8 pad0[0xC]; f32 x, y, z; Gfx *P32 f18; u8 pad1C[8]; MT m; u8 pad64[0x9C - 0x64]; s32 f9C; u8 padA0[0xC]; s32 fAC, fB0, fB4, fB8, fBC; } OB;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_80160220[], D_8015DF38[], D_8015D718[], D_8015FFB8[];
void func_80056C2C(MT *, void *, f32, f32, f32);

void func_80130C38(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m1;
    MT m2;
    s32 r, g, b;

    o->f18 = D_80178690;
    if (o->f9C == 0) {
        Gfx *p = D_80178690++; p->w0 = 0xDF000000; p->w1 = 0;
        return;
    }
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    { Gfx *p = D_80178690++; p->w0 = 0xDA380003; p->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *p = D_80178690++; p->w0 = 0xDE000000; p->w1 = (u32)D_80093A98; }
    { Gfx *p = D_80178690++; p->w0 = 0xDE000000; p->w1 = (u32)D_80160220; }
    { Gfx *p = D_80178690++; p->w0 = 0xFD900000; p->w1 = (u32)D_8015DF38; }
    { Gfx *p = D_80178690++; p->w0 = 0xF5900100; p->w1 = 0x07018060; }
    { Gfx *p = D_80178690++; p->w0 = 0xE6000000; p->w1 = 0; }
    { Gfx *p = D_80178690++; p->w0 = 0xF3000000; p->w1 = 0x073FF200; }
    { Gfx *p = D_80178690++; p->w0 = 0xE7000000; p->w1 = 0; }
    { Gfx *p = D_80178690++; p->w0 = 0xF5800900; p->w1 = 0x01018060; }
    { Gfx *p = D_80178690++; p->w0 = 0xF2000000; p->w1 = 0x010FC0FC; }
    { Gfx *p = D_80178690++; p->w0 = 0xFD900000; p->w1 = (u32)D_8015D718; }
    { Gfx *p = D_80178690++; p->w0 = 0xF5900000; p->w1 = 0x07018060; }
    { Gfx *p = D_80178690++; p->w0 = 0xE6000000; p->w1 = 0; }
    { Gfx *p = D_80178690++; p->w0 = 0xF3000000; p->w1 = 0x073FF200; }
    { Gfx *p = D_80178690++; p->w0 = 0xE7000000; p->w1 = 0; }
    { Gfx *p = D_80178690++; p->w0 = 0xF5800800; p->w1 = 0x00018060; }
    { Gfx *p = D_80178690++; p->w0 = 0xF2000000; p->w1 = 0x000FC0FC; }
    switch (o->fBC) {
    case 0:
        r = 255; g = 0; b = 255;
        break;
    case 1:
        r = 0; g = 0; b = 255;
        break;
    case 2:
        r = 0; g = 255; b = 0;
        break;
    case 3:
        r = 255; g = 255; b = 0;
        break;
    default:
        r = 255; g = 0; b = 0;
        break;
    }
    { Gfx *p = D_80178690++; p->w0 = 0xFA000000; p->w1 = (r << 24) | (g << 16) | (b << 8) | 0xFF; }
    { Gfx *p = D_80178690++; p->w0 = 0xF2000000 | ((o->fAC & 0xFFF) << 12) | (o->fB0 & 0xFFF); p->w1 = 0x000FC0FC; }
    { Gfx *p = D_80178690++; p->w0 = 0xF2000000 | ((o->fB4 & 0xFFF) << 12) | (o->fB8 & 0xFFF); p->w1 = 0x010FC0FC; }
    { Gfx *p = D_80178690++; p->w0 = 0xDE000000; p->w1 = (u32)D_8015FFB8; }
    { Gfx *p = D_80178690++; p->w0 = 0xDF000000; p->w1 = 0; }
}
