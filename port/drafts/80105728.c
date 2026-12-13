/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 x, y, z, w; } P4;
typedef struct {
    u8 pad0[8];
    s32 f8, fC, f10, f14, f18, f1C, f20;
    u8 pad24[0x38 - 0x24];
    s32 f38;
    u8 pad3C[0x48 - 0x3C];
    s32 f48, f4C, f50;
    u8 pad54[4];
    s32 f58, f5C;
    u8 pad60[7];
    u8 f67;
    P4 *P32 f68;
    s32 f6C, f70, f74;
} HS;
typedef struct { u8 pad0[0x588]; s32 f588; u8 pad58C[0x668 - 0x58C]; } PL;
typedef struct { u8 pad0[0x2AC]; s32 f2AC; } OB;
extern Gfx *P32 D_80173CC0;
extern HS D_80168F18;
extern PL D_80170880[];
extern s32 D_80091E74, D_80091E58, D_80091968, D_80158A54, D_8017C940;
extern f32 D_80168EB8, D_80168EBC;
extern s32 D_80158A20;
extern u8 D_80152F80[];
void func_801047F0(OB *, s32, s32);
void func_801045E4(s32, s32, s32);
s32 func_801042FC(s32 c, s32 x, s32 y, s32 font);
void func_801043B4(s32 n, s32 x, s32 y, s32 font);
s32 func_800AE05C(s32 *out);

void func_80105728(OB * P32 p) {
    s32 t;
    u32 c;
    s32 i, cnt;
    f32 x, y;

    HS * h;
    s32 tv;
    if (D_80168F18.f4C == 1) {
        return;
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFD500000; g->w1 = (u32)D_80152F80; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5500000; g->w1 = 0x07000000; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE6000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF3000000; g->w1 = 0x071E30BB; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF5401600; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xF2000000; g->w1 = 0x002BC028; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFF7F0000; }
    if (D_80168F18.f18 == 1) {
        func_801047F0(p, D_80168F18.f68->y - 52, D_80168F18.f68->z + 14);
    } else {
        func_801047F0(p, D_80168F18.f68->y - 52, D_80168F18.f68->z);
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    if (D_80168F18.f1C == 1) {
        if (D_80168F18.f20 == 1 && (D_80091E74 & 8)) {
            if (D_80168F18.f48 == 1) {
                D_80158A54 = 1;
                D_80168EBC = 0.0f;
                D_80168EB8 = -(D_80168F18.f68->x + 114) + D_80168F18.f68->y;
            }
            { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = 0; }
        } else {
            Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = D_80168F18.f67;
        }
        if (D_80168F18.f18 == 1) {
            func_801045E4(p->f2AC, D_80168F18.f68->y - 114, D_80168F18.f68->z + 14);
            if (D_80168F18.f20 != 0) {
                goto skip;
            }
            if (D_80158A54 != 1) {
                goto skip;
            }
            x = D_80168EB8;
            if (D_8017C940 != D_80158A54) {
                x -= x * 0.125f;
            }
            D_80168EB8 = x;
            y = D_80168EBC;
            if (D_8017C940 != D_80158A54) {
                y -= y * 0.125f;
            }
            D_80168EBC = y;
            if (x < 0.1f) {
                D_80158A54 = 0;
                D_80168EB8 = D_80168EBC = 0.0f;
                D_80168F18.f70 = D_80168F18.f74;
            }
            func_801045E4(p->f2AC, D_80168F18.f68->x + D_80168EB8, (D_80168F18.f68->z + 14) + D_80168EBC);
        } else {
            func_801045E4(p->f2AC, D_80168F18.f68->y - 52, D_80168F18.f68->z + 12);
        }
    skip:
        { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFB000000; g->w1 = (u8)D_80158A20; }
    }
    {
        h = &D_80168F18;
        if (h->f48 == 1) {
            func_801045E4(h->f70, h->f68->x, h->f68->z + 14);
            if (func_800AE05C(&t) == 1) {
                tv = t;
                { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
                if (tv >= 0) {
                    Gfx *g = D_80173CC0; c = 0x99FD2900; g->w0 = 0xFA000000; g->w1 = c; D_80173CC0 = g + 1;
                } else {
                    Gfx *g = D_80173CC0; c = 0xF1203900; g->w0 = 0xFA000000; g->w1 = c; D_80173CC0 = g + 1;
                }
                func_801045E4(tv, h->f68->x, h->f68->z + 28);
            }
        }
    }
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = 0xFFFFFF00; }
    if (D_80168F18.fC == 1) {
        if (D_80168F18.f14 == 1) {
            func_801042FC(10, D_80168F18.f68->x + 15, D_80168F18.f68->z + 13, 0);
            func_801042FC(D_80091E58, D_80168F18.f68->x + 23, D_80168F18.f68->z + 13, 0);
        } else {
            func_801042FC(D_80168F18.f58 + 1, D_80168F18.f68->x, D_80168F18.f68->z, 0);
            func_801042FC(10, D_80168F18.f68->x + 8, D_80168F18.f68->z, 0);
            func_801042FC(D_80091E58, D_80168F18.f68->x + 16, D_80168F18.f68->z, 0);
        }
    }
    if (D_80168F18.f8 == 1) {
        if (D_80168F18.f10 == 0) {
            func_801042FC(D_80168F18.f50, D_80168F18.f68->x + 34, D_80168F18.f68->z, 0);
        }
        if (D_80168F18.f10 == 1) {
            cnt = 0;
            for (i = 0; i < D_80091968; i++) {
                if (D_80170880[i].f588 != 5) {
                    cnt++;
                }
            }
            func_801042FC(10, D_80168F18.f68->x + 49, D_80168F18.f68->z + 13, 0);
            func_801042FC(cnt, D_80168F18.f68->x + 57, D_80168F18.f68->z + 13, 0);
        }
    }
    if (D_80168F18.f38 == 1) {
        func_801043B4(D_80168F18.f5C, D_80168F18.f68->y - 26, D_80168F18.f68->w - 17, 0);
    }
}
