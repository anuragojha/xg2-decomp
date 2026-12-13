/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct MD {
    void (*P32 fn0)(struct MD *, s32);
    void (*P32 fn4)(void *, struct MD *, s32);
    u8 pad8[4];
    f32 fC, f10, f14;
    u32 dl;
    u8 pad1C[72];
    s16 vx, vy, vz;
    u8 pad6A[2];
    f32 f6C;
    u8 pad70[4];
    f32 f74;
    u8 pad78[6];
    u8 c1[3];
    u8 c2[3];
} MD;
typedef struct { u8 pad0[10]; u8 c[3]; s8 tex; u8 pad0E[6]; f32 f14, f18, f1C, f20, f24, f28, f2C; u8 pad30[40]; MD *P32 m; s32 t; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_800B2A20, D_80091E70, D_80091E74;
extern void *P32 D_8018D610;
extern u32 D_8018D614, D_8018D618;

void func_800A08C8(OB * P32 o) {
    MD *m = o->m;

    o->m->fC = -o->f18;
    o->m->f10 = -o->f20;
    o->m->f14 = -o->f1C;
    m->c1[0] = o->c[0];
    m->c1[1] = o->c[1];
    m->c1[2] = o->c[2];
    m->c2[0] = o->c[0];
    m->c2[1] = o->c[1];
    m->c2[2] = o->c[2];
    m->vx = o->f24 * 2000.0f;
    m->vy = o->f2C * 2000.0f;
    m->vz = o->f28 * 2000.0f;
    m->f6C = o->f14 * 8.0f;
    m->f74 = o->tex * 0.015625f;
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