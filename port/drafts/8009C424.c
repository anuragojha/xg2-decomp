typedef struct { s16 x; u8 w; u8 h; } Pt;
typedef struct { Pt pts[8]; s32 f20; s32 *P32 A; s32 f28, f2C; u8 *P32 buf; u8 pad34[0x10]; } El;
typedef struct { u8 pad0[0x24]; El e[4]; s32 n; } FX;
extern s32 D_8017CC58;
extern u32 D_800B2D74;
u64 func_8007C948(void);
s32 func_80058940(s32);

void func_8009C424(FX * P32 fx) {
    u32 t0;
    s32 i, j, k, x;
    u16 it;

    El * e;
    u8 * row;
    s32 max;
    u8 * q;
    Pt * pt;
    s32 span;
    u32 w;
    u32 m;
    s32 * a;
    s32 * b;
    do {
        if (fx->n == 0) {
            return;
        }
        do {
            t0 = func_8007C948();
        } while (0);
        for (it = 0; it < D_8017CC58; it++) {
            for (i = 0; i < fx->n; i++) {

                (&fx->e[i])->pts[0].x = 16;
                row = (&fx->e[i])->buf + 1536;
                {
                    q = (&fx->e[i])->buf + 1567;
                    for (k = 31; k >= 0; k--) {
                        *q-- = 0;
                    }
                }
                max = 0;
                for (k = 0; k < 8; k++) {
                    pt = &(&fx->e[i])->pts[k];
                    for (x = pt->x - pt->w; x < pt->x + pt->w; x++) {
                        do {
                            if ((u32)x < 32) {
                                s32 d = pt->x - x;
                                s32 v;
                                if (d < 0) {
                                    d = -d;
                                }
                                v = row[x] + pt->h - d;
                                if (v < 48) {
                                    row[x] = v;
                                    if (max < v) {
                                        max = v;
                                    }
                                } else {
                                    row[x] = 48;
                                    max = 48;
                                }
                            }
                        } while (0);
                    }
                    j = (s16)func_80058940(96) / 32 - 1;
            pt->x += j;
                    span = 32 - pt->w * 2;
                    if (pt->x < pt->w) {
                        pt->x += span;
                    }
                    if (pt->x >= 32 - pt->w) {
                        pt->x -= span;
                    }
                }
                do {
                    (&fx->e[i])->A[48] = max;
                    {
                        u32 *dst = (u32 *)(&fx->e[i])->buf;
                        u32 *src = dst + 8;
                        s32 jj, kk;
                        for (jj = 0; jj < 48; jj++) {
                            for (kk = 0; kk < 8; kk++) {
                                w = *src++;
                                m = (w & 0xFF000000) ? 0x01000000 : 0;
                                if (w & 0xFF0000) {
                                    m |= 0x10000;
                                }
                                if (w & 0xFF00) {
                                    m |= 0x100;
                                }
                                if (w & 0xFF) {
                                    m |= 1;
                                }
                                w -= m;
                                *dst++ = w;
                            }
                        }
                    }
                    {
                        do {
                            a = (&fx->e[i])->A;
                        } while (0);
                        b = a + 1;
                        for (j = 0; j < 48; j++) {
                            s32 v = *b++;
                            if (v != 0) {
                                v--;
                            }
                            *a++ = v;
                        }
                    }
                } while (0);
            }
        }
        D_800B2D74 = (u32)func_8007C948() - t0;
    } while (0);
}
