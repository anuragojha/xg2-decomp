/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } GW;
typedef struct { f32 m[4][4]; } MF;
typedef struct { u8 pad0[0xA]; u8 r, g, b, fog; u8 padE[6]; f32 fov; Vec3f eye; Vec3f dir; Vec3f up; u8 pad3C[0x24]; s32 shake; } CV;
typedef struct {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20;
    u8 pad24[0xC];
    MF mtx[2];
    s32 fB0;
    u8 padB4[0x1C];
    s32 fD0;
    u8 padD4[0x74];
    f32 f148;
} CB;
extern s32 D_800B3328;
extern void (*P32 D_800B3324)(s32, s32, s32);
extern s32 D_8018D61C, D_8018D620, D_8018D624;
extern GW *P32 D_80173CC0;
extern f32 D_8018D718, D_8018D71C, D_8018D720, D_8018D724, D_8018D728, D_8018D72C, D_8018D730, D_8018D734, D_8018D738;
extern CB D_8018D3E8;
extern CB *P32 D_8018D610;
extern MF *P32 D_8018D614, *P32 D_8018D618;
extern s32 D_8017C118, D_80091E70; extern s32 D_8018D49C[];
extern u8 *P32 D_8017C7F0;
s16 func_80058940(s32);
void func_8007B118(MF *, u16 *, f32, f32, f32, f32, f32);
void func_8007A210(MF *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_8007AC38(MF *, MF *, MF *);

#define GPUT(pkt, a_, b_) { GW *_g = (GW *)(pkt); _g->w0 = (a_); _g->w1 = (b_); }

void func_800A1C30(CV * P32 c) {
    MF persp;
    MF look;
    u16 norm;
    f32 k, dx, dy, dz;
    s32 n, f;
    s32 r, g, b;

    if (D_800B3328 != 0) {
        return;
    }
    D_8018D61C = r = c->r;
    D_8018D620 = g = c->g;
    D_8018D624 = b = c->b;
    if (D_800B3324 != 0) {
        PC_FN(D_800B3324)(r, g, b);
        GPUT(D_80173CC0++, 0xE7000000, 0);
        GPUT(D_80173CC0++, 0xE3000A01, 0x100000);
    }
    D_8018D718 = c->eye.x;
    D_8018D71C = c->eye.y;
    D_8018D720 = c->eye.z;
    D_8018D724 = c->up.x;
    D_8018D728 = c->up.y;
    D_8018D72C = c->up.z;
    D_8018D730 = c->eye.x + c->dir.x;
    D_8018D734 = c->eye.y + c->dir.y;
    D_8018D738 = c->eye.z + c->dir.z;
    if (c->shake == 3) {
        k = 0.0052083335f;
        dx = (func_80058940(256) - 128) * k;
        dy = (func_80058940(256) - 128) * k;
        dz = (func_80058940(256) - 128) * k;
        D_8018D718 += dx;
        D_8018D71C += dy;
        D_8018D720 += dz;
        D_8018D730 += dx;
        D_8018D734 += dy;
        D_8018D738 += dz;
    }
    D_8018D3E8.fB0 = 0x4000;
    D_8018D3E8.fD0 = 0;
    D_8018D3E8.f0 = -D_8018D718;
    D_8018D3E8.f4 = -D_8018D720;
    D_8018D3E8.f8 = -D_8018D71C;
    D_8018D3E8.fC = -D_8018D730;
    D_8018D3E8.f10 = -D_8018D738;
    D_8018D3E8.f14 = -D_8018D734;
    D_8018D3E8.f18 = D_8018D724;
    D_8018D3E8.f1C = D_8018D72C;
    D_8018D3E8.f20 = D_8018D728;
    D_8018D610 = &D_8018D3E8;
    D_8018D3E8.f148 = c->fov * 33.0f;
    func_8007B118(&persp, &norm, D_8018D3E8.f148, 1.33f, 160.0f, 20000.0f, 1.0f);
    func_8007A210(&look, -D_8018D718, D_8018D71C, -D_8018D720, -D_8018D730, D_8018D734, -D_8018D738, D_8018D724, -D_8018D728, D_8018D72C);
    D_8018D614 = (MF *)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64);
    func_8007AC38(&look, &persp, D_8018D614);
    func_8007A210(&look, 0.0f, 0.0f, 0.0f, -c->dir.x, -c->dir.z, -c->dir.y, D_8018D724, D_8018D72C, D_8018D728);
    D_8018D618 = (MF *)(D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64);
    func_8007AC38(&look, &persp, D_8018D618);
    D_8018D610->mtx[D_80091E70] = *D_8018D618;
    GPUT(D_80173CC0++, 0xDB0E0000, norm);
    GPUT(D_80173CC0++, 0xDA380007, (u32)D_8018D614);
    f = 996 - c->fog;
    GPUT(D_80173CC0++, 0xDB080000, ((128000 / (1000 - f)) << 16) | (((500 - f) << 8) / (1000 - f) & 0xFFFF));
    GPUT(D_80173CC0++, 0xF8000000, (c->r << 24) | (c->g << 16) | (c->b << 8) | 0xFF);
    D_8018D49C[0] = f;
}
