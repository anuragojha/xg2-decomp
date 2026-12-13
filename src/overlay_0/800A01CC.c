/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct EM {
    void (*P32 fn0)(struct EM *, s32);
    void (*P32 fn4)(void *, struct EM *, s32);
    u8 pad8[4];
    f32 fC, f10, f14;
    u32 f18;
    u8 pad1C[0x108 - 0x1C];
    f32 f108, f10C, f110;
    u8 pad114[0xC];
    f32 f120, f124, f128;
    u8 c12C[8];
} EM;
typedef struct {
    u8 pad0[4];
    s16 f4;
    u8 pad6[4];
    u8 f0A, f0B, f0C, f0D;
    u8 pad0E[6];
    f32 f14, f18, f1C, f20, f24, f28, f2C;
    u8 pad30[0xC];
    f32 f3C;
    u8 pad40[0x18];
    EM *P32 f58;
    s32 f5C;
} OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091E70, D_80091E74, D_800B2A20;
extern void *P32 D_8018D610;
extern u32 D_8018D614, D_8018D618;
f32 fabsf(f32);

#define MAX(a, b) ((a) <= (b) ? (b) : (a))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))

void func_800A01CC(OB * P32 o) {
    EM *e;
    f32 k;

    e = o->f58;
    e->fC = -o->f18;
    o->f58->f10 = -o->f20;
    o->f58->f14 = -o->f1C;
    e->c12C[0] = 255;
    e->c12C[1] = 255;
    e->c12C[2] = 255;
    if (o->f4 == 72) {
        k = MAX(MIN(fabsf(o->f3C) * 0.011111111f, 1.0f), 0.0f);
        e->c12C[4] = o->f0A * (1.0f - k) + k * 255.0f;
        e->c12C[5] = o->f0B * (1.0f - k) + k * 255.0f;
        e->c12C[6] = o->f0C * (1.0f - k) + k * 255.0f;
        e->c12C[3] = e->c12C[7] = (1.0f - k) * 255.0f;
    } else {
        e->c12C[4] = o->f0A;
        e->c12C[5] = o->f0B;
        e->c12C[6] = o->f0C;
    }
    e->f108 = o->f14 * o->f0D * 0.0078125f;
    e->f10C = o->f14;
    e->f110 = o->f14 * o->f0D * 0.0078125f;
    e->f120 = o->f24 + o->f24;
    e->f124 = o->f2C + o->f2C;
    e->f128 = o->f28 + o->f28;
    while (o->f5C < D_80091E74) {
        PC_FN(o->f58->fn0)(o->f58, 0);
        if (++o->f5C < D_80091E74 - 5) {
            o->f5C = D_80091E74;
        }
    }
    D_800B2A20 = 1;
    PC_FN(o->f58->fn4)(D_8018D610, o->f58, D_80091E70);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = D_8018D618; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = o->f58->f18; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = D_8018D614; }
    D_800B2A20 = 0;
}
