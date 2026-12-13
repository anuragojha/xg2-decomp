typedef struct { s32 a; s32 b; s32 c; } E;
extern u32 D_80092CB8;
extern E D_80182348[];
s32 func_8006216C(s32 key) {
    u32 i;
    for (i = 0; i < D_80092CB8; i++) {
        if (D_80182348[i].a == key) {
            return 1;
        }
    }
    return 0;
}
