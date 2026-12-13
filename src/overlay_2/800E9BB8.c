typedef struct { u8 type, flags; s16 h2, h4, h6; s32 x8, xC, x10, x14, x18, x1C, x20; } SR;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[4]; u16 f1C; u8 pad1E[2]; f32 f20; u8 pad24[4]; u8 f28[0x170 - 0x28]; f32 a[3]; f32 b[3]; f32 f188, f18C, f190, f194, f198; s32 f19C; } OB;
extern s32 D_80091FD0, D_80091FCC, D_8017CABC;
s32 func_800ABE68(s32); OB *P32 func_800978BC(s32); void func_80056788(f32 *, f32 *, f32 *); void func_8004E594(void *);
void func_800E9D94(); void func_800E9F00();
s32 func_800E9BB8(SR * P32 a) {
    SR *r = a;
    OB *o;
    s16 h2, h4, h6;
    s32 x8, xC, x10, x14, x18, x1C, x20;
    f32 v[3];
    f32 s;
    if (!(r->flags & D_80091FD0)) {
        return 40;
    }
    D_8017CABC = func_800ABE68(0x1004D);
    o = func_800978BC(416);
    if (o == 0) {
        return 40;
    }
    h2 = r->h2; h4 = r->h4; h6 = r->h6; x8 = r->x8; xC = r->xC; x10 = r->x10; x14 = r->x14;
    x18 = r->x18; x1C = r->x1C; x20 = r->x20;
    r->h2 = h2; r->h4 = h4; r->h6 = h6; r->x8 = x8; r->xC = xC; r->x10 = x10; r->x14 = x14;
    r->x18 = x18; r->x1C = x1C; r->x20 = x20;
    if (D_80091FCC != 0) {
        r->h2 = -r->h2;
        r->x8 = -r->x8;
    }
    o->f1C = 16;
    o->fn0 = func_800E9D94;
    o->fn4 = func_800E9F00;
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
    o->b[0] = v[0];
    o->b[1] = v[2];
    o->b[2] = -v[1];
    { f32 t, u; s = r->x14 * 1.5258789e-05f; t = s * 1.5258789e-05f; u = r->x18 * t; o->f188 = s; o->f18C = s; o->f190 = u; }
    o->f198 = r->x1C * 1.5258789e-05f;
    o->f194 = 0.0f;
    o->f19C = r->x20;
    func_8004E594(o->f28);
    return 40;
}