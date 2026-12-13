/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 x, y, z, flag; s16 s, t; u8 r, g, b, a; } VT;
typedef struct { f32 x, y, z; } V3;
extern Gfx *P32 D_80173CC0;
extern VT *P32 D_80178690;
extern s32 D_800B3228;
extern u8 D_80182078[], D_80181EB0[];
f32 fabsf(f32);
f64 func_800AC088(f64, f64);
void func_80056788(f32 *, f32 *, f32 *);
void func_80057B74(f32 *, f32 *, f32 *);
#ifdef TARGET_PC
f32 xg2_wide_factor(void); /* port/src/ultra.cpp: picture width / 4:3 width (1 at 4:3) */
void xg2_vtx_tag(void *v, s32 n, void *id); /* port/src/interp.cpp */
#endif

#define G(a, b) { Gfx *g = D_80173CC0++; g->w0 = (a); g->w1 = (b); }
#define MINF(a, b) ((a) <= (b) ? (a) : (b))
#define TC(x) ((MINF((x) * 32.0f, 32767.0f) <= -32767.0f) ? -32767 : (s32)MINF((x) * 32.0f, 32767.0f))

void func_800AA3C8(u8 * P32 tex, s32 alpha, s32 unused, f32 * P32 cam, f32 h, s32 r, s32 gg, s32 b, s32 fade, s32 mode) {
    V3 d;
    V3 u;
    V3 x;
    V3 up;
    VT *v;
    f32 ang, base, k, fa, fb, f;
    f32 dxx, dzz, lo;

    v = D_80178690;
    v[1].x = 320;
    v[2].x = 320;
    v[0].x = 0;
    v[0].y = 0;
    v[0].z = 0;
    v[0].flag = 0;
    v[1].y = 0;
    v[1].z = 0;
    v[1].flag = 0;
    v[2].y = 240;
    v[2].z = 0;
    v[2].flag = 0;
    v[3].x = 0;
    v[3].y = 240;
    v[3].z = 0;
    v[3].flag = 0;
    d.x = cam[3] - cam[0];
    d.y = cam[4] - cam[1];
    D_80178690 = v + 4;
    d.z = cam[5] - cam[2];
    func_80056788(&d.x, &d.y, &d.z);
    up.x = 0.0f;
    up.z = 0.0f;
    up.y = 1.0f;
    dxx = d.x;
    dzz = d.z;
    lo = up.x;
    if (0.9f < d.y) {
        v[0].s = 0;
        v[0].t = 0;
        v[1].s = 0;
        v[1].t = 0;
        v[2].s = 0;
        v[2].t = 0;
        v[3].s = 0;
        v[3].t = 0;
    } else if (d.y < -0.9f) {
        v[0].s = 0;
        v[0].t = 0x400;
        v[1].s = 0;
        v[1].t = 0x400;
        v[2].s = 0;
        v[2].t = 0x400;
        v[3].s = 0;
        v[3].t = 0x400;
    } else {
        base = 20.0f - d.y * 32.0f;
        ang = (f32)func_800AC088(dzz * 65536.0f, dxx * 65536.0f) * 40.7436638f;
        if (ang < lo) { do { ang += 64.0f; } while (ang < 0.0f); }
        while (64.0f < ang) {
            ang -= 64.0f;
        }
        u.x = cam[6];
        u.y = cam[7];
        u.z = cam[8];
        func_80056788(&u.x, &u.y, &u.z);
        func_80057B74(&d.x, &u.x, &x.x);
        d.y = 0.0f;
        func_80056788(&d.x, &d.y, &d.z);
        { f32 t = d.x * u.x + d.y * u.y + d.z * u.z;
        u.x -= d.x * t;
        u.z -= d.z * t; }
        func_80056788(&u.x, &u.y, &u.z);
        { f32 t = d.x * x.x + d.y * x.y + d.z * x.z;
        x.x -= d.x * t;
        x.z -= d.z * t; }
        func_80056788(&x.x, &x.y, &x.z);
        fa = x.y + u.y;
        fb = u.y - x.y;
        f = fabsf(h - 180.0f);
        if (f < 64.0f) {
            alpha = alpha * f * 0.015625f;
        }
        if (180.0f < h) {
            h = (h - 360.0f) * 0.0166666675f;
        } else {
            h = h * 0.0166666675f;
        }
        fa *= h;
        fb *= h;
        v[0].s = TC(ang - fa * 32.0f);
        v[0].t = TC(base - fb * 16.0f);
        v[1].s = TC(ang + fb * 32.0f);
        v[1].t = TC(base - fa * 16.0f);
        v[2].s = TC(ang + fa * 32.0f);
        v[2].t = TC(base + fb * 16.0f);
        v[3].s = TC(ang - fb * 32.0f);
        v[3].t = TC(base + fa * 16.0f);
    }
#ifdef TARGET_PC
    {
        /* widescreen: the backdrop is a flat 320x240 quad, which the renderer keeps in the 4:3 middle. Widen it
           to the picture's shape and carry the texture on at the same rate, so the sky reaches the edges. */
        f32 k = xg2_wide_factor();
        if (k > 1.001f) {
            s32 e = (s32)(160.0f * (k - 1.0f) + 1.0f); /* the extra width at each side, in 320-wide units */
            s32 s0 = v[0].s, s1 = v[1].s, s2 = v[2].s, s3 = v[3].s;
            s32 t0 = v[0].t, t1 = v[1].t, t2 = v[2].t, t3 = v[3].t;
            v[0].x = v[3].x = -e;
            v[1].x = v[2].x = 320 + e;
            v[0].s = s0 - (s1 - s0) * e / 320; v[0].t = t0 - (t1 - t0) * e / 320;
            v[1].s = s1 + (s1 - s0) * e / 320; v[1].t = t1 + (t1 - t0) * e / 320;
            v[3].s = s3 - (s2 - s3) * e / 320; v[3].t = t3 - (t2 - t3) * e / 320;
            v[2].s = s2 + (s2 - s3) * e / 320; v[2].t = t2 + (t2 - t3) * e / 320;
        }
    }
    /* high frame rate: the sky scrolls with the camera's angle; blend its 4 corners between game frames */
    xg2_vtx_tag(v, 4, (void *)0x800AA3C8);
#endif
    alpha -= alpha * fade / 255;
    G(0xE7000000, 0);
    G(0xDA380006, (u32)D_80182078);
    G(0xDA380003, (u32)D_80181EB0);
    G(0xD9C0F9FA, 0);
    G(0xD9FFFFFF, 5);
    if (mode != 0) {
        G(0xE200001C, 0x0F0A2220);
        G(0xEE000000, 0xFFFF0000);
    } else if (D_800B3228 != 0) {
        G(0xE200001C, 0x00552210);
        G(0xEE000000, 0xFFF00000);
    } else {
        G(0xE200001C, 0x0F0A4000);
    }
    G(0xE3000A01, 0);
    G(0xFC157E2A, 0x33FDFCFE);
    G(0xE2001D00, 4);
    G(0xFA000000, (r << 24) | ((gg & 0xFF) << 16) | ((b & 0xFF) << 8) | (alpha & 0xFF));
    G(0xF9000000, 0);
    G(0xE3001001, 0);
    G(0xE3001402, 0xC00);
    G(0xE3001201, 0x2000);
    G(0xE3000C00, 0x80000);
    G(0xD7000002, 0xFFFFFFFF);
    G(0xFD100000, (u32)tex);
    G(0xF5100000, 0x07094060);
    G(0xE6000000, 0);
    G(0xF3000000, 0x077FF080);
    G(0xE7000000, 0);
    G(0xF5102000, 0x00094060);
    G(0xF2000000, 0x000FC07C);
    G(0x01004008, (u32)v);
    G(0x06000204, 0x00000406);
    G(0xE7000000, 0);
    G(0xD9FFFFFF, 0x200400);
    G(0xD7000002, 0x80008000);
    G(0xE2001D00, 0);
}
