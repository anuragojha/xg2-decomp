/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } CAM;
typedef struct { u8 a[8]; u8 l[7][16]; } L7;
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0x10]; L7 lt[2]; u8 padF8[0x130 - 0x118]; f32 f130, f134, f138, f13C, f140, f144, f148; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u32 D_80093B08;
extern u32 *P32 D_801605B0;
void func_800EE224(L7 *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, void *);
void func_800568E8(MT *, f32);

void func_800EABCC(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m1;
    MT m2;
    MT m3;
    f32 v[3];

    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD9FFFFFF; g->w1 = 0x00020000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    func_800EE224(o->lt, o->x, o->y, o->z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 168; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)o->lt[idx].l[0]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)o->lt[idx].l[1]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080C0A; g->w1 = (u32)o->lt[idx].l[2]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080F0A; g->w1 = (u32)o->lt[idx].l[3]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08120A; g->w1 = (u32)o->lt[idx].l[4]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08150A; g->w1 = (u32)o->lt[idx].l[5]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08180A; g->w1 = (u32)o->lt[idx].l[6]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC081B0A; g->w1 = (u32)o->lt[idx].a; }
    v[0] = o->x + o->f13C * o->f148 * 160.0f - cam->x;
    v[1] = o->y + o->f140 * o->f148 * 160.0f - cam->y;
    v[2] = o->z + o->f144 * o->f148 * 160.0f - cam->z;
    func_80056E5C(&m1, o->f148 * 0.33333334f, o->f148 * 0.33333334f, o->f148 * 0.33333334f);
    func_80058294(&m2, o->f130, o->f134, o->f138, o->f13C, o->f140, o->f144);
    func_80056EA8(&m1, &m2, &m3);
    func_80056ADC(&m3, &m1, v[0], v[1], v[2]);
    func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_801605B0[0]; }
    func_800568E8(&m1, -D_80091E74 * 4);
    func_80056ADC(&m1, &m2, 5.8218379f, 1107.9867f, 45.03484f);
    func_80057884(&m2, D_8017C7F0 + D_8017C118 * 128 + idx * 64);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380001; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_801605B0[1]; }
}
