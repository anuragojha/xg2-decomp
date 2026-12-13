typedef struct {
    u8 pad0[0x2D8];
    s32 f2D8;
    u8 pad2DC[0x154];
    s32 f430;
    u8 pad434[0xC];
    s32 f440, f444;
    u8 pad448[0x140];
    s32 f588;
    u8 pad58C[0xDC];
}
PR;
extern PR D_80170880[];
extern s32 D_80091968;
extern s32 D_80173CC8[];
void func_800EFF00(void) {
    s32 a[22], ia[22], b[22];
    s32 i, j, t;
    PR *p;
    for (i = 0; i < D_80091968; i++) {
        a[i] = D_80170880[i].f430;
        ia[i] = i;
        b[i] = (u16)D_80170880[i].f430;
        D_80173CC8[i] = i;
        if (D_80170880[i].f588 == 5) {
            a[i] = 0;
            b[i] = 0;
        }
    }
    for (i = 0; i < D_80091968 - 1; i++) {
        for (j = 0; j < D_80091968 - 1 - i; j++) {
            if (a[j] < a[j + 1]) {
                t = a[j + 1];
                a[j + 1] = a[j];
                a[j] = t;
                t = ia[j + 1];
                ia[j + 1] = ia[j];
                ia[j] = t;
            }
            if (b[j] > b[j + 1]) {
                t = b[j + 1];
                b[j + 1] = b[j];
                b[j] = t;
                t = D_80173CC8[j + 1];
                D_80173CC8[j + 1] = D_80173CC8[j];
                D_80173CC8[j] = t;
            }
        }
    }
    for (i = 0; i < D_80091968; i++) {
        p = &D_80170880[ia[i]];
        if (i + 1 < p->f440) p->f2D8++;
        t = i + 1;
        p->f440 = t;
        D_80170880[D_80173CC8[i]].f444 = i;
    }
}
