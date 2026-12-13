typedef struct { u8 type, flags; s16 h2, h4, h6; s32 x8, xC, x10, x14, x18; u8 b1C, b1D, b1E, b1F, b20, b21; } SR;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[4]; u16 f1C; u8 pad1E[0x64 - 0x1E]; s16 h64, h66, h68; u8 pad6A[2]; f32 f6C; s32 x70; f32 f74; s16 h78, h7A, h7C; u8 b7E, b7F, b80, b81, b82, b83; } OB;
extern s32 D_80091FD0, D_80091FCC, D_8017C950, D_800B2A24, D_8018D7D8, D_8018D7DC; extern u16 D_8017C8A6;
#ifdef TARGET_PC
extern s32 D_8017C8A4;
#define D_8017C8A6 (*(u16 *)&D_8017C8A4) /* the word's low half: N64 +2, PC +0 */
#endif
OB *P32 func_800978BC(s32); s32 func_800ABD7C(s32);
void func_800A94C0(); void func_800A94F8();
s32 func_800A92A8(SR * P32 a) {
    SR *r = a;
    OB *o;
    s16 h2, h4, h6;
    s32 x8, xC, x10, x14, x18;
    f32 v[3];
    if (D_8017C950 >= 2) {
        return 40;
    }
    if (!(r->flags & D_80091FD0)) {
        return 40;
    }
    o = func_800978BC(132);
    if (o == 0) {
        return 40;
    }
    h2 = r->h2; h4 = r->h4; h6 = r->h6; x8 = r->x8; xC = r->xC; x10 = r->x10; x14 = r->x14; x18 = r->x18;
    r->h2 = h2; r->h4 = h4; r->h6 = h6; r->x8 = x8; r->xC = xC; r->x10 = x10; r->x14 = x14; r->x18 = x18;
    if (D_80091FCC != 0) {
        r->x8 = -r->x8;
        r->h2 = -r->h2;
    }
    if (D_800B2A24 == 0) {
        D_8018D7D8 = func_800ABD7C(0x10010);
        D_8018D7DC = func_800ABD7C(0x10011);
    }
    o->fn0 = func_800A94C0;
    o->fn4 = func_800A94F8;
    o->f1C |= 3;
    o->x = r->x8;
    o->y = r->xC;
    o->z = r->x10;
    v[0] = r->h2;
    v[1] = r->h4;
    v[2] = r->h6;
    o->h64 = v[0];
    o->h66 = v[1];
    o->h68 = v[2];
    o->h64 = v[0];
    o->f6C = r->x14 * 1.5258789e-05f;
    o->f74 = r->x18 * 1.5258789e-05f;
    o->x70 = 0;
    o->b7E = r->b1C;
    o->b7F = r->b1D;
    o->b80 = r->b1E;
    o->b81 = r->b1F;
    o->b82 = r->b20;
    o->b83 = r->b21;
    o->h78 = 0;
    o->h7A = 0;
    o->h7C = D_8017C8A6 - 1;
    return 40;
}