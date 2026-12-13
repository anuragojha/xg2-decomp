typedef struct { u8 pad[0x20]; s32 *P32 f20; s32 *P32 f24; u16 *P32 pal; u32 *P32 dst; u32 *P32 src; u16 *P32 dst2; } FX;
extern u8 D_800B2CC8[];

void func_8009C054(FX * P32 fx) {
    s32 i, j;
    u32 *d0;
    u16 *pal;
    u32 *src;
    u16 *e0;
    s32 *f8;
    u32 *d1;
    u16 *e1;
    s32 *f4;

    d0 = fx->dst;
    pal = fx->pal;
    src = fx->src + 8;
    e0 = fx->dst2;
    f8 = fx->f20 + 1;
    d1 = d0 + 16;
    e1 = e0 + 8;
    f4 = fx->f24 + 1;

    for (i = 1; i < 48; i += 2) {
        if (*f4++ == 0) {
            if (*f8 == 0) {
                for (j = 0; j < 32; j += 4) {
                    *e1++ = 0;
                    *e0++ = 0;
                }
                *f8 = 1;
            } else {
                e1 += 8;
                e0 += 8;
            }
            src += 8;
            d0 += 16;
            d1 += 16;
        } else {
            *f8 = 0;
            for (j = 0; j < 32; j += 4) {
                s32 w = *src++;
                if (w == 0) {
                    d1 += 2;
                    d0 += 2;
                    *e1++ = 0;
                    *e0 = 0;
                } else {
                    s32 a = (u32)w >> 24;
                    s32 a1 = a + 1;
                    s32 b = (w >> 16) & 0xFF;
                    s32 b1 = b + 1;
                    s32 c = (w >> 8) & 0xFF;
                    s32 c1 = c + 1;
                    s32 d = w & 0xFF;
                    s32 d1_ = d + 1;
                    u8 *ta = &D_800B2CC8[a], *ta1 = &D_800B2CC8[a1], *tb = &D_800B2CC8[b], *tb1 = &D_800B2CC8[b1];
                    u8 *tc = &D_800B2CC8[c], *tc1 = &D_800B2CC8[c1], *td = &D_800B2CC8[d], *td1 = &D_800B2CC8[d1_];

                    do {
                        *d1++ = (pal[a1] << 16) | pal[b1];
                        *d0++ = (pal[a] << 16) | pal[b];
                        *d1++ = (pal[c1] << 16) | pal[d1_];
                        *d0++ = (pal[c] << 16) | pal[d];
                        *e1++ = ((*tb1 | (*ta1 << 4)) << 8) | (*td1 | (*tc1 << 4));
                        *e0 = ((*tb | (*ta << 4)) << 8) | (*td | (*tc << 4));
                    } while (0);
                }
                e0++;
            }
        }
        src += 8;
        d0 += 16;
        d1 += 16;
        f4++;
        do {
            e0 += 8;
            f8 += 2;
            e1 += 8;
        } while (0);
    }
}

