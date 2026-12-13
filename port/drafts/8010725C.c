/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s32 f0; u8 pad4[4]; s32 f8; u8 padC[4]; s32 f10; s32 f14; } VW;
typedef struct { s32 mode; u8 pad4[0x68 - 4]; VW *P32 vw; u8 pad6C[0x80 - 0x6C]; f32 f80; f32 f84; f32 f88; u8 pad8C[0xA4 - 0x8C]; u8 *P32 texbase; } HD;
typedef struct { u8 pad0[0x9C]; s32 f9C; } SUB;
typedef struct { u8 pad0[0x5A4]; s32 f5A4; } TGT;
typedef struct {
    V3 pos; u8 padC[0xF4 - 0xC]; f32 fF4; u8 padF8[4]; f32 fFC; f32 f100; u8 pad104[4]; f32 f108; u8 pad10C[0x310 - 0x10C];
    SUB *P32 f310; u8 pad314[0x328 - 0x314]; s32 f328; u8 pad32C[0x390 - 0x32C]; TGT *P32 f390; u8 pad394[0x558 - 0x394]; s32 f558;
    u8 pad55C[4]; s32 f560; u8 pad564[0x588 - 0x564]; s32 f588; u8 pad58C[0x5BC - 0x58C]; s32 f5BC; u8 pad5C0[0x668 - 0x5C0];
} OB;
extern Gfx *P32 D_80173CC0;
extern HD D_80168F18;
extern u8 D_80158610[];
extern s32 D_80091968, D_80091E74, D_80158A20;
extern OB D_80170880[];
extern s32 D_80158A90[][4];
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80058584(MT *, f32, f32, f32, f32, f32, f32);
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_801040DC(s32 x, s32 y, u32 w, u32 h, Vec3f *dir, Vec3f *up, f32 s);
f32 sqrtf(f32);
f32 fabsf(f32);
#define RAW(w0_, w1_) { Gfx *_g = D_80173CC0++; _g->w0 = (w0_); _g->w1 = (w1_); }

void func_8010725C(OB * P32 o) {
    MT m;
    V3 d;
    V3 a;
    V3 b;
    V3 e;
    V3 c;
    u8 wh[4];
    s32 x0, y0;
    VW *vw;
    OB *p;
    s32 i, vis, dx, dy;
    f32 rx, ry, s, sc, dist, dot;

    vw = D_80168F18.vw;
    x0 = vw->f0 + vw->f10;
    y0 = vw->f8 + vw->f14 - 8;
    if (D_80168F18.mode == 1) {
        rx = vw->f10 - D_80168F18.f80 * 32.0f;
        ry = vw->f14 - D_80168F18.f84 * 28.0f;
    } else {
        rx = vw->f10 - D_80168F18.f80 * 16.0f;
        ry = vw->f14 - D_80168F18.f84 * 32.0f;
    }
    wh[2] = 16;
    wh[3] = 15;
    RAW(0xFD500000, (u32)D_80158610);
    RAW(0xF5500000, 0x07080200);
    RAW(0xE6000000, 0);
    RAW(0xF3000000, 0x0703B800);
    RAW(0xE7000000, 0);
    RAW(0xF5400200, 0x00080200);
    RAW(0xF2000000, 0x0003C038);
    c.z = -1.0f;
    a.x = o->fF4;
    a.y = 0.0f;
    a.z = o->fFC;
    b.x = o->f100;
    b.y = 0.0f;
    b.z = o->f108;
    c.x = c.y = a.y;
    s = D_80168F18.f88 * 0.75f;
    for (i = 0; i < D_80091968; i++) {
        if (i == o->f560 || (&D_80170880[i])->f558 != 0 || (&D_80170880[i])->f588 == 5) {
            continue;
        }
        RAW(0xFD100000, (u32)(D_80168F18.texbase + i * 32));
        RAW(0xE8000000, 0);
        RAW(0xF5000100, 0x07000000);
        RAW(0xE6000000, 0);
        RAW(0xF0000000, 0x0703C000);
        RAW(0xE7000000, 0);
        e.x = (&D_80170880[i])->fF4;
        e.y = 0.0f;
        e.z = (&D_80170880[i])->fFC;
        func_80056788(&e.x, &e.y, &e.z);
        d.x = o->pos.x - (&D_80170880[i])->pos.x;
        d.y = 0.0f;
        d.z = o->pos.z - (&D_80170880[i])->pos.z;
        dist = sqrtf(d.x * d.x + d.z * d.z);
        vis = 0;
        func_80056788(&d.x, &d.y, &d.z);
        dot = d.x * e.x + d.y * e.y + d.z * e.z;
        if ((&D_80170880[i])->f310->f9C != 0 && 0.985f < dot) {
            vis = 1;
        } else if ((&D_80170880[i])->f5BC != 0) {
            switch ((&D_80170880[i])->f328) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                if (0.985f < dot) {
                    vis = 1;
                }
                break;
            case 20:
            case 22:
            case 25:
                if (dot < -0.985f) {
                    vis = 1;
                }
                break;
            case 19:
                if (fabsf(dot) < 0.139f) {
                    vis = 1;
                }
                break;
            case 30:
                if ((&D_80170880[i])->f390->f5A4 == o->f560) {
                    vis = 1;
                }
                break;
            }
        }
        if (vis == 1) {
            D_80158A90[o->f560][i] += 8;
            if (D_80158A90[o->f560][i] >= 25) {
                D_80158A90[o->f560][i] = 24;
            }
        }
        if (D_80158A90[o->f560][i] > 0) {
            D_80158A90[o->f560][i]--;
            RAW(0xFB000000, (u8)D_80158A20 | 0xFFFFFF00);
            sc = s * 1.5f;
            if (D_80091E74 & 8) {
                RAW(0xFA000000, 0xFF000000);
            } else {
                RAW(0xFA000000, 0xFFFFFF00);
            }
        } else {
            if (!(dist <= 6144.0f)) {
                dist = 6144.0f;
            }
            do {
                do {
                    sc = s;
                } while (0);
                RAW(0xFB000000, ((((256 - (s32)dist / 32) * D_80158A20) >> 8) & 0xFF) | 0xFFFFFF00);
            } while (0);
            RAW(0xFA000000, 0xFFFFFF00);
        }
        dy = ry * (d.x * a.x + d.y * a.y + d.z * a.z);
        dx = rx * -(d.x * b.x + d.y * b.y + d.z * b.z);
        func_80058584(&m, a.y, 1.0f, a.y, a.x, a.y, a.z);
        func_800576FC(&m, &e, &d);
        do {
            func_801040DC(dx + x0, dy + y0, wh[2], wh[3], &c, &d, sc);
        } while (0);
    }
    RAW(0xE7000000, 0);
    RAW(0xFA000000, 0xFFFFFF00);
    RAW(0xFB000000, (u8)D_80158A20 | 0xFFFFFF00);
}
