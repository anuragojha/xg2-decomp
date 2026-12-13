typedef struct { s32 f0; u8 pad[34]; u16 h26; u8 pad2[12]; } E52; s32 func_800D85E8(E52 * P32 e) { s32 i = 0; while (e->f0 != 0) { if (e->h26 & 1) { return i; } e++; i++; } return -1; }
