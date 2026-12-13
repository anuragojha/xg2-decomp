extern u32 D_80092CB8;
extern s32 D_80092CBC;
s32 func_80061F38(s32 a0) { s32 i; if (a0 == -4) return 0; if (a0 == -3) { i = D_80092CBC; if (i < 0) return 0; return i; } if (a0 == -2) { return (D_80092CBC < 0) ? D_80092CB8 : D_80092CBC + 1; } if (a0 == -1) return D_80092CB8; return a0; }
