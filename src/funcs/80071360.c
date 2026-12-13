typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C; u8 pad[0x31C - 0x20]; s32 v[4]; } GG;
extern GG D_801887D0;
void func_80071360(s32 n) { s32 i; s32 *g; for (i = 0; i < n; i++) { if (D_801887D0.v[i] == 2 || D_801887D0.v[i] == 4) { return; } } g = (s32 *)&D_801887D0; if (g[92] != 0) { func_80070F50(81, n, 0, 0, 0, 0, 0); g[92] = 0; } else { func_80070F50(65, n, 0, 0, 0, 0, 0); } }
