/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 l[2][16]; } LA;
typedef struct { s32 f0; s32 f4; s32 f8; u8 padC[4]; s32 f10; s32 f14; } VW;
typedef struct { u8 pad0[0x68]; VW *P32 f68; } HD;
typedef struct { u8 pad0[0x450]; s32 f450; u8 pad454[4]; s32 f458; } RC;
typedef struct { s32 f0; s32 f4; } TM;
extern Gfx *P32 D_80173CC0;
extern f32 D_80178694, D_8017869C;
extern s32 D_80184580, D_8017C958;
extern s32 D_8017CA44, D_80173C18;
extern void *P32 D_80173BC0, *P32 D_80170870;
extern Gfx D_80159A60[];
extern TM D_80173D10[];
extern s32 D_80091E74, D_80091E70, D_8017C118;
extern LA D_80168ED8[];
extern u8 *P32 D_8017C7F0;
extern u8 D_80159B78[][6];
extern MT D_80181E70;
extern Gfx *P32 D_80159A38[];
f32 func_8007B5A8(f32);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_80056A18(MT *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056ADC(MT *, MT *, f32, f32, f32);
void func_80057884(MT *, void *);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }
#define gSPLookAtX(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08000A; _g->w1 = (u32)(l); }
#define gSPLookAtY(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08030A; _g->w1 = (u32)(l); }
#define gSPLookAt(pkt, la) { gSPLookAtX(pkt, la); gSPLookAtY(pkt, (u8 *)(la) + 16); }

void func_8010B22C(s32 unused, RC * P32 r, HD * P32 hd, f32 scale) {
    MT m1;
    MT m2;
    MT ml;
    s32 x, y;
    s32 x0, x1, y0, y1;
    s32 flag;
    s32 n;
    s32 d;
    s32 a;
    f32 rx, ry;
    f32 h, fx0, fy0, fx1, fy1;

    x = hd->f68->f0 + hd->f68->f10;
    y = hd->f68->f8 + hd->f68->f14;
    fx0 = (x - scale * 60.0f) * D_80178694;
    fy0 = (y - scale * 60.0f) * D_8017869C;
    fx1 = (x + scale * 60.0f) * D_80178694;
    fy1 = (y + scale * 60.0f) * D_8017869C;
    x0 = fx0;
    x1 = fx1;
    x0 &= ~1;
    x1 &= ~1;
    y0 = fy0;
    y1 = fy1;
    flag = 0;
    switch ((u32)D_80184580) {
    case 0:
    case 3:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (D_8017C958 == 0) {
            flag = 1;
        }
        break;
    }
    if (flag == 0) {
        return;
    }
    n = r->f458;
    if (r->f450 == 0 || n >= 4) {
        return;
    }
    RAW(0xE7000000, 0);
    RAW(0xE200001C, 0);
    RAW(0xE3000A01, 0x00300000);
    RAW(0xFF100000 | ((D_8017CA44 - 1) & 0xFFF), (u32)D_80173BC0);
    RAW(0xF7000000, 0xFFFCFFFC);
    RAW(0xF6000000 | _SHIFTL(x1 - 1, 14, 10) | _SHIFTL(y1 - 1, 2, 10), _SHIFTL(x0, 14, 10) | _SHIFTL(y0, 2, 10));
    RAW(0xE7000000, 0);
    RAW(0xFF100000 | ((D_8017CA44 - 1) & 0xFFF), (u32)D_80170870);
    gSPDisplayList(D_80173CC0++, D_80159A60);
    RAW(0xED000000, _SHIFTL((s32)(D_8017CA44 * 4.0f), 12, 12) | _SHIFTL((s32)(D_80173C18 * 4.0f), 0, 12));
    d = D_80091E74 - D_80173D10[n - 1].f4;
    if (d < 50) {
        RAW(0xE200001C, 0x0C1849D8);
        a = d * 255 / 50;
    } else {
        RAW(0xE200001C, 0x0C192078);
        a = 255;
    }
    func_8007A6D8(&ml, &D_80168ED8[D_80091E70], 20.0f, 50.0f, 1000.0f, 60.0f, 30.0f, 100.0f, 0.0f, 1.0f, 0.0f);
    RAW(0xD7000002, 0x04000400);
    gSPLookAt(D_80173CC0++, &D_80168ED8[D_80091E70]);
    RAW(0xE7000000, 0);
    rx = func_8007B5A8(D_80091E74 * 0.025f) * 5.0f + 180.0f;
    ry = func_8007B5A8(D_80091E74 * 0.033333335f) * 45.0f;
    func_80056A18(&m1, rx, ry, 0.0f);
    func_80056E5C(&m2, scale, scale, scale);
    func_80056EA8(&m1, &m2, &m1);
    func_80056ADC(&m1, &m1, x, y, 0.0f);
    func_80057884(&m1, D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64);
    RAW(0xFB000000, (D_80159B78[n - 1][0] << 24) | (D_80159B78[n - 1][1] << 16) | (D_80159B78[n - 1][2] << 8) | (a & 0xFF));
    RAW(0xFA000000, (D_80159B78[n - 1][3] << 24) | (D_80159B78[n - 1][4] << 16) | (D_80159B78[n - 1][5] << 8));
    gSPMatrix(D_80173CC0++, &D_80181E70, 7);
    gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64, 3);
    RAW(0xE7000000, 0);
    gSPDisplayList(D_80173CC0++, D_80159A38[n - 1]);
    RAW(0xE7000000, 0);
}
