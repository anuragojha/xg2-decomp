/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 a, b, c, d, e, f; } PS;
typedef struct { u8 pad0[4]; s32 f04; u8 pad08[32]; s32 f28; u8 pad2C[60]; PS *P32 pos; } ST;
typedef struct { u8 pad[548]; u16 pn; } PL;
extern Gfx *P32 D_80173CC0;
extern ST D_80168F18;
extern s32 D_8017C958;
extern u8 D_80158998[], D_801528D0[], D_80182078[];
#ifdef TARGET_PC
extern s32 D_80158A20;
#define D_80158A23 (*(u8 *)&D_80158A20) /* the word's low byte: N64 +3, PC +0 */
#else
extern u8 D_80158A23;
#endif
void func_80109CE8(s32, void *, s32, s32, ST *);
void func_801079BC(s32);
void func_801049EC(s32);
void func_80105728(s32);
void func_80105D88(s32);
void func_80106C28(s32);
void func_8010513C(s32);
void func_80109A88(s32, s32, s32);
void func_8010725C(s32);
void func_80109988(void *);
void func_8010B22C(PL *, s32, ST *, f32);
void func_801054D8(void);
#ifdef TARGET_PC
void xg2_hud_box_to_edges(void *view, s32 *box); /* port/src/ultra.cpp: widescreen, HUD at the screen edges */
#endif

void func_8010A5CC(s32 a, void * P32 r, PL * P32 p, PC_PARAM_AS(s32, f32, d), s32 e, s32 f) { PC_PARAM_BITS(s32, f32, d)
#ifdef TARGET_PC
    xg2_hud_box_to_edges(r, (s32 *)PC_ADDR(e));
#endif
    func_80109CE8(a, r, e, f == 1 ? 2 : 1, &D_80168F18);
    if (D_80168F18.f04 == 1) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80158998; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB0E0000; g->w1 = 112; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)D_80182078; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = D_80158A23; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF00; }
        func_801079BC(a);
        { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)D_801528D0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        func_801049EC(a);
        func_801054D8();
        func_80105728(a);
        func_80105D88(a);
        func_80106C28(a);
        if (D_8017C958 == 0) {
            func_8010513C(a);
            func_80109A88(a, D_80168F18.pos->a + D_80168F18.pos->e - 4, D_80168F18.pos->c + D_80168F18.pos->f - 8);
        } else {
            func_8010725C(a);
        }
    }
    if (D_80168F18.f28 == 1) {
        func_80109988(r);
    }
    func_8010B22C(p, a, &D_80168F18, 0.5f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB0E0000; g->w1 = p->pn; }
}