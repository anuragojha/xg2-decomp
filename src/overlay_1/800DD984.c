/* on N64 this wrapper's callers use the inner call's result, left in v0; the PC returns it explicitly */
#ifdef TARGET_PC
s32 func_800DD418(); s32 func_800DD984(void) { return func_800DD418(0); }
#else
void func_800DD418(); void func_800DD984(void) { func_800DD418(0); }
#endif
