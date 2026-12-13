/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct MD {
    void (*P32 fn0)(struct MD *, s32);
    void (*P32 fn4)(void *, struct MD *, s32);
    u8 pad8[4];
    f32 fC, f10, f14;
    u32 dl;
    u8 pad1C[76];
    f32 f68;
    u8 *P32 f6C;
    u8 *P32 f70;
    u8 c[3];
} MD;
typedef struct { u8 pad0[10]; u8 c[3]; u8 tex; u8 pad0E[6]; f32 f14, f18, f1C, f20; u8 pad24[52]; MD *P32 m; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_800B2A20, D_80091E70;
extern u8 D_800B4DC0[];
extern void *P32 D_8018D610;
extern u32 D_8018D614, D_8018D618;

void func_8009FFEC(OB * P32 o) {
    MD *m = o->m;

    o->m->fC = -o->f18;
    o->m->f10 = -o->f20;
    o->m->f14 = -o->f1C;
    m->f68 = o->f14;
    m->c[0] = o->c[0];
    m->c[1] = o->c[1];
    m->c[2] = o->c[2];
    m->f70 = &D_800B4DC0[o->tex * 512];
    D_800B2A20 = 1;
    PC_FN(o->m->fn0)(o->m, 0);
    PC_FN(o->m->fn4)(D_8018D610, o->m, D_80091E70);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = D_8018D618; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = o->m->dl; }
    D_800B2A20 = 0;
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = D_8018D614; }
}