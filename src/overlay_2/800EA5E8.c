/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } CAM;
typedef struct { u8 a[8]; u8 l[7][16]; } L7;
typedef struct { u8 pad0[0xC]; f32 x, y, z; u8 pad18[0x28 - 0x18]; L7 lt[2]; u8 pad118[0x130 - 0x118]; MT m[4]; u8 pad230[0x246 - 0x230]; s16 f246; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u32 D_80093B08;
extern u8 D_8014CF00[];
extern u32 *P32 D_8017CA50[];
void func_800EE224(L7 *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);

void func_800EA5E8(CAM * P32 cam, OB * P32 o_A, s32 idx) { OB * o = o_A;
    MT m;
    s32 ids[4] = { 0, 1, 2, 2 };
    s32 start, i, j;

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
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8014CF00; }
    start = (o->f246 == 1);
    for (j = 0, i = start; i < 4; i++, j++) {
        func_80056C2C(&o->m[i], D_8017C7F0 + (D_8017C118 + j) * 128 + idx * 64, o->x - cam->x, o->y - cam->y, o->z - cam->z);
    }
    for (i = start; i < 4; i++) {
        { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
        { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8017CA50[28][ids[i]]; }
    }
}
