typedef struct { s32 a; s32 b; s32 c; } E;
extern u32 D_80092CB8;
extern E D_80182348[];
extern s32 D_80092CC0;
s32 func_80062278(void) { s32 i = D_80092CC0; if (i >= 0 && (u32)i < (u32)D_80092CB8) { return D_80182348[i].a; } return 0; }
