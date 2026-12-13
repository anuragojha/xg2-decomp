extern s32 D_80192880;
s32 func_8004D5B4(u8 * P32 a0) { s32 sz; s32 r; func_8004D138(a0, &D_80192880, 16); PC_HOOK(xg2_swap32s(&D_80192880, 1)); sz = D_80192880; r = func_8004D4A8(sz); func_8005BDB4(a0 + 4, r, sz); return r; }
