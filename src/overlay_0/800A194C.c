/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } CAM;
typedef struct { u8 pad0[0x14]; f32 f14, f18, f1C, f20; f32 a[3]; f32 b[3]; } OB;
extern Gfx *P32 D_80173CC0;
extern s32 D_8017C118, D_80091E70, D_800B3328, D_80091FCC, D_8018D688;
extern u8 *P32 D_8017C7F0;
extern CAM *P32 D_8018D610;
extern f32 D_8018D634, D_8018D638, D_8018D63C, D_8018D640;
void func_800A15D0(void);
void func_8009F020(f32, f32, f32, f32, f32, f32, f32 *, f32 *, f32 *);
void func_8009EFA0(f32 *, f32 *, f32 *);
void func_8007A758(f32 (*)[4], void *);

s32 func_800A194C(OB * P32 o) {
    f32 m[4][4];
    f32 c0, c1, c2;
    u8 *mtx;
    f32 s, px, py, pz, ux, uy, uz, vx, vy, vz;

    mtx = D_8017C7F0 + D_8017C118++ * 128 + D_80091E70 * 64;
    s = o->f14;
    if (D_800B3328 != 0) {
        px = o->f18 + D_8018D634;
        py = -o->f20 - D_8018D638;
        pz = o->f1C + D_8018D63C;
        ux = o->a[0];
        uy = -o->a[2];
        uz = o->a[1];
        vx = o->b[0];
        vy = -o->b[2];
        vz = o->b[1];
        if (D_80091FCC != 0) {
            px = D_8018D610->x + D_8018D610->x - px;
            ux = -ux;
            vx = -vx;
        }
        if (px * px + py * py + pz * pz > D_8018D640 * D_8018D640) {
            return 0;
        }
    } else {
        px = o->f18;
        py = o->f1C;
        pz = o->f20;
        ux = o->a[0];
        uy = o->a[1];
        uz = o->a[2];
        vx = o->b[0];
        vy = o->b[1];
        vz = o->b[2];
    }
    if (D_8018D688 == 0) {
        func_800A15D0();
    }
    func_8009F020(ux, uy, uz, vx, vy, vz, &c0, &c1, &c2);
    func_8009EFA0(&c0, &c1, &c2);
    m[0][0] = c0 * s;
    m[0][1] = -c1 * s;
    m[0][2] = c2 * s;
    m[0][3] = 0.0f;
    m[1][0] = vx * s;
    m[1][1] = -vy * s;
    m[1][2] = vz * s;
    m[1][3] = 0.0f;
    m[2][0] = ux * s;
    m[2][1] = -uy * s;
    m[2][2] = uz * s;
    m[2][3] = 0.0f;
    m[3][0] = -px;
    m[3][1] = py;
    m[3][2] = -pz;
    m[3][3] = 1.0f;
    func_8007A758(m, mtx);
    { Gfx *g = D_80173CC0++; g->w0 = 0xDA380003; g->w1 = (u32)mtx; }
    return 1;
}
