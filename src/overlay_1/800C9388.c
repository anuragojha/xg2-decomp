/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_80092B5C;
extern u8 *P32 D_8017C7F0;
extern f32 D_800E1F78;
extern u8 D_800E4A9B;
#ifdef TARGET_PC
extern s32 D_800E4A98;
#define D_800E4A9B (*(u8 *)&D_800E4A98) /* the word's low byte: N64 +3, PC +0 */
#endif
extern char D_800B619C[];
f32 func_8007B5A8(f32);
f32 func_80079DB8(f32);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void func_80065224(Gfx *P32 *);
void func_80065370(Gfx *P32 *, s32);
/* permuter find: a volatile-qualified return type makes the call a scheduling barrier */
volatile unsigned int func_80066574();

#define MAX(a, b) ((a) <= (b) ? (b) : (a))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define CL(v) MAX(MIN(v, 255), 0)

void func_800C9388(f32 a) {
    u8 *mtx;
    f32 d;
    f32 x, y, z;
    s32 k, r, b;
    u32 col;

    mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    { f32 e = 1.0f - D_800E1F78; d = e * e; }
    x = func_8007B5A8(D_80092B5C * 0.022222222f) * 10.0f;
    y = func_8007B5A8(D_80092B5C * 0.028571429f) * 30.0f;
    z = func_80079DB8(D_80092B5C * 0.016666668f) * 5.0f;
    k = y + y + 225.0f;
    r = 225.0f - x * 3.0f;
    b = x * 3.0f + 225.0f;
    col = (u32)CL(k * r / 255) | (CL(k * 128 / 255) << 8) | (CL(k * b / 255) << 16) | 0xFF000000;
    func_8007BA28(mtx, x, y, z, a, 310.0f - d * 30.0f, d * 15.0f + 20.0f, d * 320.0f + 256.0f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)mtx; }
    func_80065224(&D_80173CC0);
    func_80065370(&D_80173CC0, 0);
    func_80066574(&D_80173CC0, D_800B619C, 0, 16, col, 0, 2, 1, 1);
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC121A24; g->w1 = 0xFF37FFFF; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = D_800E4A9B; }
}
