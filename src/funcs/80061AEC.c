s32 func_80061AEC(u8 * P32 a, u8 * P32 b, s32 n) { while (n--) { if (*a < *b) return -1; if (*b < *a) return 1; a++; b++; } return 0; }
