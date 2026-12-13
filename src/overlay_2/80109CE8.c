typedef struct {
    u8 pad0[688];
    s32 f2B0[7];
    s32 f2CC;
    u8 pad2D0[200];
    Vec3f f398;
    u8 pad3A4[140];
    s32 f430;
    u8 pad434[12];
    s32 f440;
    u8 pad444[12];
    s32 f450;
    u8 pad454[4];
    s32 f458;
    u8 pad45C[4];
    s32 f460;
    u8 pad464[292];
    s32 f588;
    u8 pad58C[16];
    s32 f59C;
    s32 f5A0;
    s32 f5A4;
    u8 pad5A8[160];
    f32 f648;
} PL;
typedef struct { s32 x0, x1, y0, y1, cx, cy; } VP;
typedef struct {
    s32 f00, f04, f08, f0C, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38, f3C;
    s32 f40, f44, f48, f4C, f50, f54, f58, f5C, f60, f64;
    VP *P32 vp;
    s32 f6C, f70, f74, f78, f7C;
    f32 f80, f84, scale;
    s32 x, y;
} HD;
typedef struct { s32 v; s8 f4; char name[11]; } T16;
typedef struct { s32 f0[6]; T16 t[2][6]; } RC;
typedef struct { s32 f0; RC rec[13]; u8 padAFC[0xBE0]; s32 f16DC, f16E0; } GS;
extern GS D_80182EA8;
extern s32 D_80184580, D_80158A20, D_8017C958, D_80091E58, D_8017C940;
extern s32 *P32 D_80093350;
f32 sqrtf(f32);

#define LAP(a) (*N64_HI16(&(a)->f430))

