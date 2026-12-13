/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f eye, at, up; } CAM;
typedef struct { MT m; Vec3f pos; Vec3f rot; f32 f58, f5C, f60; s32 f64, f68; f32 f6C; s32 f70, f74; u8 pad78[0x220]; Vec3f t; Gfx *P32 dl; } SW;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_80151150[], D_8014DD90[], D_80151228[], D_800B4040[];
void func_80056C2C(MT *, void *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);

void func_801019A0(CAM * P32 cam, SW * P32 o, s32 k) {
    MT m;
    MT m2;

    o->dl = D_80178690;
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->t.x - cam->eye.x, o->t.y - cam->eye.y, o->t.z - cam->eye.z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80151150; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (o->f74 & 0xFFF); g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((o->f70 & 0xFFF) << 12); g->w1 = 0x01000000; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (u8)o->f64 | 0xFFFFFF00; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8014DD90; }
    if (o->f68 != 0) {
        func_80058294(&m, cam->eye.x - cam->at.x, cam->eye.y - cam->at.y, cam->eye.z - cam->at.z, cam->up.x, cam->up.y, cam->up.z);
        func_80056E5C(&m2, o->f60, o->f60, o->f60);
        func_80056EA8(&m2, &m, &m);
        func_80056C2C(&m, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->t.x - cam->eye.x, o->t.y - cam->eye.y, o->t.z - cam->eye.z);
        { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80151228; }
        { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (u8)o->f68 | 0xFFFFFF00; }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B4040; }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}