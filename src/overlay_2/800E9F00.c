/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { u8 a[8]; u8 l[7][16]; } LT7;
typedef struct { u8 pad[0x6C]; u32 *P32 tbl; } DT;
typedef struct { u8 pad0[12]; Vec3f pos; u8 pad18[16]; LT7 lt[2]; u8 pad118[24]; MT m; u8 pad170[44]; s32 f19C; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_8014CED8[];
extern DT D_8017CA50;
void func_800EE224(LT7 *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);

void func_800E9F00(Vec3f * P32 cam, OB * P32 o, s32 k) {
    MT unused;

    func_800EE224(o->lt, o->pos.x, o->pos.y, o->pos.z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 168; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)o->lt[k].l[0]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)o->lt[k].l[1]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080C0A; g->w1 = (u32)o->lt[k].l[2]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080F0A; g->w1 = (u32)o->lt[k].l[3]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08120A; g->w1 = (u32)o->lt[k].l[4]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08150A; g->w1 = (u32)o->lt[k].l[5]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08180A; g->w1 = (u32)o->lt[k].l[6]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC081B0A; g->w1 = (u32)o->lt[k].a; }
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->pos.x - cam->x, o->pos.y - cam->y, o->pos.z - cam->z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8014CED8; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = D_8017CA50.tbl[o->f19C]; }
}