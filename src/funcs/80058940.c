extern volatile u16 D_80091F7C, D_80091F7E;
/* callers declare it s32: on PC return it widened (MSVC leaves the upper half of a narrow return undefined) */
#ifdef TARGET_PC
s32
#else
s16
#endif
func_80058940(s16 n) { u16 c, e, t, u, v, s, d; c = D_80091F7C; d = D_80091F7E; c = (c ^ d) + 7; e = d; s = c >> 15; t = c << 1; u = t | s; e = (e - 21319) ^ 0x7C9F; v = e >> 1; D_80091F7E = e; D_80091F7E = v; D_80091F7C = c; D_80091F7C = t; D_80091F7C = u; D_80091F7E = v | (e << 15); return (u & 0x7FFF) % n; }

