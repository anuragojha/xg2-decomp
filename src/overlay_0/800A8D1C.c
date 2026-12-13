/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z, ax, ay, az, ux, uy, uz; } CAM;
typedef struct { u8 pad0[0xA0]; MT m; } PAR;
typedef struct { u8 pad0[0xC]; f32 pos[3]; Gfx *P32 f18; u8 pad1C[8]; MT m; PAR *P32 f64; u8 pad68[8]; u32 f70; u8 f74, f75, f76, f77; u8 pad78[0x82 - 0x78]; s16 f82; } OB;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_800B38F0[], D_800B36F0[], D_800B34F0[], D_800B3960[], D_800B53C0[], D_800B4040[];
void func_80056A90(MT *, f32, f32, f32);
void func_800576FC(MT *, f32 *, f32 *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(MT *, void *, f32, f32, f32);
#ifdef TARGET_PC
void xg2_mtx_id(void *id, void *view, s32 far); /* port/src/interp.cpp: the next matrix is this object's */
#endif

void func_800A8D1C(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m1;
    MT m2;
    f32 v[3];

    o->f18 = D_80178690;
    if (o->f82 == 0) {
        Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0;
        return;
    }
    if (o->f64 == 0) {
        func_80056A90(&m1, 0.0f, 0.0f, 0.0f);
        func_800576FC(&m1, o->pos, v);
    } else {
        func_800576FC(&o->f64->m, o->pos, v);
    }
    func_80058294(&m1, cam->ax - cam->x, cam->ay - cam->y, cam->az - cam->z, cam->ux, cam->uy, cam->uz);
    func_80056EA8(&o->m, &m1, &m2);
#ifdef TARGET_PC
    xg2_mtx_id(o, cam, 2000);
#endif
    func_80056C2C(&m2, D_8017C7F0 + D_8017C118 * 128 + idx * 64, v[0] - cam->x, v[1] - cam->y, v[2] - cam->z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B38F0; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = (o->f74 << 24) | (o->f75 << 16) | (o->f76 << 8) | o->f77; }
    if (o->f64 != 0) {
        { Gfx *g = D_80178690++; g->w0 = 0xFC5095FF; g->w1 = 0x3FFDFE38; }
        { Gfx *g = D_80178690++; g->w0 = 0xFD88000F; g->w1 = (u32)D_800B36F0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5880400; g->w1 = 0x07014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF4000000; g->w1 = 0x0703E07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5800400; g->w1 = 0x00014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0007C07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = (u32)D_800B34F0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5900100; g->w1 = 0x07014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x070FF400; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5800500; g->w1 = 0x01014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((D_80091E74 * 10) & 0xFFF); g->w1 = 0x0107C07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B3960; }
    } else {
        { Gfx *g = D_80178690++; g->w0 = 0xFD88000F; g->w1 = o->f70; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5880400; g->w1 = 0x07014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF4000000; g->w1 = 0x0703E07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5800400; g->w1 = 0x00014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0007C07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = (u32)D_800B53C0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5900100; g->w1 = 0x07014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x070FF400; }
        { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80178690++; g->w0 = 0xF5800500; g->w1 = 0x01014050; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_800B4040; }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
