/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 a, b, c, d, e, f; } PS;
typedef struct { u8 pad0[4]; s32 f04; u8 pad08[32]; s32 f28; u8 pad2C[32]; s32 f4C; u8 pad50[24]; PS *P32 pos; } ST;
typedef struct { s32 x, y, w, h; } RCT;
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
void func_80109CE8(s32, RCT *, s32 *, s32, ST *);
void func_8010618C(s32);
void func_801067F4(s32);
void func_80108428(RCT *, PL *, s32, s32, s32, f32);
void func_80109868(s32, s32);
void func_801079BC(s32);
void func_80104838();
void func_801049EC(s32);
void func_80105728(s32);
void func_80105D88(s32);
void func_80106C28(s32);
void func_8010513C(s32);
void func_80109A88(s32, s32, s32);
void func_8010725C(s32);
void func_80109988(RCT *);
void func_8010B22C(PL *, s32, ST *, f32);
void func_801054D8(void);
#ifdef TARGET_PC
s32 xg2_hud_edge(void); /* port/src/ultra.cpp: how far (320-wide units) to move side HUD items outwards */
#endif

void func_8010A2BC(s32 a, RCT * P32 r, PL * P32 p) {
    s32 box[6];

    if (D_8017C958 != 0) {
        return;
    }
    box[0] = r->x + 22;
    box[1] = r->x + r->w - 22;
    box[2] = r->y + 16;
    box[3] = r->y + r->h - 16;
#ifdef TARGET_PC
    {
        /* widescreen, HUD at the screen edges (option): the layout hangs off this box (left items from box[0],
           right items from box[1], centred ones from the middle), so widening it by the extra screen width moves
           each element to its side whole */
        s32 e = xg2_hud_edge();
        box[0] -= e;
        box[1] += e;
    }
#endif
    func_80109CE8(a, r, box, 0, &D_80168F18);
    if (D_80168F18.f04 == 1) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80158998; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDB0E0000; g->w1 = 112; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380007; g->w1 = (u32)D_80182078; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = D_80158A23; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF00; }
        func_80104838(r);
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
        func_8010618C(a);
        func_801067F4(a);
        func_80105D88(a);
        func_80106C28(a);
        func_8010513C(a);
        if (D_8017C958 == 0) {
            func_80108428(r, p, a, D_80168F18.pos->a + 22, D_80168F18.pos->c + 50, 0.25f);
        }
        func_80109A88(a, r->x + 160, r->y + 88);
    }
    if (D_80168F18.f28 == 1) {
        func_80109988(r);
    }
    if (D_80168F18.f4C == 1) {
        func_80109868(r->x + 160, r->y + 201);
    }
    func_8010B22C(p, a, &D_80168F18, 1.0f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB0E0000; g->w1 = p->pn; }
}
