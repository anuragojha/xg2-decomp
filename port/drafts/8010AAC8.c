extern u16 *P32 D_80181EF8;
extern s32 D_80168FB0;
extern u16 *P32 *P32 D_80168FAC;
extern u16 D_80158AD0[];
u16 func_80065670(u16 *s);
void *P32 func_8004D4A8(s32);
void func_80065618(u16 *dst, u16 *src);

void func_8010AAC8(void) {
    u16 *src;
    u16 *p;
    u16 *q;
    u16 *blank;
    u16 *P32 *l;
    s32 nl, n;
    s32 k;
    s32 j;

    u16 * r;
    src = D_80181EF8;

    D_80181EF8 = func_8004D4A8((func_80065670(src) + 1) * 2);
    func_80065618(D_80181EF8, src);
    nl = 0;
    D_80168FB0 = 0;
    for (j = 0; D_80181EF8[j] != 0; j++) {
        if (D_80181EF8[j] == 10) {
            if (D_80181EF8[j + 1] == 10 || D_80181EF8[j + 1] == 0) {
                if (nl >= 2) {
                    D_80168FB0 += 4;
                } else {
                    D_80168FB0 += 2;
                }
                j++;
                nl = 0;
            } else {
                nl++;
            }
        }
    }
    l = D_80168FAC = func_8004D4A8(D_80168FB0 * 4);
    nl = 0;
    q = 0;
    k = 0;
    src = D_80181EF8;
    if (D_80168FB0 > 0) {
        blank = D_80158AD0;
        n = D_80168FB0;
        p = D_80181EF8;
        do {
                if (*p == 10) {
                    r = p + 1;
                    if (*r == 10 || *r == 0) {
                        *p = 0;
                        q[-1] = 0;
                        if (nl >= 2) {
                            l[k++] = src;
                            l[k++] = blank;
                            l[k++] = blank;
                            l[k++] = q;
                        } else {
                            l[k++] = src;
                            l[k++] = q;
                        }
                        p++;
                        nl = 0;
                        src = p + 1;
                    } else {
                        nl++;
                        q = r;
                    }
                }
            p++;
        } while (k < n);
    }
    for (k = 0; k < D_80168FB0; k++) {
        for (j = 0; D_80168FAC[k][j] != 0; j++) {
            if (D_80168FAC[k][j] == 43) {
                D_80168FAC[k][j] = 32;
            }
        }
    }
}
