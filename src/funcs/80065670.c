
/* callers declare it s32: on PC return it widened (MSVC leaves the upper half of a narrow return undefined) */
#ifdef TARGET_PC
s32
#else
u16
#endif
func_80065670(u16 * P32 s) { u16 n = 0; while (*s) { s++; n++; } return n; }
