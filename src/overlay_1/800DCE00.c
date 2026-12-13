void func_800DCE00(u8 *P32 * P32 p, s32 * P32 n, u32 v) { u8 *q = *p; if (q != 0) { *q++ = v >> 24; *q++ = v >> 16; *q++ = v >> 8; *q++ = v; } *p = q; *n += 4; }
