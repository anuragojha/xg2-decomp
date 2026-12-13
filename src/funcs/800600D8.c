extern G *P32 D_80173CC0; extern u8 D_80092BB8[]; extern u16 D_801822D8; extern u32 D_80181E48; extern s32 D_80092B58, D_80173D08, D_80181E4C; extern u32 D_80092CA8; void func_80052C88(); void func_80062878(); void func_80062F4C(); s32 func_800B1558(); void func_80062A6C();
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
void func_800600D8(s32 a0, s32 a1) { { G *g = D_80173CC0++; g->w0 = 0xDE000000; g->w1 = (u32)D_80092BB8; } { G *g = D_80173CC0++; g->w0 = 0xDB0E0000; g->w1 = D_801822D8; } switch (D_80181E48) { case 0: if (a0 == 5 || a0 == 6 || a0 == 3 || (a0 == 4 && D_80092B58 != 0)) { func_80052C88(0, 0, 0); } if (a0 == 4) { func_80062878(D_80092CA8 >= 5); } if (a1 != 0) { func_80062F4C((0 >= MIN(a1 / 256, 255) ? 0 : MIN(a1 / 256, 255)), 0, 0, 0); } break; case 1: case 3: func_80052C88(0, 0, 0); break; case 2: func_80052C88(0, 0, 0); if (func_800B1558(D_80173D08 - D_80181E4C) == 0) { D_80181E48 = 3; } break; } func_80062A6C(); D_80092CA8++; }


