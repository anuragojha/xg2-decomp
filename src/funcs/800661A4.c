typedef struct { s32 a, b, c, d; } LN;
extern u16 D_80182E68;
extern s16 D_80182E76, D_80182E92;
extern u16 D_80182E74, D_80182E94;
extern u8 D_80182E9C;
extern s32 D_80182E8C;
s32 func_80065B44(LN *, s32, s16);
void func_80065BDC(s32, LN *, s32);

void func_800661A4(s32 a0, LN * P32 ln) {
    s32 i;
    s32 n;

    if (!(D_80182E9C & 1)) {
        return;
    }
    while (func_80065B44(ln, 0, D_80182E68) > D_80182E92) {
        for (i = D_80182E68 - 1; i >= 0; i--) {
            if (ln[i].a == 0) {
                break;
            }
        }
        if (i >= 0) {
            if (func_80065B44(ln, 0, i) < D_80182E92 / 2) {
                for (i = D_80182E68 - 1; i > 0; i--) {
                    if (!(func_80065B44(ln, 0, i) > D_80182E92)) {
                        break;
                    }
                }
            } else {
                n = D_80182E68;
                D_80182E68 = i;
                i++;
                goto done;
            }
        } else {
            for (i = D_80182E68 - 1; i > 0; i--) {
                if (!(func_80065B44(ln, 0, i) > D_80182E92)) {
                    break;
                }
            }
        }
        n = D_80182E68;
        D_80182E68 = i;
    done:
        func_80065BDC(a0, ln, 1);
        D_80182E74 = D_80182E94;
        if (D_80182E76 + D_80182E8C >= 256) {
            D_80182E76 = 255;
        } else {
            D_80182E76 = D_80182E76 + D_80182E8C;
        }
        for (; i < n; i++) {
            ln[D_80182E68++] = ln[i];
        }
    }
}