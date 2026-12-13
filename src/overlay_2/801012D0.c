/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad[99]; u8 a; u8 pad64[4]; s32 f104, f108; u8 pad70[552]; Vec3f f298; Gfx *P32 dl; } OB;
extern Gfx *P32 D_80178690;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern u8 D_80093A98[], D_801510A8[], D_8014DD90[];
void func_80056C2C(OB *, void *, f32, f32, f32);

/* the alpha is the low byte of the s32 at +0x60 (80101108 stores it as an s32); on little-endian PC
   that byte is at +0x60, not +0x63 */
#ifdef TARGET_PC
#define OB_ALPHA(o) ((u8)*(s32 *)((u8 *)(o) + 96))
#else
#define OB_ALPHA(o) ((o)->a)
#endif

void func_801012D0(Vec3f * P32 cam, OB * P32 o, s32 k) {
    f32 unused[16];

    o->dl = D_80178690;
    func_80056C2C(o, D_8017C7F0 + D_8017C118 * 128 + k * 64, o->f298.x - cam->x, o->f298.y - cam->y, o->f298.z - cam->z);
    { Gfx *g = D_80178690++; g->w0 = 0xDA380003; g->w1 = (u32)(D_8017C7F0 + D_8017C118++ * 128 + k * 64); }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_80093A98; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_801510A8; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | (o->f108 & 0xFFF); g->w1 = 0; }
    { Gfx *g = D_80178690++; g->w0 = 0xF2000000 | ((o->f104 & 0xFFF) << 12); g->w1 = 0x01000000; }
    { Gfx *g = D_80178690++; g->w0 = 0xFA000000; g->w1 = OB_ALPHA(o) | 0xFFFFFF00; }
    { Gfx *g = D_80178690++; g->w0 = 0xDE000000; g->w1 = (u32)D_8014DD90; }
    { Gfx *g = D_80178690++; g->w0 = 0xDF000000; g->w1 = 0; }
}
