/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { V3 a; V3 b; u8 pad18[0x1E0 - 0x18]; s32 f1E0; } PL;
typedef struct { u8 pad0[0xC]; V3 pos; u8 pad18[0x60 - 0x18]; V3 f60; V3 f6C; f32 f78; } SH;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118;
extern u8 *P32 D_8017C7F0;
extern Gfx *P32 D_80093B08;
extern Gfx D_80093A98[], D_8015BC00[], D_8015BBB0[];
extern Gfx *P32 D_8016C1BC;
typedef struct { u8 a[8]; u8 l[16]; } LT;
extern LT D_801604F8;
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_80056C2C(f32 *mf, s32 *m, f32 x, f32 y, f32 z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }
#define gSPDisplayList(pkt, dl) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDE000000; _g->w1 = (u32)(dl); }
#define gSPMatrix(pkt, m, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = 0xDA380000 | (p); _g->w1 = (u32)(m); }

void func_8014A97C(PL * P32 pl, SH * P32 sh_A, s32 vp) { SH *sh = sh_A;
    MT ms;
    MT ml;
    MT mr;
    V3 p;
    V3 side;
    V3 *pos;
    MT *qa;
    MT *qb;
    s32 a;
    s32 i;
    f32 f;

    pos = &sh->pos;
    if (pl->f1E0 != 0) {
        return;
    }
    f = sh->f78;
    if (f < 0.2f) {
        a = f * 1275.0f;
    } else if (0.8f < f) {
        a = (1.0f - f) * 1275.0f;
    } else {
        a = 255;
    }
    gSPDisplayList(D_80173CC0++, D_80093B08);
    RAW(0xD7000002, 0x80008000);
    RAW(0xD9FFFFFF, 0x00020000);
    RAW(0xDB020000, 24);
    RAW(0xDC08060A, (u32)&D_801604F8.l);
    RAW(0xDC08090A, (u32)&D_801604F8.a);
    RAW(0xFC127FFF, 0xFFFFFA38);
    RAW(0xFB000000, a & 0xFF);
    if (a < 255) {
        RAW(0xE200001C, 0xC81049F8);
    } else {
        RAW(0xE200001C, 0xC8103078);
    }
    func_80056E5C(&ms, 0.75f, 0.75f, 0.75f);
    func_80058294((&ml), sh->f60.x, sh->f60.y, sh->f60.z, sh->f6C.x, sh->f6C.y, sh->f6C.z);
    func_80056EA8(&ms, (&ml), (&mr));
    func_80056C2C((&mr), D_8017C7F0 + D_8017C118 * 128 + (vp << 6), pos->x - pl->a.x, pos->y - pl->a.y, pos->z - pl->a.z);
    gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + (vp << 6), 3);
    gSPDisplayList(D_80173CC0++, D_8016C1BC);
    RAW(0xE7000000, 0);
    gSPDisplayList(D_80173CC0++, D_80093A98);
    gSPDisplayList(D_80173CC0++, D_8015BC00);
    RAW(0xFA000000, 0xFF00 | ((a / 2) & 0xFF));
    RAW(0xFB000000, 0xC0D0FF00 | ((a / 2) & 0xFF));
    func_80057B74(&sh->f6C, &sh->f60, &side);
    for (i = 0; i < 2; i++) {
        p = *pos;
        p.x -= sh->f60.x * 768.0f;
        p.y -= sh->f60.y * 768.0f;
        p.z -= sh->f60.z * 768.0f;
        p.x -= sh->f6C.x * 48.0f;
        p.y -= sh->f6C.y * 48.0f;
        p.z -= sh->f6C.z * 48.0f;
        if (i != 0) {
            p.x += side.x * 192.0f;
            p.y += side.y * 192.0f;
            p.z += side.z * 192.0f;
        } else {
            p.x -= side.x * 192.0f;
            p.y -= side.y * 192.0f;
            p.z -= side.z * 192.0f;
        }
        func_80056E5C(&ms, 36.0f, 36.0f, 36.0f);
        func_80058294((&ml), pl->a.x - pl->b.x, pl->a.y - pl->b.y, pl->a.z - pl->b.z, p.x - pl->a.x, p.y - pl->a.y, p.z - pl->a.z);
        func_80056EA8(&ms, (&ml), (&mr));
        func_80056C2C((&mr), D_8017C7F0 + D_8017C118 * 128 + (vp << 6), p.x - pl->a.x, p.y - pl->a.y, p.z - pl->a.z);
        gSPMatrix(D_80173CC0++, D_8017C7F0 + D_8017C118++ * 128 + (vp << 6), 3);
        gSPDisplayList(D_80173CC0++, D_8015BBB0);
        RAW(0xE7000000, 0);
    }
}
