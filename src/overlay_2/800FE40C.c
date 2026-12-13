typedef struct {
    u8 pad0[0xA8];
    f32 nx, ny, nz;
    u8 padB4[0x3E];
    s16 fF2;
}
CR;
typedef struct {
    u8 pad0[0x40];
    f32 px, py, pz;
    u8 pad4C[0xCC];
    f32 f118, f11C, f120;
    u8 pad124[0xC];
    s32 f130;
    u32 f134;
    u8 pad138[0x18];
    f32 f150, f154, f158;
    u8 pad15C[0x10];
    u32 f16C;
    u8 pad170[0x160];
    s32 f2D0;
    u8 pad2D4[0x24];
    s32 f2F8;
    f32 hx, hy, hz;
    u8 pad308[4];
    f32 shield;
    u8 pad310[8];
    f32 f318;
    u8 pad31C[0x244];
    s32 f560;
    u8 pad564[0x50];
    s32 f5B4;
}
PR;
typedef struct {
    u8 pad[0x14];
    f32 f14;
}
X;
extern s32 D_80184580, D_80173C28;
#ifdef TARGET_PC
/* The pools' refill: +4 each time the game updates the picture, so it depends on how fast the game runs. The
   port runs a steady 30 updates a second; an N64 race manages about 15 (timed on hardware: an empty bar fills in
   ~4 s there, ~2 s in the port). On PC: 1 per tick (60 a second), the N64's race pace, at any update rate.
   D_8017CC58 is the ticks since the last update here (the object pass, 800541C0). */
extern s32 D_8017CC58;
#define XG2_POOL_STEP ((f32)D_8017CC58)
#else
#define XG2_POOL_STEP 4.0f
#endif
extern X *P32 D_80174550;
void func_800732D8(PR *, s32, s32);
void func_800FE714(PR *, f32 *, f32);
void func_800567DC(f32 *, f32 *, f32 *);
s32 func_800FE40C(PR * P32 p, CR * P32 c) {
    f32 v[3];
    s32 r;
    u32 f;
    s32 m;

    r = 0;
    f = p->f16C | p->f134;
    m = f & 0x7FFE;
    if (p->f2F8 == 0) {
        if (!m) {
            goto ret;
        }
        if (m) goto checks;
    }
        c->nx = p->hx;
        c->ny = p->hy;
        c->nz = p->hz;
        p->f2F8 = 0;
        func_800732D8(p, 32, 0);
        r = 1;
        c->fF2 = 0;
        goto norm;
checks:
    if ((f & 4) && p->shield < 100.0f && D_80184580 != 2) {
        c->nx = p->px;
        c->ny = p->py;
        c->nz = p->pz;
        c->fF2 = 1;
        p->shield += XG2_POOL_STEP;
        if (100.0f < p->shield) p->shield = 100.0f;
        p->f2F8 = 1;
        r = 1;
        if (p->f560 < D_80173C28) func_800732D8(p, 2, 2);
    }
    if ((m & 8) && p->f318 < 100.0f && D_80184580 != 2) {
        c->nx = p->px;
        c->ny = p->py;
        c->nz = p->pz;
        if (c->fF2 == 1) c->fF2 = 3;
        else c->fF2 = 2;
        p->f318 += XG2_POOL_STEP;
        if (100.0f < p->f318) p->f318 = 100.0f;
        p->f2F8 = 1;
        r = 1;
        if (p->f560 < D_80173C28) func_800732D8(p, 2, 2);
    }
    else if (p->f130 == 1 || p->f130 == 14) {
        c->nx = -p->f118;
        c->ny = -p->f11C;
        c->nz = -p->f120;
        func_800FE714(p, &c->nx, -D_80174550->f14);
        r = 2;
        p->f2F8 = 0;
        p->f2D0 |= 4;
    }
    else if (!(m & 0xC)) {
        c->nx = -p->f150;
        c->ny = -p->f154;
        c->nz = -p->f158;
        func_800FE714(p, &c->nx, -D_80174550->f14);
        r = 2;
        p->f2F8 = 0;
    }
    norm:     func_800567DC(&c->nx, &c->ny, &c->nz);
    v[0] = 0.0f;
    v[1] = 1.0f;
    v[2] = 0.0f;
    p->f5B4 = 60;
ret:
    return r;
}
