/* CC_FLAGS: -fforce-addr -fno-cse-skip-blocks */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[0x24]; s32 f24; } IT2;
typedef struct { u8 pad0[4]; IT2 *P32 f4; u8 pad8[0x1C]; s32 f24; } IT;
typedef struct { u8 pad0[0x16D8]; s32 f16D8; } GS;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70;
extern u8 *P32 D_8017C7F0;
extern s32 D_800E64B0, D_800E64DC, D_80184580, D_8017C958, D_800E6540, D_8009334C;
extern u8 D_800E6534;
extern u16 D_800E64B4, D_800E64B6;
extern u32 D_80188E2C, D_80188E30, D_80188E34, D_80188E38;
extern IT *P32 D_800E6484;
extern IT *P32 D_800E6490[];
extern GS D_80182EA8;
extern u8 D_800E4A94, D_800E4A95, D_800E4A96, D_800E4A97;
void func_800CF920(f32 *, s32 *);
void func_8007B55C(void *, f32, f32, f32);
s32 func_800639B0(u16 i);
void func_80074E6C(Gfx *P32 *, void *, s32, s32, s32, s32);

#define _SHIFTL(v, s, w) (((u32)(v) & ((0x01 << (w)) - 1)) << (s))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))

void func_800D1454(void) {
    s32 *g49_6;
    u32 *g47_14;
    s32 cb;
    u32 ca;
    f32 w;
    s32 h;
    u8 *mtx;
    s32 n, i, y, xo, dir, icon, flag;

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
    func_8007B55C(mtx, w, w, 1.0f);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380000; g->w1 = (u32)mtx; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC1298CC; g->w1 = 0xF0FFFE38; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = _SHIFTL((u32)MIN(D_800E4A97 * 1.75f, 255.0f), 24, 8) | _SHIFTL((u32)MIN(D_800E4A96 * 1.75f, 255.0f), 16, 8) | _SHIFTL((u32)MIN(D_800E4A95 * 1.75f, 255.0f), 8, 8) | _SHIFTL(D_800E4A94, 0, 8); }
    g47_14 = &D_80188E34;
    g49_6 = &D_800E64DC;
    for (i = 0; i < n; i++) {
        xo = 0;
        dir = 1;
        icon = -1;
        flag = 1;
        y = i * h - n * h / 2 + h / 2 - 2;
        if ((u32)(D_80182EA8.f16D8 - 1) < 2) {
            if (i == 0) {
                dir = -1;
                icon = D_800E6484->f24;
                xo = -44;
            } else if (i == 2 && D_800E6540 == 0) {
                icon = 26;
                if (D_8009334C == 0) {
                    icon = (s8)((s8)D_800E6534 % 13);
                }
                if (D_80182EA8.f16D8 == 1) {
                    xo = -4;
                } else {
                    xo = 12;
                }
                y -= 4;
            }
        } else if (D_80182EA8.f16D8 == 4 && (*g49_6) == 0) {
            icon = D_800E6484[i].f24;
            xo = -12;
        } else if (D_8017C958 != 0 && (*g49_6) == 0) {
            icon = D_800E6484[i].f24;
            xo = -32;
        } else if (((u32)(D_80182EA8.f16D8 - 4) < 2 && (*g49_6) == 1) || (D_80182EA8.f16D8 == 3 && (*g49_6) == 2)) {
            icon = D_800E6490[i]->f24;
            xo = -4;
        } else {
            if ((*g49_6) == 0) {
                do {
                    icon = D_800E6484[i].f24;
                    if (D_800E6484[i].f4->f24 == 0 && D_80182EA8.f16D8 != 10) {
                        flag = 0;
                    }
                } while (0);
                xo = -28;
            } else if ((*g49_6) == 1) {
                icon = D_800E6484[i].f24;
                if (D_800E6484[i].f4->f24 == 0 && D_80182EA8.f16D8 != 10) {
                    flag = 0;
                }
                xo = -8;
            } else if ((*g49_6) == 2) {
                icon = D_800E6490[i]->f24;
                if (D_800E6490[i]->f4->f24 == 0) {
                    flag = 0;
                }
                xo = -8;
            }
        }
        if (icon < 0) {
            continue;
        }
        if (dir > 0) {
            ca = 0x40FFFFFF;
            cb = 0xC0FFFFFF;
        } else {
            ca = 0xC0FFFFFF;
            cb = 0x40FFFFFF;
        }
        D_80188E38 = D_80188E2C = ca;
        (*g47_14) = D_80188E30 = cb;
        if (icon < 26) {
            if (icon >= 13) {
                func_80074E6C(&D_80173CC0, func_800639B0(D_800E64B6), icon - 13, xo * 4, (s16)(y * 4), 0xC000);
            } else {
                if (flag == 0) {
                    icon += 13;
                }
                func_80074E6C(&D_80173CC0, func_800639B0(D_800E64B4), icon, xo * 4, (s16)(y * 4), 0xC000);
            }
        }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xD8380002; g->w1 = 64; }
}
