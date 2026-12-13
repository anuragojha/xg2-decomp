/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 x, y, z, ax, ay, az, ux, uy, uz; } CAM;
typedef struct { u8 pad0[0x19C]; MT m; u8 pad1DC[4]; u8 la[16]; u8 lb[16]; u8 pad200[0x20C - 0x200]; V3 pos[4]; u8 pad23C[4]; f32 f240; u8 pad244[0x25C - 0x244]; s32 f25C, f260; u8 pad264[0x298 - 0x264]; f32 f298, f29C, f2A0; Gfx *P32 f2A4; } OB;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
typedef struct { u8 pad0[0x108]; u32 f108, f10C; } TX;
extern TX D_801747D0;
extern u8 D_80093A98[], D_8015CEB0[], D_8015CCB0[], D_8015CB10[], D_8015BC00[], D_8015BBB0[];
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(MT *, void *, f32, f32, f32);

void func_80128128(CAM * P32 cam, OB * P32 o, s32 idx) {
    MT m1;
    MT m2;
    s32 k;
    f32 s;

    o->f2A4 = D_80178690;
    func_80056C2C(&o->m, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->f298 - cam->x, o->f29C - cam->y, o->f2A0 - cam->z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDC08000A; g->w1 = (u32)o->la; }
    { Gfx *g = D_80178690++; g->w0 = 0xDC08030A; g->w1 = (u32)o->lb; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015CEB0; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = D_801747D0.f108; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5100000; g->w1 = 0x07014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF100; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5101000; g->w1 = 0x00014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0007C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = (u32)D_8015CCB0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900100; g->w1 = 0x07014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x070FF400; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800500; g->w1 = 0x01014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((o->f25C & 0xFFF) << 12) | ((o->f260 >> 1) & 0xFFF); g->w1 = 0x0007C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (o->f260 & 0xFFF); g->w1 = 0x0107C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015CB10; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xD9F9FFFF; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BC00; }
    func_80058294(&m1, cam->x - cam->ax, cam->y - cam->ay, cam->z - cam->az, cam->ux, cam->uy, cam->uz);
    s = o->f240 - 0.9f;
    func_80056E5C(&m2, s, s, s);
    func_80056EA8(&m2, &m1, &m1);
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = 0x00FFFFFF; }
    for (k = 0; k < 4; k++) {
        if (k == 2) {
            Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = 0xFF00FFFF;
        }
        func_80056C2C(&m1, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->pos[k].x - cam->x, o->pos[k].y - cam->y, o->pos[k].z - cam->z);
        { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015BBB0; }
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
