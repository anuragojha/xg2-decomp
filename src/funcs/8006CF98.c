/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[0x58]; Gfx dl[(0x10DE0 - 0x58) / 8]; Gfx dl2[(0x1F540 - 0x10DE0) / 8]; void *P32 fb; } FR;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern Gfx *P32 D_8017C8A8, *P32 D_80173C10;
extern s32 D_8017C114, D_80091E54;
extern void *P32 D_80091E60, *P32 D_80173BC0, *P32 D_8017C930, *P32 D_80170870;
extern s32 D_80173C18, D_8017CA44;
extern u8 D_80093980[], D_800934E0[];
u32 func_8007D688(void *);

#define _SHIFTL(v, s, w) (((u32)(v) & ((0x01 << (w)) - 1)) << (s))

#ifdef TARGET_PC
/* Higher draw distances (Graphics > Draw distance) draw far more than the N64's fixed ~68 KB list
   and ~58 KB scratch per frame hold. The gfx task still starts at f->dl, so f->dl[0] branches
   (G_DL, no push) into a much larger list owned by that frame; scratch goes to a larger area too. */
#define XG2_DL_BIG 0x40000
/* at a fixed address (port/src/testmode.cpp xg2_big_buffer): inside the exe, game values that only look like
   pointers (colours 0x90FF....) landed in these 16 MB and the replay tests counted them differently per build */
static Gfx (*P32 sXg2Dl)[XG2_DL_BIG];
static Gfx (*P32 sXg2Dl2)[XG2_DL_BIG];
static FR *P32 sXg2Owner[4];
void *xg2_big_buffer(s32 which, u32 size);
#endif

void func_8006CF98(FR * P32 f) {
#ifdef TARGET_PC
    {
        s32 i;
        if (sXg2Dl == 0) {
            sXg2Dl = xg2_big_buffer(0, sizeof(Gfx) * 4 * XG2_DL_BIG);
            sXg2Dl2 = xg2_big_buffer(1, sizeof(Gfx) * 4 * XG2_DL_BIG);
        }
        for (i = 0; i < 4 && sXg2Owner[i] != f && sXg2Owner[i] != 0; i++) {
        }
        if (i == 4) {
            i = 0;
        }
        sXg2Owner[i] = f;
        f->dl[0].w0 = 0xDE010000;
        f->dl[0].w1 = (u32)sXg2Dl[i];
        D_8017C8A8 = sXg2Dl[i];
        D_80173C10 = sXg2Dl2[i];
        D_80173CC0 = sXg2Dl[i];
        D_80178690 = sXg2Dl2[i];
    }
#else
    D_8017C8A8 = f->dl;
    D_80173C10 = f->dl2;
    D_80173CC0 = f->dl;
    D_80178690 = f->dl2;
#endif
    D_8017C114 = 0;
    D_8017C930 = D_80173BC0;
    D_80170870 = f->fb;
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB060000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB060004; g->w1 = func_8007D688(D_80091E60); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093980; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_800934E0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFE000000; g->w1 = func_8007D688(D_80173BC0); }
    if (D_80091E54 != 0) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE3000A01; g->w1 = 0x00300000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFF100000 | _SHIFTL(D_8017CA44 - 1, 0, 12); g->w1 = func_8007D688(D_80173BC0); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF7000000; g->w1 = 0xFFFCFFFC; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF6000000 | _SHIFTL(D_8017CA44 - 1, 14, 10) | _SHIFTL(D_80173C18 - 1, 2, 10); g->w1 = _SHIFTL(0, 14, 10) | _SHIFTL(0, 2, 10); }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFF100000 | _SHIFTL(D_8017CA44 - 1, 0, 12); g->w1 = func_8007D688(f->fb); }
}
