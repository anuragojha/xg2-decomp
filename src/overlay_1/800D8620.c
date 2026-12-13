typedef struct { s32 f0; u8 pad[34]; u16 h38; u8 pad2[12]; } E52; void func_800D8620(E52 * P32 e, s32 i) { s32 j; for (j = 0; e[j].f0 != 0; j++) e[j].h38 &= ~1; if (i >= 0) e[i].h38 |= 1; }
