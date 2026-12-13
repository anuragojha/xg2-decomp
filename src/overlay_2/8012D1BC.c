/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z, ax, ay, az; u8 pad18[0xB0 - 0x18]; s32 fB0; u8 padB4[0x12C - 0xB4]; s32 f12C; f32 f130; s32 f134; u8 pad138[0x1E0 - 0x138]; s32 f1E0; } CAM;
typedef struct { u8 pad0[0xC]; f32 x, y, z; Gfx *P32 f18; u8 pad1C[8]; f32 f24, f28, f2C; s32 f30; u8 pad34[4]; s32 f38; u8 pad3C[4]; s32 f40; u8 pad44[4]; u8 f48, f49; } OB;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u32 D_8016B688;
extern u8 D_80093A98[], D_8015D118[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(MT *, void *, f32, f32, f32);

void func_8012D1BC(CAM * P32 cam, OB * P32 b, s32 idx) { OB *o = b;
    MT m1;
    MT m2;
    f32 fw[3];
    f32 d[3];
    f32 r, dist;
    f32 dx, dz;

    r = cam->fB0;
    o->f18 = D_80178690;
    fw[0] = cam->ax - cam->x;
    fw[1] = cam->ay - cam->y;
    fw[2] = cam->az - cam->z;
    d[0] = cam->x - o->x;
    d[1] = cam->y - o->y;
    d[2] = cam->z - o->z;
    dist = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (dist < r * r * 0.95f && d[0] * fw[0] + d[1] * fw[1] + d[2] * fw[2] < 0.0f) {
        if (o->f40 > 0) {
            dx = o->x - cam->x;
            dz = o->z - cam->z;
            if (o->f48) {
                dx = -dx;
                dz = -dz;
            }
            func_80058294(&m1, dx, 0.0f, dz, o->f24, o->f28, o->f2C);
            if (o->f49) {
                func_80056E5C(&m2, 0.5f, 1.0f, 0.5f);
                func_80056EA8(&m1, &m2, &m1);
            }
            func_80056C2C(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
            { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
            { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (u8)o->f40 | 0xFFFFFF00; }
            { Gfx *g = D_80178690++; g->w0 = 0xFB000000; g->w1 = (u8)o->f40 | 0xFF00; }
            { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_8016B688; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5900000; g->w1 = 0x07080200; }
            { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF200; }
            { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
            { Gfx *g = D_80178690++; g->w0 = 0xF5800800; g->w1 = 0x00080200; }
            { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x000FC0FC; }
            { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
            { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015D118; }
        }
        if (cam->f1E0 == 0) {
            o->f38 = D_80091E74;
        }
        if (cam->f12C == o->f30) {
            cam->f130 = dist;
            cam->f134 = o->f40;
        } else if (o->f40 > cam->f134) {
            cam->f12C = o->f30;
            cam->f130 = dist;
            cam->f134 = o->f40;
        }
    } else if (cam->f12C == o->f30) {
        cam->f12C = -1;
        cam->f134 = 0;
        cam->f130 = 2147483648.0f;
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
