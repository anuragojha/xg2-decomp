s32 func_800DCEDC(u8 *P32 * P32 p, s32 * P32 n) { s32 hi, lo; u8 *q; if (*n >= 2) { q = *p; hi = *q++; lo = *q++; *p = q; *n -= 2; return (s16)((hi << 8) | lo); } return 0; }
