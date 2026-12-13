/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad0[0x18]; Gfx *P32 f18; u8 pad1C[0x10]; V3 p[10]; u8 padA4[0x11C - 0xA4]; s16 f11C[10]; } OB;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_8015D598[], D_8015D678[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
s16 func_80058940(s32);
void func_80056980(MT *, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(MT *, void *, f32, f32, f32);
f32 sqrtf(f32);
typedef struct { f32 x, y, z, ax, ay, az, ux, uy, uz; } CAM;

void func_8012F2A0(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m1;
    MT m2;
    MT m3;
    s32 i;
    f32 a, sc;
    f32 dx, dy, dz;
    s32 s, t;
    s16 r;

    o->f18 = D_80178690;
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015D598; }
    func_80058294(&m1, cam->x - cam->ax, cam->y - cam->ay, cam->z - cam->az, cam->ux, cam->uy, cam->uz);
    for (i = 0; i < 10; i++) {
        if (o->f11C[i] > 0) {
            a = o->f11C[i] * 25.5f;
            s = func_80058940(1024);
            t = func_80058940(1024);
            sc = (10 - o->f11C[i]) * 0.2f;
            sc += 1.0f;
            dx = o->p[i].x - cam->x;
            dy = o->p[i].y - cam->y;
            dz = o->p[i].z - cam->z;
            if (!(sqrtf(dx * dx + dy * dy + dz * dz) > 32767.0f)) {
                r = func_80058940(360);
                func_80056980(&m3, r);
                func_80056E5C(&m2, sc, sc, sc);
                func_80056EA8(&m2, &m3, &m2);
                func_80056EA8(&m2, &m1, &m2);
                func_80056C2C(&m2, D_8017C7F0 + D_8017C118 * 128 + idx * 64, dx, dy, dz);
                { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
                { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((s & 0xFFF) << 12) | (t & 0xFFF); g->w1 = 0; }
                { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = 0xFF000000 | ((u32)a & 0xFF); }
                { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015D678; }
            }
        }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
