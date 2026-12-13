typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { u8 b[32]; } LA;
typedef struct {
    u8 pad0[0xC]; s32 *P32 fC; u8 pad10[0x34 - 0x10]; V3 pos; V3 fwd; u8 pad4C[0x100 - 0x4C]; V3 f100; u8 pad10C[0x2F8 - 0x10C];
    s32 f2F8; u8 pad2FC[0x308 - 0x2FC]; s32 f308; u8 pad30C[0x334 - 0x30C]; V3 up; u8 pad340[0x560 - 0x340]; s32 f560;
    u8 pad564[4]; s32 f568; u8 pad56C[0x588 - 0x56C]; s32 f588; u8 pad58C[0x5B4 - 0x58C]; s32 f5B4;
} OW;
typedef struct {
    u8 pad0[0xC]; V3 pos; u8 pad18[0x1E - 0x18]; s16 f1E; u8 pad20[0x28 - 0x20]; LA lt[2]; MT m; u8 padA8[0xB4 - 0xA8];
    V3 dir; OW *P32 w; u32 fC4, fC8, fCC; u8 fD0; u8 padD1[2]; u8 fD3; s32 fD4; f32 fD8; s32 fDC; f32 fE0; s32 fE4;
    u16 fE8; u16 fEA; s16 state; s16 fEE; s16 fF0; s16 fF2;
} OB;
typedef struct { u8 pad0[0x3C]; u32 f3C; u32 f40; u32 f44; } TX;
extern TX D_801747D0;
extern s32 D_8017CC58, D_80091E70, D_80091E74;
s32 func_800FE40C(OW *, OB *);
u16 func_80058940(s32);
s32 func_800589DC(s32 a0, s32 a1, s32 a2);
void func_80097954(OB *);
void func_8007A6D8(MT *, LA *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
f32 func_8007B5A8(f32);
void func_8005E09C(OW *, s32, f32, s32, s32 *);
void func_8005CE14(s32 a0);

void func_800FE988(OB * P32 o) {
    s32 tq;
    MT m;
    OW *w;
    OB *e;
    s32 r;
    f32 t;

    f32 q_220;
    w = o->w;
    o->pos.x = w->pos.x;
    o->pos.y = w->pos.y;
    o->pos.z = w->pos.z;
    e = o;
    if (w->f5B4 != 0) {
        w->f5B4--;
    }
    switch (o->state) {
    case 0:
        if (w->f308 == 6) {
            o->dir = w->f100;
            o->state = 5;
            o->fEE = 948;
            o->fEA = 0;
            o->fE8 = 0;
            o->fD3 = 0;
            o->fD0 = 0;
            o->fC4 = D_801747D0.f3C;
            o->fC8 = D_801747D0.f44;
            o->fCC = D_801747D0.f40;
            o->fF0 = 0;
            o->fF2 = 0;
        } else {
            r = func_800FE40C(w, o);
            if (r != 0) {
                o->fD3 = 128;
                o->fEA = 456;
                o->fE8 = 0;
                o->state = r;
                o->fF0 = 4096;
            }
        }
        break;
    case 1:
        o->fD3 = 128;
        if (w->f308 == 6) {
            o->state = 0;
            break;
        }
        o->fE8 = func_80058940(16383);
        if (func_800FE40C(w, o) != 0) {
            o->fEA = 456;
            w->f2F8 = 0;
        } else {
            o->fEA += D_8017CC58 * 8;
            if (o->fEA >= 512) {
                o->state = 3;
            }
        }
        break;
    case 2:
        if (w->f308 == 6) {
            o->state = 0;
            o->fF2 = 0;
            break;
        }
        o->fE8 = func_80058940(16383);
        if (func_800FE40C(w, o) != 0) {
            o->fEA = 456;
            w->f2F8 = 0;
        } else {
            o->fEA += D_8017CC58 * 8;
            if (o->fEA >= 512) {
                o->state = 0;
            }
        }
        break;
    case 3:
        if (w->f308 == 6) {
            o->state = 0;
            o->fF2 = 0;
            break;
        }
        r = func_800FE40C(w, o);
        if (r != 0) {
            w->f2F8 = 0;
            o->fEA = 456;
            o->fF0 = 4096;
            o->state = r;
            o->fD3 = 128;
        } else {
            o->fD3 = func_800589DC(0, 128, o->fF0);
            o->fF0 -= D_8017CC58 * 384;
            o->fEA += D_8017CC58 * 8;
            o->fE8 = func_80058940(16383);
            if (o->fEA >= 576) {
                o->state = 4;
            }
        }
        break;
    case 4:
        if (w->f308 == 6) {
            o->state = 0;
            o->fF2 = 0;
            break;
        }
        r = func_800FE40C(w, o);
        if (r != 0) {
            w->f2F8 = 0;
            o->fEA = 456;
            o->fF0 = 4096;
            o->state = r;
            o->fD3 = 255;
        } else {
            o->fD3 = func_800589DC(0, 128, o->fF0);
            o->fF0 -= D_8017CC58 * 128;
            o->fEA += D_8017CC58 * 8;
            o->fE8 = func_80058940(16383);
            if (o->fEA >= 640) {
                o->state = 0;
                w->f308 = 0;
                o->fEE = 0;
                o->fD3 = 0;
                o->fF2 = 0;
            }
        }
        break;
    case 5:
        o->dir.x = -w->f100.x;
        o->dir.y = -w->f100.y;
        o->dir.z = -w->f100.z;
        o->fEA += D_8017CC58;
        o->fE8 -= D_8017CC58 * 2;
        tq = D_8017CC58;
        o->fF0 += tq << 8;
        if (o->fF0 >= 4096) {
            o->fF0 = 4096;
            o->state = 6;
        }
        o->fD0 = func_800589DC(0, 128, o->fF0);
        break;
    case 6:
        o->dir.x = -w->f100.x;
        o->dir.y = -w->f100.y;
        o->dir.z = -w->f100.z;
        o->fEA += D_8017CC58;
        o->fE8 -= D_8017CC58 * 2;
        if (o->fEE > 0) {
            o->fEE -= D_8017CC58;
        } else {
            o->state = 7;
        }
        break;
    case 7:
        o->dir.x = -w->f100.x;
        o->dir.y = -w->f100.y;
        o->dir.z = -w->f100.z;
        o->fEA += D_8017CC58;
        o->fE8 -= D_8017CC58 * 2;
        tq = D_8017CC58;
        o->fF0 -= tq << 7;
        if (o->fF0 <= 0) {
            o->state = 0;
            w->f308 = 0;
            o->fF2 = 0;
            o->fEE = 0;
        }
        o->fD0 = func_800589DC(0, 128, o->fF0);
        break;
    }
    w->f2F8 = 0;
    if (o->state != 0 && *o->w->fC != 0) {
        func_80097954(e);
        if (e->f1E != 0) {
            if (o->dir.x == w->fwd.x && o->dir.y == w->fwd.y && o->dir.z == w->fwd.z) {
                o->dir.x += 0.1f;
                o->dir.y += 0.1f;
                o->dir.z += 0.1f;
            }
            func_8007A6D8(&m, &o->lt[D_80091E70], o->dir.x, o->dir.y, o->dir.z, 0.0f, 0.0f, 0.0f, w->fwd.x, w->fwd.y, w->fwd.z);
            func_80058294(&o->m, w->up.x, w->up.y, w->up.z, w->fwd.x, w->fwd.y, w->fwd.z);
        }
    }
    if (o->w->f568 != 0 && o->w->f588 < 2) {
        if (*o->w->fC != 0) {
            if ((o->state == 1 && o->fF2 == 0) || o->state == 2) {
                t = D_8017CC58;
                o->fD8 = o->fD8 * (1.0f - t * 0.08f) + t * 0.068f;
                func_8005E09C(o->w, 31, o->fD8 + func_8007B5A8((D_80091E74 + o->w->f560) * 0.083333336f) * 0.020833334f, 0xD6D8, &o->fD4);
            } else {
                o->fD8 = 1.0f;
                if (o->fD4 != 0) {
                    func_8005CE14(o->fD4);
                    o->fD4 = 0;
                }
            }
        }
        if (o->state == 1 && o->fF2 != 0) {
            {
                q_220 = D_8017CC58;
                o->fE4 = 0x10000;
                o->fE0 = o->fE0 * (1.0f - q_220 * 0.025f) + q_220 * 0.0449999981f;
            }
        } else {
            o->fE4 -= 4096;
            if (o->fE4 <= 0) {
                o->fE4 = 0;
                o->fE0 = 0.75f;
            }
        }
        if (o->fE4 > 0) {
            func_8005E09C(o->w, 76, o->fE0, o->fE4, &o->fDC);
            return;
        }
    } else if (o->fD4 != 0) {
        func_8005CE14(o->fD4);
        o->fD4 = 0;
    }
    if (o->fDC != 0) {
        func_8005CE14(o->fDC);
        o->fDC = 0;
    }
}
