extern u8 D_80093EE4[];
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C; u8 pad[0x31C - 0x20]; s32 v[4]; } GG;
extern GG D_801887D0;
void func_80070E40(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) { if (func_8006216C(D_80093EE4) == 0) { D_801887D0.w4 = a2; D_801887D0.w8 = a3; D_801887D0.wC = a4; D_801887D0.w10 = a5; D_801887D0.w14 = a6; D_801887D0.w1C = 0; ((s32 *)&D_801887D0)[8] = 0; func_80070BCC(a0, 10, a1); } }
