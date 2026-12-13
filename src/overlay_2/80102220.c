/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { Vec3f eye, at, up; } CAM;
typedef struct { MT m; Vec3f pos; Vec3f rot; f32 f58, f5C, f60, f64; s32 f68, f6C, f70; f32 f74; s32 f78, f7C; u8 pad80[0x218]; Vec3f t; Gfx *P32 dl; } SW;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_80151338[], D_8014DD90[], D_80151228[], D_800B4040[], D_801512B0[], D_800B4060[];
void func_80056C2C(MT *, void *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);

void func_80102220(CAM * P32 cam, SW * P32 o, s32 k) {
    MT m;
    MT m2;

    o->dl = D_80178690;
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->t.x - cam->eye.x, o->t.y - cam->eye.y, o->t.z - cam->eye.z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80151338; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (o->f7C & 0xFFF); g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((o->f78 & 0xFFF) << 12); g->w1 = 0x01000000; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (u8)o->f68 | 0xFFFFFF00; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8014DD90; }
    func_80058294(&m, cam->eye.x - cam->up.x * 400.0f - cam->at.x, cam->eye.y - cam->up.y * 400.0f - cam->at.y, cam->eye.z - cam->up.z * 400.0f - cam->at.z, cam->up.x, cam->up.y, cam->up.z);
    if (o->f6C != 0) {
        func_80056E5C(&m2, o->f60, o->f60, o->f60);
        func_80056EA8(&m2, &m, &m2);
        func_80056C2C(&m2, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->t.x - cam->eye.x, o->t.y - cam->eye.y, o->t.z - cam->eye.z);
        { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80151228; }
        { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (u8)o->f6C | 0xFFFFFF00; }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B4040; }
    }
    if (o->f70 != 0) {
        func_80056E5C(&m2, o->f64, o->f64, o->f64);
        func_80056EA8(&m2, &m, &m2);
        func_80056C2C(&m2, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->t.x - cam->eye.x, o->t.y - cam->eye.y, o->t.z - cam->eye.z);
        { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_801512B0; }
        { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (u8)o->f70 | 0xFFFFFF00; }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B4060; }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}