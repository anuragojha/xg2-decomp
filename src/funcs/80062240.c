typedef struct { s32 a; s32 b; s32 c; } E;
extern s32 D_80092CBC;
extern E D_80182348[];
s32 func_80062240(void) {
    s32 i = D_80092CBC;
    if (i >= 0) {
        return D_80182348[i].a;
    }
    return 0;
}
