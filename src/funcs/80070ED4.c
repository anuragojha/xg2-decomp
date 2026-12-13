typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C; u8 pad[0x31C - 0x20]; s32 v[4]; } GG;
extern GG D_801887D0;
s32 func_80070ED4(void) { s32 i; for (i = 0; i < 4; i++) { if (D_801887D0.v[i] == 2 || D_801887D0.v[i] == 4) return i; } return -1; }
