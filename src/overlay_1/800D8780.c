typedef struct E52 { void (*P32 fn)(struct E52 *, s32, s32, s32, s32); u8 pad[48]; } E52; void func_800D8780(E52 * P32 e) { s32 i; for (i = 0; e[i].fn != 0; i++) PC_FN(e[i].fn)(e, i, 1, 0, 0); }
