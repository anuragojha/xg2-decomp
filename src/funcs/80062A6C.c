typedef struct { s32 a; s32 b; s32 c; } E;
extern u32 D_80092CB8;
extern E D_80182348[];
void func_80062A6C(void) { u32 i; for (i = 0; i < (u32)D_80092CB8; i++) { if (D_80182348[i].b & 4) { if (D_80182348[i].c <= 0) { D_80182348[i].b |= 8; } else { D_80182348[i].c--; } } } }
