/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 l[2][16]; } LA;
typedef struct { V3 a; V3 b; V3 up; u8 pad24[0xB0 - 0x24]; s32 fB0; } PL;
typedef struct { s32 f0; u8 pad4[0x18 - 4]; V3 f18; V3 f24; V3 f30; } OB;
typedef struct { Gfx *P32 f0; Gfx *P32 f4; Gfx *P32 f8; u8 padC[0x34 - 0xC]; f32 a[3]; f32 b[3]; } MD;
typedef struct { u8 pad0[0x20]; s32 f20; } SL;
extern Gfx *P32 D_80173CC0, *P32 D_80178690;
extern s32 D_80184580;
extern OB D_8018D9E0;
typedef struct { u8 a[8]; u8 l[16]; } LT; extern LT D_800B3A28;
extern LA D_8017C1B0[][2];
extern s32 D_8017C114, D_8017C118, D_80091E70, D_80091E74;
extern u8 *P32 D_8017C7F0;
extern s32 D_8018DB3C;
extern MD *P32 D_8018DB40;
extern SL *P32 D_80091DFC[];
extern MD *P32 D_8017CD30[];
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056ADC(f32 *a, f32 *b, f32 x, f32 y, f32 z);
void func_80057884(f32 *mf, s32 *m);
void func_80056A90(MT *, f32, f32, f32);
void func_8007BA28(void *, f32, f32, f32, f32, f32, f32, f32);
s32 func_800AE614(s32);
void func_800AE674(s32, s32, s32, s32);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }
#define gSPSegment(pkt, s, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDB060000 | ((s) * 4); _g->w1 = (u32)(b); }
#define gSPEndDisplayList(pkt) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDF000000; _g->w1 = 0; }
#define gSPLookAtX(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08000A; _g->w1 = (u32)(l); }
#define gSPLookAtY(pkt, l) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDC08030A; _g->w1 = (u32)(l); }
#define gSPLookAt(pkt, la) { gSPLookAtX(pkt, la); gSPLookAtY(pkt, (u8 *)(la) + 16); }
#define SLOT (D_8017C7F0 + D_8017C118 * 128 + D_80091E70 * 64)

void func_800AD77C(PL * P32 pl) {
    V3 d;
    V3 u;
    V3 e;
    V3 side;
    V3 c;
    MT ml;
    MT m1;
    MT m2;
    OB *o;
    MD *md;
    s32 k;

    if (D_80184580 != 1) {
        return;
    }
    o = &D_8018D9E0;
    if (o->f0 == 0) {
        return;
    }
    d.x = pl->b.x - pl->a.x;
    d.y = pl->b.y - pl->a.y;
    d.z = pl->b.z - pl->a.z;
    e.x = o->f18.x - pl->a.x;
    e.y = o->f18.y - pl->a.y;
    e.z = o->f18.z - pl->a.z;
    if (!(e.x * e.x + e.y * e.y + e.z * e.z < pl->fB0 * pl->fB0)) {
        return;
    }
    if (!(0.0f < e.x * d.x + e.y * d.y + e.z * d.z)) {
        return;
    }
    RAW(0xD9FFFFFF, 0x00020000);
    RAW(0xDB020000, 24);
    RAW(0xDC08060A, (u32)&D_800B3A28.l);
    RAW(0xDC08090A, (u32)&D_800B3A28.a);
    u.x = pl->up.x;
    u.y = pl->up.y;
    u.z = pl->up.z;
    func_80057B74(&e, &u, &side);
    func_8007A6D8(&ml, &D_8017C1B0[D_8017C114][D_80091E70], 0.0f, 0.0f, 0.0f, side.x, side.y, side.z, pl->up.x, pl->up.y, pl->up.z);
    gSPLookAt(D_80173CC0++, &D_8017C1B0[D_8017C114][D_80091E70]);
    D_8017C114++;
    RAW(0xE7000000, 0);
    RAW(0xD7000002, 0x80008000);
    RAW(0xE200001C, 0xC8113078);
    RAW(0xFC127FFF, 0xFFFFF238);
    gSPSegment(D_80173CC0++, 4, D_80178690);
    gSPSegment(D_80173CC0++, 6, D_80178690);
    gSPSegment(D_80173CC0++, 7, D_80178690);
    gSPEndDisplayList(D_80178690++);
    func_80058294(&m1, o->f24.x, o->f24.y, o->f24.z, o->f30.x, o->f30.y, o->f30.z);
    func_80056ADC(&m1, &m2, e.x, e.y, e.z);
    func_80057884(&m2, SLOT);
    gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64, 3);
    k = D_8018DB3C;
    if (k < 0) {
        md = D_8018DB40;
        c.x = (md->a[0] - md->b[0]) * 0.5f;
        c.y = (md->a[1] - md->b[1]) * 0.5f;
        c.z = (md->a[2] - md->b[2]) * 0.5f;
        func_80056A90(&m1, -c.x, -c.y, -c.z);
        func_80057884(&m1, SLOT);
        gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64, 0);
        gSPDisplayList(D_80173CC0++, md->f0);
        RAW(0xE7000000, 0);
    } else if (k < 13) {
        md = D_8017CD30[D_80091DFC[k]->f20];
        c.x = (md->a[0] - md->b[0]) * 0.5f;
        c.y = (md->a[1] - md->b[1]) * 0.5f;
        c.z = (md->a[2] - md->b[2]) * 0.5f;
        func_80056A90(&m1, -c.x, -c.y, -c.z);
        func_80057884(&m1, SLOT);
        gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64, 0);
        gSPDisplayList(D_80173CC0++, md->f0);
        gSPDisplayList(D_80173CC0++, md->f8);
        RAW(0xD8380002, 64);
        func_80056A90(&m1, c.x, c.y, c.z);
        func_80057884(&m1, SLOT);
        gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64, 1);
        gSPDisplayList(D_80173CC0++, md->f4);
        RAW(0xE7000000, 0);
    } else {
        func_8007BA28(SLOT, 180.0f, 180.0f, 0.0f, 0.2f, 0.0f, 0.0f, 0.0f);
        gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64, 1);
        RAW(0xE200001C, 0xC8103078);
        RAW(0xFC127FFF, 0xFFFFF238);
        RAW(0xE3001001, 0x8000);
        func_800AE674(D_8018DB3C % 13, 0, ((D_80091E74 / 4) % func_800AE614(0)) << 8, -1);
        { Gfx *_g = D_80173CC0; _g->w0 = 0xE7000000; _g->w1 = 0; }
    }
}
