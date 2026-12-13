extern s32 D_80173C28, D_80092B88, D_8018D820;
extern s32 D_8018D7E0[];
void func_800A9EE8(s32, s32, s32, s32, s32);
void func_800AA3C8(s32, s32, s32, s32, f32, s32, s32, s32, s32, s32);

void func_800AAEFC(s32 idx, s32 alpha, s32 a2, s32 a3, f32 f, s32 b, s32 c, s32 d, s32 e, s32 g) {
    if (alpha < 0) {
        alpha = 255;
    }
    if (idx < 0) {
        idx = 0;
    }
    if (D_80173C28 >= 3 || alpha <= 0 || D_8018D7E0[idx] == 0 || (D_80092B88 & 4)) {
        func_800A9EE8(a2, b, c, d, g);
        D_8018D820 = 0;
    } else {
        func_800AA3C8(D_8018D7E0[idx], alpha, a2, a3, f, b, c, d, e, g);
        D_8018D820 = 1;
    }
}