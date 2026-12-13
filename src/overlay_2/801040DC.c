/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } Vtx;
extern Gfx *P32 D_80178690;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern s32 D_80091E70;
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, void *);

void func_801040DC(s32 x, s32 y, u32 w, u32 h, Vec3f * P32 dir, Vec3f * P32 up, f32 s) {
    MT m2;
    MT m;
    Vtx *v;

    v = (Vtx *)D_80178690;
    v[0].ob[0] = -w >> 1;
    v[0].ob[1] = -h >> 1;
    v[0].ob[2] = 0;
    v[0].tc[0] = 0;
    v[0].tc[1] = 0;
    v[1].ob[0] = w >> 1;
    v[1].ob[1] = -h >> 1;
    v[1].ob[2] = 0;
    v[1].tc[0] = w << 7;
    v[1].tc[1] = 0;
    v[2].ob[0] = -w >> 1;
    v[2].ob[1] = h >> 1;
    v[2].ob[2] = 0;
    v[2].tc[0] = 0;
    v[2].tc[1] = h << 7;
    v[3].ob[0] = w >> 1;
    v[3].ob[1] = h >> 1;
    v[3].ob[2] = 0;
    v[3].tc[0] = w << 7;
    v[3].tc[1] = h << 7;
    D_80178690 = (Gfx *)(v + 4);
    func_80058294(&m, dir->x, dir->y, dir->z, up->x, up->y, up->z);
    func_80056E5C(&m2, s, s, s);
    func_80056EA8(&m2, &m, &m);
    func_80056ADC(&m, &m, x, y, 0.0f);
    func_80057884(&m, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64); }
    D_8017C118++;
    { Gfx *g = D_80173CC0++; g->w0 = 0x01004008; g->w1 = (u32)v; }
    { Gfx *g = D_80173CC0++; g->w0 = 0x06040200; g->w1 = 0x00040602; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
}
