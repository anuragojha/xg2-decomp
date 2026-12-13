/* on N64 this wrapper's callers use the inner call's result, left in v0; the PC returns it explicitly */
#ifdef TARGET_PC
s32 func_8004EE5C(f32 x, f32 y, f32 z); s32 func_8004EF5C(f32 x, f32 y, f32 z) { return func_8004EE5C(x, y, z); }
#else
void func_8004EE5C(f32 x, f32 y, f32 z); void func_8004EF5C(f32 x, f32 y, f32 z) { func_8004EE5C(x, y, z); }
#endif
