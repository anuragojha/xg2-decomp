typedef struct { u8 pad0[4]; s32 f4; } MI;
extern s32 D_800E6E38, D_800E6E34, D_80092CC4, D_80184580;
void func_800C1408(s32, s32, void *, MI *, void *, s32);
void func_800DFDB0();

void func_800DFEFC(MI * P32 a, s32 b, s32 c, s32 d) {
    s32 n;

    D_800E6E38 = b;
    D_800E6E34 = D_80092CC4;
    D_80092CC4 = a->f4;
    if (d != 0) {
        if (D_80184580 == 2) {
            func_800C1408(205, 8, (u8 *)a + 21, a, func_800DFDB0, c);
        } else {
            func_800C1408(204, 8, (u8 *)a + 21, a, func_800DFDB0, c);
        }
    } else {
        func_800C1408(206, 8, (u8 *)a + 21, a, func_800DFDB0, c);
    }
}