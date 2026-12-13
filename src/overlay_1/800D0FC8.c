/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[0x24]; s32 f24; } IT2;
typedef struct { u8 pad0[4]; IT2 *P32 f4; u8 pad8[0x20]; } IT;
typedef struct { u8 pad0[0x16D8]; s32 f16D8; } GS;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern s32 D_800E64B0, D_800E64DC, D_80184580, D_8017C958;
extern IT *P32 D_800E6484;
extern IT *P32 D_800E6490[];
extern GS D_80182EA8;
extern u8 D_800E4A94, D_800E4A95, D_800E4A96, D_800E4A97;
extern char D_800B6A38[];
void func_800CF920(f32 *, s32 *);
void func_8006541C(Gfx *P32 *);
void func_80066574();
void func_8007B55C(void *, f32, f32, f32);
void func_800CF9AC(s32, s32, u32, u32);
void func_800CFF14(s32, s32, u32, u32);
void func_800D0180(s32, s32, u32, u32);
void func_800D0428(s32, s32, u32, u32);
void func_800D05A0(s32, s32, u32, u32);
void func_800D0A4C(s32, s32, u32, u32);
void func_800D0D34(s32, s32, u32, u32);

#define _SHIFTL(v, s, w) (((u32)(v) & ((0x01 << (w)) - 1)) << (s))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))

void func_800D0FC8(void) {
    f32 w;
    s32 h;
    u8 *mtx;
    s32 n, i, x;
    u32 c1, c2;

    mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    if (D_800E64B0 == 1) {
        if (D_80184580 == 5) {
            n = 1;
        } else {
            n = 3;
        }
    } else {
        n = D_800E64B0;
    }
    func_800CF920(&w, &h);
    func_8006541C(&D_80173CC0);
    func_80066574(&D_80173CC0, D_800B6A38, 16);
    func_8007B55C(mtx, w, w, 1.0f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)mtx; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = _SHIFTL((u32)MIN(D_800E4A97 * 1.75f, 255.0f), 24, 8) | _SHIFTL((u32)MIN(D_800E4A96 * 1.75f, 255.0f), 16, 8) | _SHIFTL((u32)MIN(D_800E4A95 * 1.75f, 255.0f), 8, 8) | _SHIFTL(D_800E4A94, 0, 8); }
    for (i = 0; i < n; i++) {
        if (n >= 5 && ((D_800E64DC == 2) ? D_800E6490[i]->f4->f24 : D_800E6484[i].f4->f24) != 0) {
            c1 = 0xFFFF;
            c2 = 0xC0C0C0;
        } else {
            c1 = 0xFFFFFF;
            c2 = 0x808080;
        }
        x = i * h - n * h / 2 + h / 2;
        if (D_800E64B0 == 1) {
            if (i == 1) {
                x += 4;
            } else if (i == 2) {
                x -= 4;
            }
        }
        if ((u32)(D_80182EA8.f16D8 - 1) < 2) {
            func_800CF9AC(i, x, c1, c2);
        } else if (D_80182EA8.f16D8 == 4 && D_800E64DC == 0) {
            func_800CFF14(i, x, c1, c2);
        } else if (D_8017C958 != 0 && D_800E64DC == 0) {
            func_800D0180(i, x, c1, c2);
        } else if (((u32)(D_80182EA8.f16D8 - 4) < 2 && D_800E64DC == 1) || (D_80182EA8.f16D8 == 3 && D_800E64DC == 2)) {
            func_800D0428(i, x, c1, c2);
        } else if (D_800E64DC == 0) {
            func_800D05A0(i, x, c1, c2);
        } else if (D_800E64DC == 1) {
            func_800D0A4C(i, x, c1, c2);
        } else if (D_800E64DC == 2) {
            func_800D0D34(i, x, c1, c2);
        }
    }
}
