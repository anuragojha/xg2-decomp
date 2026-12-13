/* on N64 this wrapper's callers use the inner call's result, left in v0; the PC returns it explicitly */
#ifdef TARGET_PC
s32 func_80061CF0(); s32 func_80061F0C(s32 a0, s32 a1, s32 a2) { return func_80061CF0(a0, a1, a2, 0, 0, 1); }
#else
void func_80061F0C(s32 a0, s32 a1, s32 a2) { func_80061CF0(a0, a1, a2, 0, 0, 1); }
#endif
