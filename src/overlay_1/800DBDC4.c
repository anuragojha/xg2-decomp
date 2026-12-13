/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { u8 pad0[4]; s32 f4, f8; u8 padC[16]; s32 f1C, f20; u8 pad24[8]; } TE;
typedef struct { TE e[8]; s32 cur; } TT;
typedef struct { u8 pad0[90]; u16 f5A; u8 pad5C[50]; u16 f8E; } MN;
extern Gfx *P32 D_80173CC0;
extern TT D_801887D0;
extern s32 D_800E4210;
extern u16 D_800E6E26;
extern MN D_800E4140;
extern u8 D_800B7198[];
extern u32 D_800E6E00, D_800E6E04, D_800E6E08, D_800E6E0C;
extern s32 D_800E6DF8, D_800E6DFC;
void func_800DB34C(s32);
void func_80073368(Gfx *P32 *);
void func_800733A8(Gfx *P32 *);
void *P32 func_800639B0(u16);
void func_80074E6C(Gfx *P32 *, void *, s32, s32, s32, s32);
void func_80065694(u16 *, s32);
void *P32 func_80061894(s32);
void *P32 func_80061EE8(u16 *, void *, u16 *, s32, s32);
void func_80065224(Gfx *P32 *);
void func_80065370(Gfx *P32 *, s32);
void func_80066574();
void func_80065274(Gfx *P32 *);
void func_800D91E4(MN *, s32);

void func_800DBDC4(s32 a) {
    u16 out[256];
    u16 buf[8];
    TE *e = &D_801887D0.e[D_801887D0.cur];
    void *r;

    func_800DB34C(D_800E4210);
    if (e->f8 != 75) {
        func_80073368(&D_80173CC0);
        { Gfx *g = D_80173CC0++; g->w0 = 0xE200001C; g->w1 = 0x005041C8; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFC119623; g->w1 = 0xFF2FFFFF; }
        { Gfx *g = D_80173CC0++; g->w0 = 0xFA000000; g->w1 = (D_800E4210 / 8) | 0xFFFFFF00; }
        func_80074E6C(&D_80173CC0, func_800639B0(D_800E6E26), 0, 360, (D_800E4140.f8E & 4) ? ((D_800E4140.f5A & 4) ? 520 : 640) : 700, 0x10000);
        func_80074E6C(&D_80173CC0, func_800639B0(D_800E6E26), 0, 920, (D_800E4140.f8E & 4) ? ((D_800E4140.f5A & 4) ? 520 : 640) : 700, 0x10000);
        func_800733A8(&D_80173CC0);
    }
    func_80065694(buf, e->f4 + 1);
    r = func_80061EE8(out, func_80061894(e->f8), buf, e->f1C, e->f20);
    func_80065224(&D_80173CC0);
    func_80065370(&D_80173CC0, 0);
    func_80066574(&D_80173CC0, D_800B7198, 1, 14, 0xFFC0C0A0, 0xFF806050, D_800E4210, 60, 72, 200, 240, r);
    func_80065274(&D_80173CC0);
    D_800E6E00 = 0x00C0C0C0;
    D_800E6E04 = 0x00808080;
    D_800E6E08 = 0xFF40FFFF;
    D_800E6E0C = 0xFF0080FF;
    D_800E6DF8 = 16;
    D_800E6DFC = D_800E4210;
    func_800D91E4(&D_800E4140, a);
}