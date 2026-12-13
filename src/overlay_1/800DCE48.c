void func_800DCE48(u8 *P32 * P32 p, s32 * P32 n, f32 v) { u8 *q = *p; u8 *b; if (q != 0) { b = (u8 *)&v; *q++ = b[0]; *q++ = b[1]; *q++ = b[2]; *q++ = b[3]; } *p = q; *n += 4; }
