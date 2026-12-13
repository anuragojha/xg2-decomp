extern u8 D_80093EE4[];
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C; u8 pad[0x31C - 0x20]; s32 v[4]; } GG;
extern GG D_801887D0;
void func_80070DC4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) { if (func_8006216C(D_80093EE4) == 0) { D_801887D0.w4 = a2; D_801887D0.w8 = a3; D_801887D0.w1C = a4; func_80070BCC(a0, 7, a1); } }
