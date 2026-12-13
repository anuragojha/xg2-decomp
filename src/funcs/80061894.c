extern u16 D_80092B78;
s32 func_80061894(s32 a0) { s32 v; if (a0 == 17) { a0 = 34; } else if (a0 == 30) { a0 = 35; } if (N64_IS_PTR(a0)) { return a0; } if (D_80092B78 == 0) { return 0; } v = func_800639B0(D_80092B78); return v + ((s32 *)PC_ADDR(v))[a0]; }
