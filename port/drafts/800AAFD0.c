/* CC_FLAGS: -fforce-addr */
typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 x, y, z, flag; s16 s, t; u8 r, g, b, a; } VT;
typedef struct { f32 x, y, z; } V3;
extern Gfx *P32 D_80173CC0;
extern VT *P32 D_80178690;
extern u8 *P32 D_8018D7F0[];
extern f32 D_8018D810[];
extern s32 D_8018D800[];
extern s32 D_8018D820, D_800B3228, D_80091E74;
extern u8 D_80181EB0[];
f32 fabsf(f32);

#define G(a, b) { Gfx *g = D_80173CC0++; g->w0 = (a); g->w1 = (b); }
#define ABS(x) ((x) >= 0 ? (x) : -(x))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define LEVEL() (D_8018D820 != 0 ? 0x200 : 0x100)

void func_800AAFD0(s32 idx, s32 alpha, V3 * P32 cam, f32 h, s32 r, s32 gg, s32 b, s32 fade, s32 mode) {
    VT *verts;
    VT *v;
    u8 *tex;
    f32 f;
    f32 f_45;
    s32 i, j, n, s;

    s32 xa;
    s16 xa_c157;
    s32 sa;
    s32 za;
    s32 ta;
    s32 ta_c56;
    s32 x;
    s32 z;
    s32 m;
    Gfx * g;
    if (alpha < 0) {
        alpha = 255;
    }
    if (idx < 0) {
        idx = 0;
    }
    if (alpha > 0) {
        tex = D_8018D7F0[idx];
        if (tex != 0) {
            f_45 = fabsf(h - 180.0f);
            if (f_45 < 64.0f) {
                alpha = alpha * f_45 * 0.015625f;
            }
            alpha -= alpha * fade / 255;
            verts = D_80178690;
            D_80178690 = verts + 64;
            v = verts;
            for (sa = 0; sa < 4; sa++) {
                for (i = 0, xa = (sa - 2) << 10; i < 4; i++) {
                    za = (i - 2) << 10;
                    ta = i << 12;
                    ta_c56 = ta;
                    v[0].x = xa;
                    v[0].y = LEVEL();
                    v[0].z = za;
                    v[0].flag = 0;
                    v[0].s = (sa << 12);
                    v[0].t = ta_c56;
                    v[1].x = xa;
                    v[1].y = LEVEL();
                    v[1].z = za + 1024;
                    v[1].flag = 0;
                    v[1].s = (sa << 12);
                    v[1].t = ta_c56 + 4096;
                    v[2].x = xa + 1024;
                    v[2].y = LEVEL();
                    v[2].z = za + 1024;
                    v[2].flag = 0;
                    v[2].s = (sa << 12) + 4096;
                    v[2].t = ta_c56 + 4096;
                    v[3].x = xa + 1024;
                    v[3].y = LEVEL();
                    v[3].z = za;
                    v[3].flag = 0;
                    do {
                        v[3].s = (sa << 12) + 4096;
                        v[3].t = ta_c56;
                    } while (0);
                    v += 4;
                }
            }
            v = verts;
            for (j = 0; j < 64; j++) {
                x = v->x;
                z = v->z;
                do {
                    m = ABS(x);
                    z = ABS(z);
                    if (m < z) m = z;
                    m = 0x1FF - m / 4;
                    if (m > 255) m = 255;
                    if (m > 0) {
                        m = ABS(x);
                        if (m < z) m = z;
                        m = 0x1FF - m / 4;
                        if (m > 255) m = 255;
                        v->a = m;
                    } else {
                        v->a = 0;
                    }
                    v++;
                } while (0);
            }
            G(0xE7000000, 0);
            G(0xE3000A01, 0x100000);
            G(0xD9C0F9FA, 0);
            G(0xD9FFFFFF, 0x200005);
            G(0xDB040004, 1);
            G(0xDB04000C, 1);
            G(0xDB040014, 0xFFFF);
            G(0xDB04001C, 0xFFFF);
            G(0xE3001001, 0);
            G(0xE3001402, 0xC00);
            G(0xE3001201, 0x2000);
            G(0xE3000C00, 0x80000);
            G(0xD7000002, 0x80008000);
            G(0xE3001801, 0x80);
            G(0xF9000000, 0);
            G(0xFA000000, (r << 24) | ((gg & 0xFF) << 16) | ((b & 0xFF) << 8) | (alpha & 0xFF));
            G(0xDA380003, (u32)D_80181EB0);
            G(0xE2001D00, 4);
            G(0xEE000000, 0xFFF00000);
            if (D_8018D820 != 0) {
                if (!(mode == 0 && D_800B3228 != 0)) {
                    G(0xE200001C, 0x0C184240);
                } else {
                    G(0xE200001C, 0x0C184A50);
                }

                G(0xFC1147FF, 0xFFFFFE38);
            } else {
                if (!(mode == 0 && D_800B3228 != 0)) {
                    G(0xE200001C, 0x0F0A4000);
                } else {
                    G(0xE200001C, 0x0C192210);
                }

                G(0xFC114607, 0xF3FFFEFE);
            }
            G(0xFD100000, (u32)tex);
            G(0xF5100000, 0x07014C53);
            G(0xE6000000, 0);
            G(0xF3000000, 0x073FF100);
            G(0xE7000000, 0);
            G(0xF5101000, 0x00014C53);
            G(0xF2000000, 0x0007C07C);
            G(0xFD100000, (u32)(tex + 0x800));
            G(0xF5100100, 0x07014451);
            G(0xE6000000, 0);
            G(0xF3000000, 0x073FF100);
            G(0xE7000000, 0);
            G(0xF5101100, 0x01014451);
            G(0xF2000000, 0x0107C07C);
            f = D_8018D810[idx];
            n = D_8018D800[idx];
            xa = -cam->x * f;
            xa_c157 = xa;
            if (n > 0) {
                xa_c157 += D_80091E74 / n;
            }
            G(0xF2000000 | ((xa_c157 & 0x7F) << 12) | ((s32)(-cam->z * f) & 0x7F), 0x01000000);
            v = verts;
            for (j = 0; j < 4; j++) {
                G(0x01010020, (u32)v);
                for (i = 0; i < 4; i++) {
                    g = D_80173CC0++;
                    g->w0 = 0x06000000 | ((i * 8 & 0xFF) << 16) | (((i * 8 + 2) & 0xFF) << 8) | ((i * 8 + 4) & 0xFF);
                    g->w1 = ((i * 8 & 0xFF) << 16) | (((i * 8 + 4) & 0xFF) << 8) | ((i * 8 + 6) & 0xFF);
                }
                v += 16;
            }
            G(0xE7000000, 0);
            G(0xDB040004, 6);
            G(0xDB04000C, 6);
            G(0xDB040014, 0xFFFA);
            G(0xDB04001C, 0xFFFA);
            G(0xE2001D00, 0);
            G(0xE3001801, 0x40);
            G(0xD9FFFFFF, 0x400);
        }
    }
}
