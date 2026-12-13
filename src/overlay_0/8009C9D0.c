typedef struct { u8 type, flags; s16 h2, h4, h6; s32 x8, xC, x10, x14; u8 b18, b19, b1A, b1B, b1C, b1D, b1E; } SR;
typedef struct { s32 x0, x4, x8; u8 padC[4]; s16 h10, h12, h14, h16; u8 b18, b19; s16 h1A; } EL;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[4]; u16 f1C; u8 pad1E[2]; f32 f20; EL e[8]; u8 pad104[4]; f32 f108, f10C, f110; f32 r[3]; u8 pad120[12]; u8 b12C, b12D, b12E, b12F, b130, b131, b132, b133; f32 f134; s16 h138, h13A; s32 x13C; } OB;
extern s32 D_80091FD0, D_80091FCC, D_8017C950, D_8017C8A4;
OB *P32 func_800978BC(s32); void func_80056788(f32 *, f32 *, f32 *); f32 sqrtf(f32);
void func_8009CC90(); void func_8009D044();
s32 func_8009C9D0(SR * P32 a) {
    SR *r = a;
    OB *o;
    s16 h2, h4, h6;
    s32 x8, xC, x10, x14;
    s32 i, j;
    if (D_8017C950 >= 2) {
        return 32;
    }
    if (!(r->flags & D_80091FD0)) {
        return 32;
    }
    o = func_800978BC(320);
    if (o == 0) {
        return 32;
    }
    h2 = r->h2; h4 = r->h4; h6 = r->h6; x8 = r->x8; xC = r->xC; x10 = r->x10; x14 = r->x14;
    r->h2 = h2; r->h4 = h4; r->h6 = h6; r->x8 = x8; r->xC = xC; r->x10 = x10; r->x14 = x14;
    if (D_80091FCC != 0) {
        r->x8 = -r->x8;
        r->h2 = -r->h2;
    }
    o->fn0 = func_8009CC90;
    o->fn4 = func_8009D044;
    o->f1C |= 1;
    o->f20 = 1536.0f;
    o->x = r->x8;
    o->y = r->xC;
    o->z = r->x10;
    o->r[0] = r->h2;
    o->r[1] = r->h4;
    o->r[2] = r->h6;
    func_80056788(&o->r[0], &o->r[1], &o->r[2]);
    o->r[0] = o->r[0] + o->r[0];
    o->r[1] = o->r[1] + o->r[1];
    o->r[2] = o->r[2] + o->r[2];
    o->f108 = r->x14 / 65536;
    if (o->f108 == 0.0f) {
        o->f108 = 1.0f;
    }
    o->f10C = sqrtf(r->h2 * r->h2 + r->h4 * r->h4 + r->h6 * r->h6) * 0.0018656716f;
    o->f110 = o->f108;
    j = 1;
    for (i = 0; i < 8; i++) {
        EL *e = &o->e[i];
        e->x0 = 0;
        e->x4 = 0;
        e->x8 = 0;
        e->h10 = 0;
        e->h12 = 200;
        e->h14 = 100;
        e->h16 = 320 - j;
        e->b18 = 0;
        e->b19 = 0;
        e->h1A = 0;
        j += 33;
    }
    o->h138 = 0;
    o->h13A = 0;
    o->b12C = r->b19;
    o->b12D = r->b1A;
    o->b12E = r->b1B;
    o->b12F = 255;
    o->b130 = r->b1C;
    o->b131 = r->b1D;
    o->b132 = r->b1E;
    o->b133 = 255;
    o->f134 = r->b18 * 0.003921569f;
    o->x13C = D_8017C8A4 - 1;
    return 32;
}