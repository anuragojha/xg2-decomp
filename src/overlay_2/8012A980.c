/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { f32 f0, f4; u8 pad8[656]; Vec3f f298; Gfx *P32 dl; } OB;
typedef struct { u8 pad[12]; u8 *P32 dl; } DS;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_8015CEF8[];
typedef struct { u8 pad[0x40]; DS *P32 p; } DT;
extern DT D_8017CA50;
void func_80056E5C(MT *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);
s32 func_800589DC(s32, s32, s32);

void func_8012A980(Vec3f * P32 cam, OB * P32 o, s32 k) {
    MT m;
    f32 unused[16];
    s32 v;

    o->dl = D_80178690;
    func_80056E5C(&m, o->f0, o->f0, o->f0);
    func_80056C2C(&m, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->f298.x - cam->x, o->f298.y - cam->y, o->f298.z - cam->z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015CEF8; }
    v = func_800589DC(255, 0, o->f4);
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = v | 0xFFFFFF00; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.p->dl; }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
