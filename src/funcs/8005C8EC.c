extern s32 D_80092818, D_8009281C;
#define MIN(x, y) ((x) < (y) ? (x) : (y))
void func_8005C8EC(s32 a, s32 b) { { s32 t; D_80092818 = t = 0x10000; if (MIN(t, a) > 1) { D_80092818 = t / MIN(t, a); } } { s32 t; D_8009281C = t = 0x10000; if (MIN(t, b) > 1) { D_8009281C = t / MIN(t, b); } } }