void func_80109CE8(PL * P32 r, s32 a1, VP * P32 vp, s32 n, HD * P32 h) {
    s32 best, spd;

    h->f04 = 1;
    h->f4C = 0;
    h->f20 = 0;
    h->f1C = 0;
    h->f28 = 0;
    h->f24 = 0;
    h->f48 = 0;
    h->vp = vp;
    h->f00 = n;
    vp->cx = (vp->x1 - vp->x0) / 2;
    vp->cy = (vp->y1 - vp->y0) / 2;
    if (D_80184580 == 14 || r->f5A4 != 0 || D_80158A20 == 0) {
        h->f04 = 0;
    }
    if (r->f588 == 5 && D_80184580 != 2) {
        h->f04 = 0;
        h->f28 = 1;
    }
    if (D_8017C958 == 0) {
        switch ((u32)n) {
        case 3:
            h->f30 = 0;
            h->f2C = 0;
            h->f40 = 0;
            h->f44 = 0;
            h->f0C = 1;
            h->f08 = 1;
            h->f34 = 0;
            h->f38 = 1;
            h->f18 = 0;
            h->f3C = 1;
            h->f6C = 1;
            h->f14 = 0;
            h->f10 = 0;
            h->scale = 0.6f;
            h->x = vp->x1 - 8;
            h->y = vp->y0 + 24;
            break;
        case 1:
            h->f30 = 0;
            h->f2C = 0;
            h->f40 = 1;
            h->f44 = 1;
            h->f0C = 1;
            h->f08 = 1;
            h->f34 = 1;
            h->f38 = 0;
            h->f18 = 0;
            h->f3C = 1;
            h->f6C = 2;
            h->f14 = 1;
            h->f10 = 1;
            h->scale = 0.75f;
            h->x = vp->x1 - 24;
            h->y = vp->y0 + 32;
            break;
        case 2:
            h->f30 = 0;
            h->f2C = 0;
            h->f44 = 1;
            h->f40 = 0;
            h->f0C = 1;
            h->f08 = 1;
            h->f34 = 0;
            h->f38 = 1;
            h->f18 = 0;
            h->f3C = 1;
            h->f6C = 0;
            h->f14 = 1;
            h->f10 = 1;
            h->scale = 0.75f;
            h->x = vp->x0 + 12;
            h->y = vp->y0 + 72;
            break;
        case 0:
        default:
            h->f30 = 1;
            h->f2C = 1;
            h->f34 = 1;
            h->f44 = 1;
            h->f40 = 1;
            h->f18 = 1;
            h->f38 = 0;
            h->f3C = 1;
            h->f6C = 0;
            h->f14 = 1;
            h->f10 = 1;
            h->scale = 0.75f;
            h->x = vp->x0 + 12;
            h->y = vp->y0 + 72;
            break;
        }
        if (D_80184580 - 1U >= 2 && h->f04 == 1) {
            if (r->f450 == 0) {
                h->f50 = r->f440;
            } else {
                h->f50 = r->f458;
            }
            if (h->f50 < 4) {
                h->f54 = h->f50 + 1;
            } else {
                h->f54 = 5;
            }
            h->f08 = 1;
            h->f58 = LAP(r);
            if (h->f58 != 0) {
                h->f58 = h->f58 - 1;
            }
            if (h->f58 >= D_80091E58) {
                h->f58 = D_80091E58 - 1;
            }
            h->f0C = 1;
        } else {
            h->f0C = 0;
            h->f08 = 0;
            h->f14 = 0;
            h->f10 = 0;
        }
        if (D_80184580 != 2 && D_80184580 != 4 && h->f04 == 1) {
            if (r->f5A0 != 0) {
                r->f5A0 -= D_8017C940 != 1;
                h->f1C = 1;
                h->f64 = r->f5A0 * 4.25f;
                if (h->f64 >= 256) {
                    h->f64 = 255;
                }
                if (r->f59C != 0) {
                    r->f59C -= D_8017C940 != 1;
                    h->f20 = 1;
                }
            }
            if (D_80184580 == 1) {
                h->f48 = 1;
                best = *D_80093350;
                if (r->f2B0[0] > 0 && r->f2B0[0] < best) {
                    h->f74 = r->f2B0[0];
                } else {
                    h->f74 = best;
                }
                if (h->f1C == 0 && h->f20 == 0) {
                    h->f70 = h->f74;
                }
            }
        } else if (D_80184580 == 2) {
            h->f4C = 1;
            h->f78 = r->f2CC;
            h->f7C = D_80182EA8.rec[D_80182EA8.f16DC].t[1][D_80182EA8.f16E0].v;
            if (h->f7C < h->f78) {
                h->f7C = h->f78;
            }
        }
    } else {
        h->f08 = 0;
        h->f0C = 0;
        h->f10 = 0;
        h->f14 = 0;
        h->f18 = 0;
        h->f2C = 0;
        h->f30 = 0;
        h->f3C = 0;
        h->f80 = (vp->x1 - vp->x0) * 0.0036231885f;
        h->f84 = (vp->y1 - vp->y0) * 0.0048076925f;
        h->x = vp->x0 + 16;
        h->y = vp->y0 + 16;
        switch (n) {
        case 1:
            h->f34 = 1;
            h->f38 = 0;
            h->f40 = 1;
            h->f44 = 1;
            h->scale = 1.0f;
            break;
        case 2:
            h->f34 = 0;
            h->f38 = 1;
            h->f40 = 0;
            h->f44 = 1;
            h->scale = 1.0f;
            break;
        default:
            h->f34 = 0;
            h->f38 = 1;
            h->f40 = 0;
            h->f44 = 0;
            h->scale = 0.75f;
            break;
        }
    }
    if (h->f04 == 1) {
        if (r->f450 == 0) {
            spd = sqrtf(r->f398.x * r->f398.x + r->f398.y * r->f398.y + r->f398.z * r->f398.z) * 7.0f;
            r->f460 = spd;
        } else {
            spd = r->f460;
        }
        h->f5C = spd;
        if (r->f648 > 0.0f) {
            h->f24 = 1;
        }
    }
}