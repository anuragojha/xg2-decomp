typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} R;
extern s32 D_800E4110;
extern s32 D_800E4114;
extern s32 D_800E6DE4;
extern u16 D_800E410C;
R *P32 func_800639B0(u16);
void func_800D7C0C(R *, s32);
void func_800D8100(s32, s32);

void func_800D7C84(void) {
    R *base = func_800639B0(D_800E410C);
    s32 i;
    s32 j;

    if (D_800E4110 != 0) {
        func_800D8100(D_800E4110, D_800E4114);
        D_800E4110 = 0;
        D_800E4114 = 0;
    }
    for (i = 0; i < D_800E6DE4; i++) {
        if (base[i].fC >= 0) {
            if (base[i].f8 >= 2 || base[i].f10 > 0) {
                base[i].f14--;
            }
            if (base[i].f1C != 0) {
                base[i].f18 = (base[i].f18 >= 16) ? base[i].f18 - 16 : 0;
                if (base[i].f18 <= 0) {
                    D_800E6DE4--;
                    for (j = i; j < D_800E6DE4; j++) {
                        base[j] = base[j + 1];
                    }
                    i--;
                }
            } else if (i != D_800E6DE4 - 1) {
                base[i].f18 = (base[i].f18 >= 16) ? base[i].f18 - 16 : 0;
                if (base[i].f18 <= 0) {
                    base[i].fC = -1;
                }
            } else if (base[i].f14 / 2 <= -base[i].f10) {
                base[i].f18 = (base[i].f18 >= 16) ? base[i].f18 - 16 : 0;
                if (base[i].f18 <= 0) {
                    func_800D7C0C(&base[i], base[i].fC + 1);
                }
            } else {
                base[i].f18 = (255 - base[i].f18 >= 12) ? base[i].f18 + 12 : 255;
            }
        } else if (i == D_800E6DE4 - 1) {
            func_800D7C0C(&base[i], 0);
        }
    }
}
