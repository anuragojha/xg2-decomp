/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s32 f0; u8 pad4[4]; s32 f8; u8 padC[0x2C - 0xC]; } EV;
typedef struct { s32 f0, f4; u8 pad8[4]; s32 fC; u8 pad10[0x2C - 0x10]; } RS;
typedef struct { EV e[8]; s32 f160; u8 pad164[0x38C - 0x164]; RS r[16]; } ST;
extern Gfx *P32 D_80173CC0;
extern ST D_801887D0;
extern s32 D_80188E1C, D_800E4408, D_800E4410, D_800E6E2C;
extern u16 D_800E6E28;
extern u32 D_800E6DF8, D_800E6DFC, D_800E6E00, D_800E6E04, D_800E6E08, D_800E6E0C;
extern char D_800B71A4[], D_800B71B4[], D_800B71C0[], D_800B71C8[], D_800B71D0[], D_800B71D4[];
extern u8 D_800E4234[];
void func_800DB7E4(s32 v);
void func_80065694(char *, s32);
s32 func_80061894(s32 a0);
u16 *P32 func_80061EA4(s32 a0, s32 a1, s32 a2);
void func_80065224(G *P32 *a0);
void func_80065370(Gfx *P32 *, s32);
void func_80065274(G *P32 *a0);
s32 func_80066574(s32 arg0, u8 *fmt, ...);
void func_800D91E4(void *, s32);
void func_80073368(Gfx *P32 *);
void func_800733A8(G *P32 *gfx);
s32 func_800639B0(u16 i);
void func_80074E6C(Gfx *P32 *, void *, s32, s32, s32, s32);

void func_800DC51C(s32 arg0) {
    u16 buf[256];
    char num[16];
    s32 i, total, cnt, sum;
    u16 *s1, *s2, *s3, *msg;
    u32 col;

    u32 * w;
    total = 0;
    sum = 0;
    cnt = 0;
    for (i = D_801887D0.f160; i >= 0; i--) {
        if (D_801887D0.e[i].f0 == 11) {
            total = D_801887D0.e[i].f8;
            break;
        }
    }
    if (total > 0) {
        for (i = 0; i < 16; i++) {
            if (D_801887D0.r[i].f0 != 0) {
                if (D_801887D0.r[i].f4 != 0) {
                    sum += D_801887D0.r[i].fC;
                } else {
                    cnt++;
                }
            }
        }
    }
    func_800DB7E4(D_800E4408);
    func_80065694(num, D_800E4410 + 1);
    msg = func_80061EA4(buf, func_80061894(84), num);
    func_80065224(&D_80173CC0);
    s1 = PC_ADDR(func_80061894(68));
    s2 = PC_ADDR(func_80061894(67));
    s3 = PC_ADDR(func_80061894(69));
    func_80066574(&D_80173CC0, D_800B71A4, 5, 0x808080, D_800E4408, 2, 48, 56, 1, 1, s1, 0, 210, 56, 1, 1, s2, 4, 296, 56, 1, 1, s3);
    func_80065370(&D_80173CC0, 0);
    func_80066574(&D_80173CC0, D_800B71B4, 0, 32, 320, 1, 0, 16, 0xFFB0B090, 0xFF502010, D_800E4408, msg);
    func_80065274(&D_80173CC0);
    D_800E6E00 = 0xC0C0C0;
    D_800E6E04 = 0x808080;
    D_800E6E08 = 0xFF40FFFF;
    D_800E6E0C = 0xFF0080FF;
    D_800E6DF8 = 16;
    D_800E6DFC = D_800E4408;
    func_800D91E4(D_800E4234, arg0);
    func_80065224(&D_80173CC0);
    if (D_80188E1C + sum < total || cnt >= 16) {
        col = 0xFF4040FF;
    } else {
        col = 0xC0C0C0;
    }
    func_80066574(&D_80173CC0, D_800B71C0, 5, col, D_800E4408);
    func_80066574(&D_80173CC0, D_800B71C8, 4, 256, 192, 1, 1, func_80061894(66), D_800B71D0, (D_80188E1C + sum) / 256);
    if (total > 0) {
        func_80066574(&D_80173CC0, D_800B71D4, 256, 208, 1, 1, func_80061894(85), D_800B71D0, total >> 8);
    }
    func_80065274(&D_80173CC0);
    func_80073368(&D_80173CC0);
    { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
    {
        Gfx *g = D_80173CC0++;
        s32 a;
        g->w0 = 0xFA000000;
        a = D_800E4408;
        g->w1 = ((D_800E6E2C != 0) ? a * 2 / 3 : a / 8) | 0xFFFFFF00;
    }
    func_80074E6C(&D_80173CC0, func_800639B0(D_800E6E28), 2, 1152, 128, 0x10000);
    { Gfx *g = D_80173CC0++; g->w0 = 0xE7000000; g->w1 = 0; }
    {
        Gfx *g = D_80173CC0++;
        s32 a;
        do {
            g->w0 = 0xFA000000;
        } while (0);
        w = &g->w1;
        a = D_800E4408;
        if (D_800E6E2C != 10) {
            a = a * 2 / 3;
        } else {
            a = a / 8;
        }
        *w = a | 0xFFFFFF00;
    }
    func_80074E6C(&D_80173CC0, func_800639B0(D_800E6E28), 3, 1152, 768, 0x10000);
    func_800733A8(&D_80173CC0);
}
