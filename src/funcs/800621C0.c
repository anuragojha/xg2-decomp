typedef struct { s32 a; s32 b; s32 c; } E;
extern u32 D_80092CB8;
extern E D_80182348[];
s32 func_800621C0(s32 a0, s32 * P32 a1) { s32 i = func_80061F38(a0); if (i < 0 && (u32)i >= (u32)D_80092CB8) { return 0; } if (a1 != 0) { *a1 = D_80182348[i].b; } return D_80182348[i].a; }
