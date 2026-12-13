/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct MD {
    void (*P32 fn0)(struct MD *, s32);
    void (*P32 fn4)(void *, struct MD *, s32);
    u8 pad8[4];
    f32 fC, f10, f14;
    u32 dl;
    u8 pad1C[12];
    f32 f28, f2C, f30, f34, f38, f3C;
    u8 pad40[8];
    u8 c[3];
} MD;
typedef struct { u8 pad0[10]; u8 c[4]; u8 pad0E[6]; f32 f14, f18, f1C, f20, f24, f28, f2C; u8 pad30[40]; MD *P32 m; s32 t; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_800B2A20, D_80091E70, D_80091E74, D_8018D62C;
extern MD *P32 D_8018D628;
extern void *P32 D_8018D610;
extern u32 D_8018D614, D_8018D618;

void func_800A0B50(OB * P32 o) {
    MD *m = o->m;

    o->m->fC = -o->f18;
    o->m->f10 = -o->f20;
    o->m->f14 = -o->f1C;
    m->c[0] = o->c[0];
    m->c[1] = o->c[1];
    m->c[2] = o->c[2];
    m->f28 = o->f14 * o->c[3] * 0.0078125f;
    m->f2C = o->f14;
    m->f30 = o->f14 * o->c[3] * 0.0078125f;
    m->f34 = o->f24;
    m->f38 = o->f2C;
    m->f3C = o->f28;
    if (D_8018D62C < D_80091E74) {
        do {
            PC_FN(D_8018D628->fn0)(D_8018D628, 0);
            D_8018D62C++;
            if (D_8018D62C < D_80091E74 - 5) {
                D_8018D62C = D_80091E74;
            }
        } while (D_8018D62C < D_80091E74);
        PC_FN(D_8018D628->fn4)(D_8018D610, D_8018D628, D_80091E70);
    }
    while (o->t < D_80091E74) {
        PC_FN(o->m->fn0)(o->m, 0);
        o->t++;
        if (o->t < D_80091E74 - 5) {
            o->t = D_80091E74;
        }
    }
    D_800B2A20 = 1;
    PC_FN(o->m->fn4)(D_8018D610, o->m, D_80091E70);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = D_8018D618; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = o->m->dl; }
    D_800B2A20 = 0;
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = D_8018D614; }
}