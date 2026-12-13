#ifdef TARGET_PC64
void func_800C5700(s32 *, f32 *, f32, s32); /* (64-bit: a prototype, so the float travels as a float: PC_ARG_AS) */
#else
void func_800C5700();
#endif
void func_800C5834(u8 * P32 a0) { func_800C5700(a0 + 20, a0 + 8, PC_ARG_AS(s32, f32, *(s32 *)(a0 + 24)), 0); }
