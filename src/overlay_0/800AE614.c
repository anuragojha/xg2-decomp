typedef struct { s32 off; s32 b, c; } E12; extern E12 *P32 D_8018F270;
/* callers declare it s32: on PC return it widened (MSVC leaves the upper half of a u16 return undefined) */
#ifdef TARGET_PC
s32
#else
u16
#endif
func_800AE614(s32 a) { u8 *p = (u8 *)PC_ADDR(a); if (a >= 0) { p = (u8 *)D_8018F270 + D_8018F270[a].off; } return *(u16 *)(p + 16); }
