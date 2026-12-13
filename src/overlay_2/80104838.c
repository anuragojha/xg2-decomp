/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad[4]; s32 x, y; } PS;
typedef struct { u8 pad0[24]; s32 f18, f1C; u8 pad20[44]; s32 f4C; u8 pad50[23]; u8 a; PS *P32 pos; } ST;
extern Gfx *P32 D_80173CC0;
extern ST D_80168F18;
extern u8 D_801535E0[], D_801537E0[];
#ifdef TARGET_PC
extern s32 D_80158A20;
#define D_80158A23 (*(u8 *)&D_80158A20) /* the word's low byte: N64 +3, PC +0 */
#else
extern u8 D_80158A23;
#endif
void func_801035D4(u8 *, s32, s32, s32, s32);

void func_80104838(void) {
    ST *s = &D_80168F18;

    if (s->f18 == 1 && s->f4C == 0) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)D_801535E0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x073FC000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        func_801035D4(D_801537E0, s->pos->x - 58, s->pos->y, 64, 40);
        if (s->f1C == 1) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = s->a; }
            func_801035D4(D_801537E0, s->pos->x - 120, s->pos->y, 64, 40);
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = D_80158A23; }
        }
    }
}