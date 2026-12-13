typedef struct { f32 x, y, z; } V3;
typedef struct { u8 type, flags; s16 h2; s32 x4, x8, xC, x10, x14; u8 b18, b19, b1A, b1B; s16 h1C, h1E, h20, h22, h24, h26; u8 b28, b29, b2A, b2B; s16 h2C, h2E; s8 b30, b31, b32, b33, b34, b35; s16 h36; } SR;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[0x14]; u8 b2C, b2D, b2E, b2F; f32 f30, f34, f38, f3C; V3 v40; f32 f4C; s32 x50; u8 pad54[0xEC - 0x54]; V3 vEC; V3 vF8; f32 f104; f32 f108, f10C; s32 x110, x114, x118, x11C, x120, x124, x128, x12C, x130, x134, x138; f32 f13C; u8 b140, b141, b142, b143, b144, b145, b146, b147; f32 f148, f14C; s32 x150, x154, x158; } OB;
extern s32 D_80091FD0, D_80091FCC, D_8016B6A8;
OB *P32 func_800978BC(s32); s32 func_800ABE68(s32); void func_80056788(f32 *, f32 *, f32 *);
void func_8012FA04(); void func_80130494();
s32 func_8012F650(SR * P32 a) {
    SR *r = a;
    OB *o;
    s16 h2, h1C, h1E, h20, h22, h24, h26, h2C, h2E, h36;
    s32 x4, x8, xC, x10, x14;
    s32 sq;
    if (!(r->flags & D_80091FD0)) {
        return 56;
    }
    o = func_800978BC(348);
    if (o == 0) {
        return 56;
    }
    h2 = r->h2; x4 = r->x4; x8 = r->x8; xC = r->xC; x10 = r->x10; x14 = r->x14;
    h1C = r->h1C; h1E = r->h1E; h20 = r->h20; h22 = r->h22; h24 = r->h24; h26 = r->h26; h2C = r->h2C; h2E = r->h2E; h36 = r->h36;
    r->h2 = h2; r->x4 = x4; r->x8 = x8; r->xC = xC; r->x10 = x10; r->x14 = x14;
    r->h1C = h1C; r->h1E = h1E; r->h20 = h20; r->h22 = h22; r->h24 = h24; r->h26 = h26; r->h2C = h2C; r->h2E = h2E; r->h36 = h36;
    D_8016B6A8 = func_800ABE68(0x10013);
    if (D_80091FCC != 0) {
        r->x4 = -r->x4;
        r->b30 = -r->b30;
        r->b33 = -r->b33;
    }
    o->fn0 = func_8012FA04;
    o->fn4 = func_80130494;
    o->x = r->x4;
    o->y = r->x8;
    o->z = r->xC;
    o->f30 = r->x4;
    o->f34 = r->x8;
    o->f38 = r->xC;
    o->x134 = 0;
    o->f108 = r->x10;
    o->f10C = r->x14 * 1.5258789e-05f;
    o->x110 = r->h2 & 0x3FFF;
    o->x114 = 0;
    { f32 t; o->f13C = r->b1B; t = o->f13C * 0.01f; o->f13C = r->x10 * t; }
    o->x158 = r->b2B;
    o->x128 = r->h24;
    o->x12C = r->h26;
    o->b140 = r->b18;
    o->b141 = r->b19;
    o->b142 = r->b1A;
    o->b144 = r->b28;
    o->b145 = r->b29;
    o->b146 = r->b2A;
    o->b2C = r->b18;
    o->b2D = r->b19;
    o->b2E = r->b1A;
    sq = r->h20 * r->h20;
    o->f3C = sq;
    o->f4C = r->h22 * 3.051851e-05f;
    o->x138 = 1;
    o->x130 = r->h20 * 0.1f;
    if (o->x158 & 1) {
        o->x118 = 1;
        o->x11C = 0;
        o->x120 = r->h1C;
        o->x124 = r->h1E;
    } else {
        o->x118 = 0;
    }
    if (o->x158 & 0x10) {
        if (o->x158 & 0x40) {
            o->x50 = 2;
        } else {
            o->x50 = 1;
        }
    } else {
        o->x50 = 0;
    }
    o->f148 = 4096.0f / r->h2C;
    o->f14C = 4096.0f / r->h2E;
    o->x150 = 0;
    o->x154 = 0;
    o->vEC.x = r->b30;
    o->vEC.y = r->b31;
    o->vEC.z = r->b32;
    o->vF8.x = r->b33;
    o->vF8.y = r->b34;
    o->vF8.z = r->b35;
    func_80056788(&o->vEC.x, &o->vEC.y, &o->vEC.z);
    func_80056788(&o->vF8.x, &o->vF8.y, &o->vF8.z);
    o->v40 = o->vEC;
    if (r->h36 != 0) {
        o->x158 |= 0x80;
    }
    return 56;
}