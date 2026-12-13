void func_800DCDD0(u8 *P32 * P32 p, s32 * P32 n, u16 c) { u8 *q = *p; if (q != 0) { *q++ = c >> 8; *q++ = c; *p = q; } *n += 2; }
