typedef struct { u8 type, flags; s16 h2, h4, h6; s32 x8, xC, x10, x14; s16 h18, h1A, h1C, h1E; s32 x20; } SR;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[4]; u16 f1C; u8 pad1E[2]; f32 f20; u8 pad24[4]; u8 f28[0x130 - 0x28]; f32 a[3]; f32 b[3]; f32 f148; } OB;
extern s32 D_80091FD0, D_80091FCC, D_801605B0, D_80173C28;
s32 func_800ABE68(s32); OB *P32 func_800978BC(s32); void func_80056788(f32 *, f32 *, f32 *); void func_8004E594(void *);
void func_800EAB20(); void func_800EABCC();
s32 func_800EA918(SR * P32 a) {
    SR *r = a;
    OB *o;
    s16 h2, h4, h6, h18, h1A, h1C;
    s32 x8, xC, x10, x14;
    f32 v[3];
    if (!(r->flags & D_80091FD0)) {
        return 40;
    }
    if (D_80173C28 >= 3) {
        return 40;
    }
    D_801605B0 = func_800ABE68(0x10066);
    o = func_800978BC(336);
    if (o == 0) {
        return 40;
    }
    h2 = r->h2; h4 = r->h4; h6 = r->h6; x8 = r->x8; xC = r->xC; x10 = r->x10; x14 = r->x14;
    h18 = r->h18; h1A = r->h1A; h1C = r->h1C;
    r->h2 = h2; r->h4 = h4; r->h6 = h6; r->x8 = x8; r->xC = xC; r->x10 = x10; r->x14 = x14;
    r->h18 = h18; r->h1A = h1A; r->h1C = h1C;
    if (D_80091FCC != 0) {
        r->x8 = -r->x8;
        r->h2 = -r->h2;
        r->h18 = -r->h18;
    }
    o->fn0 = func_800EAB20;
    o->fn4 = func_800EABCC;
    o->f20 = 3072.0f;
    o->x = r->x8;
    o->y = r->xC;
    o->z = r->x10;
    v[0] = r->h2;
    v[1] = r->h4;
    v[2] = r->h6;
    func_80056788(&v[0], &v[1], &v[2]);
    o->a[0] = v[0];
    o->a[1] = v[1];
    o->a[2] = v[2];
    v[0] = r->h18;
    v[1] = r->h1A;
    v[2] = r->h1C;
    func_80056788(&v[0], &v[1], &v[2]);
    o->b[0] = v[0];
    o->b[1] = v[1];
    o->b[2] = v[2];
    o->f148 = r->x14 * 1.5258789e-05f;
    func_8004E594(o->f28);
    return 40;
}