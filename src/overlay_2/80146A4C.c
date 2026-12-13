typedef struct { u8 type, flags; s16 h2, h4, h6; s32 x8, xC, x10, x14, x18, x1C, x20, x24, x28, x2C, x30, x34, x38; u8 b3C, b3D, b3E; } SR;
typedef struct { void *P32 fn0, *P32 fn4; u8 pad8[4]; f32 x, y, z; u8 pad18[0xC]; s32 x24; f32 f28, f2C; u8 b30; u8 pad31[3]; u8 x34[0x24]; u8 x58[0xC]; s32 x64; } OB;
extern s32 D_80091FD0, D_80091FCC, D_80173C28;
OB *P32 func_800978BC(s32); void func_80146948(SR *, void *, void *);
void func_80147390(SR *); void func_80147870(SR *); void func_80147E9C(SR *, s32); void func_80148788(SR *); void func_80149698(SR *, s32); void func_8014A388(SR *);
void func_80146E44(); void func_80147388();
s32 func_80146A4C(SR * P32 a) {
    SR *r = a;
    OB *o;
    s32 x8, xC, x10, x14, x18, x1C, x20, x24, x28, x2C, x30, x34, x38;
    s16 h2, h4, h6;
    s32 v;
    if (!(r->flags & D_80091FD0)) {
        return 64;
    }
    x8 = r->x8;
    xC = r->xC;
    x10 = r->x10;
    x14 = r->x14;
    x18 = r->x18;
    x1C = r->x1C;
    x20 = r->x20;
    x24 = r->x24;
    x28 = r->x28;
    x2C = r->x2C;
    x30 = r->x30;
    x34 = r->x34;
    x38 = r->x38;
    r->x8 = x8;
    r->xC = xC;
    r->x10 = x10;
    r->x14 = x14;
    r->x18 = x18;
    r->x1C = x1C;
    r->x20 = x20;
    r->x24 = x24;
    r->x28 = x28;
    r->x2C = x2C;
    r->x30 = x30;
    r->x34 = x34;
    r->x38 = x38;
    h2 = r->h2;
    r->h2 = h2;
    r->h4 = r->h6;
    r->h4 = r->h6;
    if (D_80091FCC != 0) {
        r->x8 = -r->x8;
        r->x14 = -r->x14;
        r->x20 = -r->x20;
        r->x2C = -r->x2C;
    }
    if (r->type == 26) {
        if (D_80173C28 >= 2) {
            return 64;
        }
        o = func_800978BC(104);
        if (o == 0) {
            return 64;
        }
        o->fn0 = func_80146E44;
        o->fn4 = func_80147388;
        o->x = r->x8;
        o->y = r->xC;
        o->z = r->x10;
        o->x24 = r->x38;
        o->f28 = r->b3C * 0.003921569f;
        o->f2C = r->b3D * 0.003921569f;
        o->b30 = r->b3E;
        func_80146948(r, o->x34, o->x58);
        o->x64 = 0;
    } else {
        v = r->x38;
        if (v == 0) {
            if (D_80173C28 < 2) {
                func_80147390(r);
            }
        } else if (v == 1) {
            if (D_80173C28 < 2) {
                func_80147870(r);
            }
        } else if ((u32)(v - 2) < 2) {
            if (D_80173C28 < 2) {
                func_80147E9C(r, v - 2);
            }
        } else if (v == 4) {
            if (D_80173C28 < 2) {
                func_80148788(r);
            }
        } else if ((u32)(v - 5) < 3) {
            if (D_80173C28 < 2) {
                func_80149698(r, v - 5);
            }
        } else if (v == 8) {
            if (D_80173C28 < 2) {
                func_8014A388(r);
            }
        }
    }
    return 64;
}