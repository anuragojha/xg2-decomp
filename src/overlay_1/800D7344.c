s32 func_800D7300(void); s32 func_800D7344(void) { s32 n = 0; u16 c = func_800D7300(); while (c != 0 && c != 13 && c != 10) { c = func_800D7300(); n++; } return n; }
