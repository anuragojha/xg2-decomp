/* on N64 this wrapper's callers use the inner call's result, left in v0; the PC returns it explicitly */
#ifdef TARGET_PC
s32 func_8005D9BC(f32, f32, PC_DECL_AS(s32, f32), PC_DECL_AS(s32, f32), f32, f32, s32, s32, s32, s32, s32); s32 func_8005DFAC(u8 * P32 a0, s32 a1, s32 a2, s32 a3, s32 a4) { return func_8005D9BC(*(f32 *)a0, *(f32 *)(a0 + 4), PC_ARG_AS(s32, f32, *(s32 *)(a0 + 8)), PC_ARG_AS(s32, f32, *(s32 *)(a0 + 920)), *(f32 *)(a0 + 924), *(f32 *)(a0 + 928), a1, a2, a3, a4, *(s32 *)(a0 + 1384)); }
#else
void func_8005D9BC(f32, f32, PC_DECL_AS(s32, f32), PC_DECL_AS(s32, f32), f32, f32, s32, s32, s32, s32, s32); void func_8005DFAC(u8 * P32 a0, s32 a1, s32 a2, s32 a3, s32 a4) { func_8005D9BC(*(f32 *)a0, *(f32 *)(a0 + 4), PC_ARG_AS(s32, f32, *(s32 *)(a0 + 8)), PC_ARG_AS(s32, f32, *(s32 *)(a0 + 920)), *(f32 *)(a0 + 924), *(f32 *)(a0 + 928), a1, a2, a3, a4, *(s32 *)(a0 + 1384)); }
#endif
