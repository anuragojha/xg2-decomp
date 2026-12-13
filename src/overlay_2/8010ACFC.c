/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u16 *P32 a; u16 *P32 b; } TT;
extern Gfx *P32 D_80173CC0;
extern s32 D_80091E74, D_80092B84, D_80168FB0;
extern TT *P32 D_80168FAC;
extern char D_800E7BF8[], D_800E7C3C[], D_800E7C4C[], D_800E7C54[];
extern u8 D_80181F50[];
void func_80065224(G *P32 *a0);
void func_80065274(G *P32 *a0);
void func_80063F18(s32 a0);
s32 func_80066574(s32 arg0, u8 *fmt, ...);
f32 func_8007B5A8(f32);

#define MAX(a, b) ((a) <= (b) ? (b) : (a))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define CL(v) MAX(MIN(v, 255), 0)

void func_8010ACFC(void) {
    s32 m, t, idx, rem;
    s32 a, v, dir;
    s32 c0, c1, o0, o1;

    func_80065224(&D_80173CC0);
    func_80063F18(0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC119A23; g->w1 = 0xFF37FFFF; }
    m = D_80092B84;
    m %= 9;
    if (m == 1 || m == 7) {
        t = D_80091E74 - 780;
        idx = t / 150;
        rem = t - idx * 150;
        if (idx < 0 || idx >= D_80168FB0 / 2) {
            goto end;
        }
        if (*D_80168FAC[idx].a != 0 && *D_80168FAC[idx].b != 0) {
            goto complex;
        }
        if (*D_80168FAC[idx].a == 0) {
            idx--;
            a = 255 - (rem * 255) / 150;
        } else {
            a = (rem * 255) / 150;
        }
        a = MIN(a * 16, 255);
        func_80066574(&D_80173CC0, D_800E7C3C, 0, 0xC0C0C0, a, 15, -1, 160, 48, 1, 1, D_80168FAC[idx + 1].b, 12, -1, 160, 96, 1, 240, D_80168FAC[idx].a);
        goto end;
    complex:
            if (rem < 60) {
                v = (rem * 255) / 60;
                dir = 1;
            } else if (rem >= 121) {
                v = ((150 - rem) * 255) / 30;
                dir = -1;
            } else {
                dir = 0;
                v = 255;
            }
            if (dir > 0) {
                a = CL(v * 4 / 3);
                o0 = (a - 255) * (255 - a) * (255 - a) / 65536;
                c1 = CL(v * 4 / 3 - 85);
                o1 = (255 - c1) * (255 - c1) * (255 - c1) / 65536;
            } else {
                a = c1 = v;
                o0 = o1 = 0;
            }
            func_80066574(&D_80173CC0, D_800E7C4C, 0, 16, 0xC0C0C0);
            if (a >= 9) {
                func_80066574(&D_80173CC0, D_800E7C54, a, o0 + 160, 180, 1, 1, D_80168FAC[idx].a);
            }
            if (c1 >= 9) {
                func_80066574(&D_80173CC0, D_800E7C54, c1, o1 + 160, 208, 1, 1, D_80168FAC[idx].b);
            }
            goto end;
    } else {
        v = (s32)(func_8007B5A8(D_80091E74 * 0.083333336f) * 64.0f + 191.0f) & 0xFF;
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (s16)v; }
        func_80066574(&D_80173CC0, D_800E7BF8, 0, 16, 0xC0C0C0, 0, 220, 320, 1, D_80181F50);
    }
end:
    func_80065274(&D_80173CC0);
}
