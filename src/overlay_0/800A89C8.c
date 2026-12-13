typedef struct { u8 type, flags; s16 h2; s32 x4, x8, xC, x10; u8 b14, b15, b16, b17; s16 h18, h1A, h1C; u8 b1E, b1F; } SR;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[4]; u16 f1C; u8 pad1E[0x64 - 0x1E]; s32 x64; f32 f68; s32 x6C; u8 *P32 p70; u8 b74, b75, b76, b77; s16 h78, h7A, h7C, h7E, h80, h82; } OB;
extern s32 D_80091FD0, D_80091FCC; extern u8 D_800B4DC0[][512];
OB *P32 func_800978BC(s32);
void func_800A8B4C(); void func_800A8D1C();
s32 func_800A89C8(SR * P32 a) {
    SR *r = a;
    OB *o;
    s16 h2, h18, h1A, h1C;
    s32 x4, x8, xC, x10;
    if (!(r->flags & D_80091FD0)) {
        return 32;
    }
    o = func_800978BC(132);
    if (o == 0) {
        return 32;
    }
    h2 = r->h2; x4 = r->x4; x8 = r->x8; xC = r->xC; x10 = r->x10; h18 = r->h18; h1A = r->h1A; h1C = r->h1C;
    r->h2 = h2; r->x4 = x4; r->x8 = x8; r->xC = xC; r->x10 = x10; r->h18 = h18; r->h1A = h1A; r->h1C = h1C;
    if (D_80091FCC != 0) {
        r->x4 = -r->x4;
    }
    o->fn0 = func_800A8B4C;
    o->fn4 = func_800A8D1C;
    o->f1C |= 0x11;
    o->x = r->x4;
    o->y = r->x8;
    o->z = r->xC;
    o->f68 = r->x10 * 1.5258789e-05f;
    { u8 (*t)[512] = D_800B4DC0; o->p70 = t[r->h2]; }
    o->b74 = r->b14;
    o->b75 = r->b15;
    o->b76 = r->b16;
    o->b77 = 255;
    o->h78 = r->h18;
    o->h7A = r->h1A;
    o->h7C = r->h1C;
    o->h7E = r->b1E;
    if (o->h78 != 0) {
        o->h80 = 1;
        o->x6C = o->h78;
    } else {
        o->h80 = 0;
        o->x6C = o->h7A;
    }
    if (r->b1F != 0) {
        o->x64 = -1;
    } else {
        o->x64 = 0;
    }
    o->h82 = 1;
    return 32;
}