/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 a, b, c, d; } RC;
typedef struct { s32 f0; u8 pad4[4]; } GH;
typedef struct { u8 pad0[0x430]; s32 f430; u8 pad434[0x558 - 0x434]; s32 f558; u8 pad55C[4]; s32 f560; u8 pad564[0x668 - 0x564]; } PL;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091968, D_80158A20;
extern PL D_80170880[];
extern u8 *P32 D_80168FBC;
extern u8 D_80157A40[], D_80157A60[], D_801585B0[];
void func_80102E40(u8 *tex, s32 x, s32 y, u32 w, u32 h);
void func_801029D4(s32, s32, RC *);
s32 func_800AE018(GH *);
#ifdef TARGET_PC
s32 xg2_hud_edge(void); /* port/src/ultra.cpp: widescreen, HUD at the screen edges (option) */
#define XG2_EDGE xg2_hud_edge()
#else
#define XG2_EDGE 0
#endif

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void func_8010618C(PL * P32 p) {
    u8 *P32 *gp6;
    RC r;
    GH gh;
    s32 s, i, t, al;

    s = (p->f430 / 32) & 15;
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)D_80157A40; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    func_80102E40(D_80157A60, 284 + XG2_EDGE, s + 72, 16, 64);
    r.a = 0;
    r.b = 16 - s;
    r.c = 16;
    r.d = 32 - r.b;
    func_801029D4(284 + XG2_EDGE, 72, &r);
    r.b = 0;
    r.d = 32 - s;
    func_801029D4(284 + XG2_EDGE, s + 136, &r);
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD500000; g->w1 = (u32)D_801585B0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5500000; g->w1 = 0x07080200; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = 0x0702F400; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5400400; g->w1 = 0x00080200; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = 0x0007C014; }
    r.c = 6;
    r.d = 6;
    for (i = 0; i < D_80091968; i++) {
        gp6 = &D_80168FBC;
        if (i == p->f560) {
            continue;
        }
        if (D_80170880[i].f558 != 0) {
            continue;
        }
        t = (s16)(p->f430 - D_80170880[i].f430) / 128;
        if ((u32)(t + 48) < 97) {
            { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)((*gp6) + i * 32); }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
            { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
            { s32 at = t; if (at < 0) at = -at; al = D_80158A20 * (48 - at) / 48 * 8; }
            if (al > 255) {
                al = 255;
            }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = al & 0xFF; }
            func_801029D4(284 + XG2_EDGE, t + 117, &r);
        }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD100000; g->w1 = (u32)(D_80168FBC + p->f560 * 32); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE8000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5000100; g->w1 = 0x07000000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF0000000; g->w1 = 0x0703C000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    do {
        if (func_800AE018(&gh)) {
            t = (s16)(p->f430 - gh.f0) / 128;
            if ((u32)(t + 47) < 95) {
                { s32 at = t; if (at < 0) at = -at; al = D_80158A20 * (48 - at) / 48 * 8; }
                if (al > 255) {
                    al = 255;
                }
                { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = al & 0xFF; }
                func_801029D4(284 + XG2_EDGE, t + 117, &r);
            }
        }
    } while (0);
    t = (s16)p->f430 / 128;
    if ((u32)(t + 47) < 95) {
        { s32 at = t; if (at < 0) at = -at; al = D_80158A20 * (48 - at) / 48 * 8; }
            if (al > 255) {
                al = 255;
            }
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = al & 0xFF; }
        r.a = 13;
        r.c = 11;
        func_801029D4(281 + XG2_EDGE, t + 117, &r);
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (u8)D_80158A20; }
    r.a = 7;
    r.c = 11;
    r.d = 6;
    func_801029D4(275 + XG2_EDGE, 117, &r);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
}
