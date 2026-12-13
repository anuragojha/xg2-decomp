/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 col[3]; s8 pad1; u8 colc[3]; s8 pad2; } AmbT;
typedef struct { u8 col[3]; s8 pad1; u8 colc[3]; s8 pad2; s8 dir[3]; s8 pad3; s32 pad4; } LightT;
typedef struct { AmbT a; LightT l[7]; } Lights7T;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091E70, D_80091FCC, D_800B3328, D_8018D688;
extern Lights7T *P32 D_8018D654;
typedef struct { u8 dir[3]; u8 col[3]; } EntT;
extern EntT D_8018D658[];

void func_800A15D0(void) {
    s32 i;

    D_8018D654[D_80091E70].a.col[0] = D_8018D654[D_80091E70].a.colc[0] = D_8018D658[0].col[0];
    D_8018D654[D_80091E70].a.col[1] = D_8018D654[D_80091E70].a.colc[1] = D_8018D658[0].col[1];
    D_8018D654[D_80091E70].a.col[2] = D_8018D654[D_80091E70].a.colc[2] = D_8018D658[0].col[2];
    for (i = 0; i < 7; i++) {
        D_8018D654[D_80091E70].l[i].col[0] = D_8018D654[D_80091E70].l[i].colc[0] = D_8018D658[i + 1].col[0];
        D_8018D654[D_80091E70].l[i].col[1] = D_8018D654[D_80091E70].l[i].colc[1] = D_8018D658[i + 1].col[1];
        D_8018D654[D_80091E70].l[i].col[2] = D_8018D654[D_80091E70].l[i].colc[2] = D_8018D658[i + 1].col[2];
        if (D_800B3328 != 0) {
            if (D_80091FCC != 0) {
                D_8018D654[D_80091E70].l[i].dir[0] = -D_8018D658[i + 1].dir[0];
            } else {
                D_8018D654[D_80091E70].l[i].dir[0] = D_8018D658[i + 1].dir[0];
            }
            D_8018D654[D_80091E70].l[i].dir[1] = D_8018D658[i + 1].dir[2];
            D_8018D654[D_80091E70].l[i].dir[2] = -D_8018D658[i + 1].dir[1];
        } else {
            D_8018D654[D_80091E70].l[i].dir[0] = D_8018D658[i + 1].dir[0];
            D_8018D654[D_80091E70].l[i].dir[1] = -D_8018D658[i + 1].dir[1];
            D_8018D654[D_80091E70].l[i].dir[2] = D_8018D658[i + 1].dir[2];
        }
    }
    D_8018D688 = 1;
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 168; }
    {
        Lights7T *lp = &D_8018D654[D_80091E70];
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)&lp->l[0]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)&lp->l[1]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC080C0A; g->w1 = (u32)&lp->l[2]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC080F0A; g->w1 = (u32)&lp->l[3]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC08120A; g->w1 = (u32)&lp->l[4]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC08150A; g->w1 = (u32)&lp->l[5]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC08180A; g->w1 = (u32)&lp->l[6]; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDC081B0A; g->w1 = (u32)&lp->a; }
    }
}
