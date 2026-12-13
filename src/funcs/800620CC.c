typedef struct { s32 a; s32 b; s32 c; } E;
extern u32 D_80092CB8;
extern E D_80182348[];
void func_800620CC(s32 a0) { u32 i; for (i = 0; i < D_80092CB8; i++) { if (D_80182348[i].a == a0) { D_80182348[i].c = 3; D_80182348[i].b |= 4; } } }
