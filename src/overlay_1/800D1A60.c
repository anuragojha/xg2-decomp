/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
extern Gfx *P32 D_80173CC0;
extern s32 D_800E64B0, D_80184580, D_80092B64, D_80092B60, D_800E4A9C;
extern f32 D_800E1F78, D_800E1F7C, D_800E6514, D_800E6518;
extern u8 D_80182078[], D_80181EB0[];
f32 sqrtf(f32);
void func_800CF920(f32 *, s32 *);
void func_80060960(Gfx *P32 *, s16, s16, s16, s16, s32, s32, s32, u32, u32, u32, u32);
void func_8006114C(Gfx *P32 *);
#define MAX(a, b) ((a) <= (b) ? (b) : (a))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX0(x) ((x) >= 0.0f ? (x) : 0.0f)
#define MAX0I(x) ((x) >= 0 ? (x) : 0)
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_800D1A60(void) {
    f32 sc;
    s32 h;
    s32 n, i;
    f32 a, b, e;
    s32 y, x, w, al, v;
    u32 c1, c2;
    f32 k, m, z;

    if (D_800E64B0 == 1) {
        n = (D_80184580 == 5) ? 1 : 3;
    } else {
        n = D_800E64B0;
    }
    func_800CF920(&sc, &h);
    RAW(0xDA380007, (u32)D_80182078);
    RAW(0xDA380003, (u32)D_80181EB0);
    RAW(0xE3000A01, 0);
    RAW(0xE200001C, 0x00504240);
    RAW(0xFCFFFFFF, 0xFFFE793C);
    for (i = 0; i <= n; i++) {
        z = 0.0f;
        m = 255.0f;
        k = 0.003921569f;
        if (D_800E64B0 == 1 && i == 2) {
            continue;
        }
        a = MAX(D_800E1F78 * 1.5f - 0.5f, 0.0f);
        if (D_80092B64 != 0) {
            b = (0.0f <= (m - D_800E1F7C * 2)) ? (m - D_800E1F7C * 2) * k : 0.0f;
            a = (0.0f <= (m - D_800E1F7C * 2)) ? a * k * (b * (m - D_800E1F7C * 2)) : 0.0f;
        } else if (D_80092B60 != 0) {
            a = (0.0f <= (m - D_800E1F7C * 2)) ? (m - D_800E1F7C * 2) * (a * k) : 0.0f;
        } else {
            a = a * k * (m - D_800E1F7C);
        }
        a = a * 2 - (D_800E4A9C == 2 ? (f32)(n - i) / n : (f32)i / n);
        if (D_800E6518 < D_800E6514) e = D_800E6514 * 2 - (f32)(n - i) / n; else e = D_800E6514 * 2 - (f32)i / n;
        if (MIN(e, 1.0f) <= 0.0f || MIN(a, 1.0f) <= 0.0f) {
            a = z;
        } else {
            a = MIN(a, 1.0f) * MIN(e, 1.0f);
        }
        y = (i * h - n * h / 2) * sc * 2.16f + 118.0f;
        x = sqrtf(10000 - (y - 120) * (y - 120)) + 140.0f;
        w = (1.0f - a) * (1.0f - a) * -240.0f;
        al = a * 128.0f;
        func_80060960(&D_80173CC0, 1, y, MAX0I(w + x * 2 / 3), 2, 0, 0, 0, (al << 24) | 0xFFFFFF, (al << 24) | 0xC08000, (al << 24) | 0xC08000, (al << 24) | 0xFFFFFF);
        v = w + x * 2 / 3 + 1;
        if (v <= 0) {
            v = 1;
        }
        func_80060960(&D_80173CC0, v, y, MAX0I(w + x / 3), 2, 0, 0, 0, (al << 24) | 0xC08000, 0xC000C0, 0xC000C0, (al << 24) | 0xC08000);
    }
    func_8006114C(&D_80173CC0);
}
