typedef struct { s16 x, y, z, f; s16 s, t; u8 c[4]; } VT;
typedef struct { s32 seg; s32 a, b, c; } VS;
f32 func_800F2BC8(VT *, void *, s32, s32, s32);

void func_800F2C30(u16 * P32 tri, VS * P32 vs, void * P32 arg2) {
    VT *base;
    VT *v0, *v1, *v2;
    f32 w0, w1, w2, sum, k;

    if (vs->seg < 0) {
        return;
    }
    base = (VT *)(vs->seg | 0x80000000);
    v0 = &base[*tri & 0x1F];
    v1 = &base[(*tri >> 5) & 0x1F];
    v2 = &base[(*tri >> 10) & 0x1F];
    w0 = func_800F2BC8(v0, arg2, vs->a, vs->b, vs->c);
    do {
        w1 = func_800F2BC8(v1, arg2, vs->a, vs->b, vs->c);
        w2 = func_800F2BC8(v2, arg2, vs->a, vs->b, vs->c);
    } while (0);
    sum = w0 + w1 + w2;
    k = w0 / sum * 0.2f;
    { u8 *p = &v0->c[0]; *p = *p - *p * k; }
    { u8 *p = &v0->c[1]; *p = *p - *p * k; }
    { u8 *p = &v0->c[2]; *p = *p - *p * k; }
    k = w1 / sum * 0.2f;
    { u8 *p = &v1->c[0]; *p = *p - *p * k; }
    { u8 *p = &v1->c[1]; *p = *p - *p * k; }
    { u8 *p = &v1->c[2]; *p = *p - *p * k; }
    k = w2 / sum * 0.2f;
    { u8 *p = &v2->c[0]; *p = *p - *p * k; }
    { u8 *p = &v2->c[1]; *p = *p - *p * k; }
    { u8 *p = &v2->c[2]; *p = *p - *p * k; }
}
