/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f eye, at, up; } CAM;
typedef struct { u8 pad[4]; u32 dl; } DS2;
typedef struct { u8 pad[0x4C]; DS2 *P32 p; } DT;
typedef struct { u8 pad0[188]; MT m1; MT m2; u8 pad13C[348]; Vec3f tgt; Gfx *P32 dl; } MS;
extern Gfx *P32 D_80178690;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_8015B910[], D_80093A98[], D_8015BCA8[], D_8015BBB0[];
extern DT D_8017CA50;
void func_80056C2C(MT *, void *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);

void func_80111208(CAM * P32 cam, MS * P32 o, s32 k) {
    MT m;
    MT unused;

    o->dl = D_80178690;
    func_80056C2C(&o->m1, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->tgt.x - cam->eye.x, o->tgt.y - cam->eye.y, o->tgt.z - cam->eye.z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015B910; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8017CA50.p->dl; }
    func_80058294(&m, cam->eye.x - cam->at.x, cam->eye.y - cam->at.y, cam->eye.z - cam->at.z, cam->up.x, cam->up.y, cam->up.z);
    func_80056EA8(&o->m2, &m, &m);
    func_80056C2C(&m, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->tgt.x - cam->eye.x, o->tgt.y - cam->eye.y, o->tgt.z - cam->eye.z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BCA8; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFFFF; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BBB0; }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}