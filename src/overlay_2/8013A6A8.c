/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z, ax, ay, az, ux, uy, uz; } CAM;
typedef struct { u8 a[8]; u8 l[7][16]; } L7;
typedef struct { L7 lt[2]; u8 padF0[0x108 - 0xF0]; MT m108; MT m148; u8 pad188[0x198 - 0x188]; f32 f198, f19C, f1A0, f1A4, f1A8, f1AC; u8 pad1B0[0x214 - 0x1B0]; s32 f214; u8 pad218[0x298 - 0x218]; f32 f298, f29C, f2A0; } OB;
typedef struct { u32 f0, f4; } DLP;
typedef struct { u8 pad0[0x5C]; u32 *P32 f5C; } DT;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u32 D_80093B08;
extern DT D_8017CA50;
extern u8 D_80160280[], D_8015BC00[], D_8015BBB0[];
void func_800EE224(L7 *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(MT *, void *, f32, f32, f32);

void func_8013A6A8(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m1;
    MT m2;
    f32 dx, dy, dz;

    func_800EE224(o->lt, o->f298, o->f29C, o->f2A0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 168; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)o->lt[idx].l[0]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)o->lt[idx].l[1]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080C0A; g->w1 = (u32)o->lt[idx].l[2]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080F0A; g->w1 = (u32)o->lt[idx].l[3]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08120A; g->w1 = (u32)o->lt[idx].l[4]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08150A; g->w1 = (u32)o->lt[idx].l[5]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08180A; g->w1 = (u32)o->lt[idx].l[6]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC081B0A; g->w1 = (u32)o->lt[idx].a; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80160280; }
    dx = o->f198 - cam->x;
    dy = o->f19C - cam->y;
    dz = o->f1A0 - cam->z;
    func_80056C2C(&o->m108, D_8017C7F0 + D_8017C118 * 128 + idx * 64, dx, dy, dz);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8017CA50.f5C[1]; }
    func_80056C2C(&o->m148, D_8017C7F0 + D_8017C118 * 128 + idx * 64, dx, dy, dz);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8017CA50.f5C[0]; }
    if (o->f214 != 0) {
        func_80056E5C(&m2, 3.0f, 3.0f, 3.0f);
        func_80058294(&m1, cam->x - cam->ax, cam->y - cam->ay, cam->z - cam->az, cam->ux, cam->uy, cam->uz);
        func_80056EA8(&m2, &m1, &m1);
        func_80056C2C(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->f1A4 - cam->x, o->f1A8 - cam->y, o->f1AC - cam->z);
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0x00FFFFFF; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BC00; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BBB0; }
    }
}
