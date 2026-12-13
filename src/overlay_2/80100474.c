/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[16]; } MT;
typedef struct { u8 a[8]; u8 l[7][16]; } LT7;
typedef struct { u8 pad[12]; u8 *P32 dl; } DS;
typedef struct { LT7 lt[2]; u8 padF0[212]; MT m; u8 pad204[0x94]; Vec3f tgt; Gfx *P32 dl; } SH;
extern Gfx *P32 D_80178690;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 *P32 D_80093B08;
extern u8 D_8014D7D0[];
typedef struct { u8 pad[0x58]; DS *P32 p; } DT;
extern DT D_8017CA50;
void func_800EE224(SH *, f32, f32, f32);
void func_80056C2C(MT *, void *, f32, f32, f32);

void func_80100474(Vec3f * P32 cam, SH * P32 o, s32 k) {
    MT m1;
    MT m2;

    o->dl = D_80178690;
    func_800EE224(o, o->tgt.x, o->tgt.y, o->tgt.z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDB020000; g->w1 = 168; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08060A; g->w1 = (u32)o->lt[k].l[0]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08090A; g->w1 = (u32)o->lt[k].l[1]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080C0A; g->w1 = (u32)o->lt[k].l[2]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC080F0A; g->w1 = (u32)o->lt[k].l[3]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08120A; g->w1 = (u32)o->lt[k].l[4]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08150A; g->w1 = (u32)o->lt[k].l[5]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC08180A; g->w1 = (u32)o->lt[k].l[6]; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDC081B0A; g->w1 = (u32)o->lt[k].a; }
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->tgt.x - cam->x, o->tgt.y - cam->y, o->tgt.z - cam->z);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093B08; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8014D7D0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_8017CA50.p->dl; }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
