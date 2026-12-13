typedef struct { s32 a; s32 b; s32 c; s32 d; } E16;
extern E16 D_8004B7B0[];
s32 *P32 func_8004D7A0();
void func_8004E76C(s32 i, s32 * P32 dst) { E16 *t = D_8004B7B0; dst[3] = *func_8004D7A0(t + i); }
