/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 x, y, z; } CAM;
typedef struct { MT m[6]; V3 pos[6]; u8 pad1C8[0x286 - 0x1C8]; s16 f286; u16 f288; u16 f28A; u8 pad28C[0x2A4 - 0x28C]; Gfx *P32 f2A4; } OB;
typedef struct { u8 pad0[0x14]; u32 f14; } DL;
typedef struct { u8 pad0[0x14]; DL *P32 f14; } DT;
typedef struct { u8 pad0[0x108]; u32 f108, f10C; } TX;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern TX D_801747D0;
extern DT D_8017CA50;
extern u8 D_80093A98[], D_8015D0A8[];
s16 func_80058940(s32);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);

void func_8012CA04(CAM * P32 cam, OB * P32 o_A, s32 idx) { OB * o = o_A;
    MT unused;
    s32 j, k;
    s32 u, t;
    u8 a;
    MT *m;

    o->f2A4 = D_80178690;
    { Gfx *g = D_80178690++; g->w0 = 0xFD100000; g->w1 = D_801747D0.f108; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5100000; g->w1 = 0x07014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x073FF100; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5101000; g->w1 = 0x00014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0007C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xFD900000; g->w1 = D_801747D0.f10C; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5900100; g->w1 = 0x07014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF3000000; g->w1 = 0x070FF400; }
    { Gfx *g = D_80178690++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF5800500; g->w1 = 0x01014050; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000; g->w1 = 0x0107C07C; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8015D0A8; }
    { Gfx *g = D_80178690++; g->w0 = 0xD7000002; g->w1 = 0x80008000; }
    j = (s16)o->f28A >> 1;
    t = func_80058940(1024);
    a = 255;
    u = o->f286;
    k = 0;
    m = o->m;
    for (; k < 6; k++) {
        func_80056C2C(m, D_8017C7F0 + D_8017C118 * 128 + idx * 64, o->pos[j].x - cam->x, o->pos[j].y - cam->y, o->pos[j].z - cam->z);
        j--;
        { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + idx * 64); }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (u & 0xFFF); g->w1 = 0x0007C07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((t & 0xFFF) << 12); g->w1 = 0x0107C07C; }
        { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = a | 0xFFFFFF00; }
        { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = D_8017CA50.f14->f14; }
        if (j < 0) {
            j = 5;
        }
        u -= 64;
        u = -u;
        t = func_80058940(1024);
        m++;
        a -= 32;
    }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
