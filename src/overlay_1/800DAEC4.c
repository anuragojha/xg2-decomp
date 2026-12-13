/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern s32 D_800E6E10, D_800E6E1C;
extern f32 D_800E6E14, D_800E6E18;
extern u8 D_800E6E20, D_800E6E21, D_800E6E22, D_800E6E23, D_800E6E24, D_800E6E25;
extern u8 D_80181E70[];
extern char D_800B7150[];
f32 fabsf(f32);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
void func_80065224(Gfx *P32 *);
void func_80065370(Gfx *P32 *, s32);
void func_80065274(Gfx *P32 *);
void func_80066574();
u16 *P32 func_80061894(s32);

#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void func_800DAEC4(void) {
    s32 i;
    f32 t, k, y;
    s32 a, r, g, b;
    u8 *mtx;

    for (i = 0; (D_800E6E10 == 102) ? (i < 2) : (i < 1); i++) {
        if (i != 0) {
            t = D_800E6E18;
            k = 1.0f - (1.0f - t) * (1.0f - t);
        } else {
            t = D_800E6E14;
            k = t;
        }
        if (t < 0.0f) {
            continue;
        }
        if (D_800E6E10 == 102) {
            a = MAX(0.0f, 255.0f - fabsf(t * 512.0f - 256.0f));
            y = (t - 0.4f) * 1024.0f;
            r = D_800E6E20 * (1.0f - k) + D_800E6E23 * k;
            g = D_800E6E21 * (1.0f - k) + D_800E6E24 * k;
            b = D_800E6E22 * (1.0f - k) + D_800E6E25 * k;
        } else {
            a = MAX(0.0f, 255.0f - fabsf(t * 512.0f - 256.0f));
            r = D_800E6E20;
            g = D_800E6E21;
            b = D_800E6E22;
            if (0.25f < t) {
                y = -256.0f;
            } else {
                y = (0.25f - t) * (0.25f - t) * 4096.0f - 256.0f;
            }
        }
        mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
        func_8007BA28(mtx, 0.0f, 0.0f, 0.0f, 1.0f, 160.0f, 120.0f, y);
        { Gfx *p = D_80173CC0++; p->w0 = 0xDA380003; p->w1 = (u32)mtx; }
        { Gfx *p = D_80173CC0++; p->w0 = 0xDA380007; p->w1 = (u32)D_80181E70; }
        func_80065224(&D_80173CC0);
        func_80065370(&D_80173CC0, 0);
        { Gfx *p = D_80173CC0++; p->w0 = 0xE3000A01; p->w1 = 0x00100000; }
        { Gfx *p = D_80173CC0++; p->w0 = 0xE200001C; p->w1 = 0x0C184240; }
        { Gfx *p = D_80173CC0++; p->w0 = 0xFC1219FF; p->w1 = 0xFF17FE3F; }
        { Gfx *p = D_80173CC0++; p->w0 = 0xFB000000; p->w1 = (a * D_800E6E1C / 255) & 0xFF; }
        func_80066574(&D_80173CC0, D_800B7150, 0, 0, -4, 1, 240, 16, r | (g << 8) | (b << 16) | (a << 24), func_80061894(D_800E6E10));
        func_80065274(&D_80173CC0);
        { Gfx *p = D_80173CC0++; p->w0 = 0xE3000A01; p->w1 = 0; }
    }
}
