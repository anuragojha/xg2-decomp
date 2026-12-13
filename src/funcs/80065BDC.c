typedef struct { u8 *P32 f0; u8 *P32 f4; u32 f8; s32 fC; } TE;
extern u16 D_80182E68;
extern s16 D_80182E74, D_80182E76, D_80182E90, D_80182E92, D_80182E94, D_80182E96;
extern u8 D_80182E9C;
extern s32 D_80182E88, D_80182EA0, D_80182EA4;
s32 func_80065B44(TE *, s32, s16);
s32 func_80065008(u8 *, s32, s16, s16, s32);
u16 func_8006421C(void *, u8 *, s32, s16, s16, s32);

void func_80065BDC(void * P32 ctx, TE * P32 e, s32 just) {
    s32 w, i, cnt, gap, off;
    s32 r;
    TE *p;

    w = func_80065B44(e, 0, D_80182E68);
    if (D_80182E68 == 0) {
        return;
    }
    if (D_80182E76 >= D_80182E96 + D_80182E90 || D_80182E76 >= 255) {
        D_80182E68 = 0;
        return;
    }
    if (just == 0 || (D_80182E9C & 6) != 6) {
        if ((D_80182E9C & 6) == 4) {
            D_80182E74 = D_80182E94 + D_80182E92 - w;
        } else if ((D_80182E9C & 6) == 0) {
            D_80182E74 = D_80182E94 + (D_80182E92 - w) / 2;
        }
        for (i = 0; i < D_80182E68; i++) {
            if (e[i].f0 != 0) {
                if (D_80182EA0 != 0 && func_80065008(e[i].f0, e[i].f8, D_80182E74, D_80182E76, e[i].fC)) {
                    if (e[i].f4 != 0 && !func_80065008(e[i].f4, e[i].f8, D_80182E74, D_80182E76, e[i].fC)) {
                        func_8006421C(ctx, e[i].f4, e[i].f8, D_80182E74, D_80182E76, e[i].fC);
                    }
                    D_80182E74 += (e[i].f0[0] * e[i].f8) >> 16;
                } else {
                    r = func_8006421C(ctx, e[i].f0, e[i].f8, D_80182E74, D_80182E76, e[i].fC);
                    if (e[i].f4 != 0) {
                        func_8006421C(ctx, e[i].f4, e[i].f8, D_80182E74, D_80182E76, e[i].fC);
                    }
                    D_80182E74 += r;
                }
            } else {
                D_80182E74 += 6 + D_80182EA4 / 4;
            }
            D_80182E74 += D_80182E88;
        }
        if (D_80182E9C & 4) {
            D_80182E74 = D_80182E94 + D_80182E92;
        }
    } else {
        cnt = 0;
        for (i = 0; i < D_80182E68; i++) {
            if (e[i].f0 == 0) {
                cnt++;
            }
        }
        if (cnt > 0) {
            gap = (D_80182E92 - w) / 4 / cnt;
            w += gap * cnt;
        } else {
            gap = 0;
        }
        for (i = 0; i < D_80182E68; i++) {
            off = 0;
            if (D_80182E68 >= 2) {
                off = (D_80182E92 - w) * i / (D_80182E68 - 1);
            }
            if (e[i].f0 != 0) {
                if (D_80182EA0 != 0 && func_80065008(e[i].f0, e[i].f8, D_80182E74 + off, D_80182E76, e[i].fC)) {
                    if (e[i].f4 != 0 && !func_80065008(e[i].f4, e[i].f8, D_80182E74 + off, D_80182E76, e[i].fC)) {
                        func_8006421C(ctx, e[i].f4, e[i].f8, D_80182E74 + off, D_80182E76, e[i].fC);
                    }
                    D_80182E74 += (e[i].f0[0] * e[i].f8) >> 16;
                } else {
                    r = func_8006421C(ctx, e[i].f0, e[i].f8, D_80182E74 + off, D_80182E76, e[i].fC);
                    if (e[i].f4 != 0) {
                        func_8006421C(ctx, e[i].f4, e[i].f8, D_80182E74 + off, D_80182E76, e[i].fC);
                    }
                    D_80182E74 += r;
                }
            } else {
                D_80182E74 += 6 + D_80182EA4 / 4 + gap;
            }
            D_80182E74 += D_80182E88;
        }
        D_80182E74 = D_80182E94 + D_80182E92;
    }
    D_80182E68 = 0;
}
