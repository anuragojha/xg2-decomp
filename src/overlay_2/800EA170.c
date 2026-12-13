typedef struct { u8 type, flags; s16 h2, h4, h6; s32 x8, xC, x10, x14; s16 h18, h1A, h1C, h1E; s32 x20; } SR;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[4]; u16 f1C; u8 pad1E[2]; f32 f20; u8 pad24[4]; u8 f28[0x234 - 0x28]; f32 f234; s16 h238, h23A, h23C, h23E, h240, h242, h244, h246; } OB;
extern s32 D_80091FD0, D_80091FCC, D_8017CAC0;
s32 func_800EA918(SR *); s32 func_800ABE68(s32); OB *P32 func_800978BC(s32); s16 func_80058940(s16); void func_8004E594(void *);
void func_800EA30C(); void func_800EA5E8();
s32 func_800EA170(SR * P32 a) {
    SR *r = a;
    OB *o;
    s16 h2, h4, h6, h18, h1A, h1C, h1E;
    s32 x8, xC, x10, x14;
    s32 pad[4];
    if (r->x20 != 0) {
        return func_800EA918(r);
    }
    if (!(r->flags & D_80091FD0)) {
        return 40;
    }
    D_8017CAC0 = func_800ABE68(0x1004E);
    o = func_800978BC(584);
    if (o == 0) {
        return 40;
    }
    h2 = r->h2; h4 = r->h4; h6 = r->h6; x8 = r->x8; xC = r->xC; x10 = r->x10; x14 = r->x14;
    h18 = r->h18; h1A = r->h1A; h1C = r->h1C; h1E = r->h1E;
    r->h2 = h2; r->h4 = h4; r->h6 = h6; r->x8 = x8; r->xC = xC; r->x10 = x10; r->x14 = x14;
    r->h18 = h18; r->h1A = h1A; r->h1C = h1C; r->h1E = h1E;
    if (D_80091FCC != 0) {
        r->x8 = -r->x8;
        r->h2 = -r->h2;
        r->h18 = -r->h18;
    }
    o->f1C = 16;
    o->fn0 = func_800EA30C;
    o->fn4 = func_800EA5E8;
    o->f20 = 3072.0f;
    o->x = r->x8;
    o->y = r->xC;
    o->z = r->x10;
    o->h238 = r->h2;
    o->h23A = r->h4;
    o->h23C = r->h6;
    o->h23E = r->h18;
    o->h240 = r->h1A;
    o->h242 = r->h1C;
    o->h244 = func_80058940(-32768);
    o->f234 = r->x14 * 1.5258789e-05f;
    o->h246 = r->h1E;
    func_8004E594(o->f28);
    return 40;
}