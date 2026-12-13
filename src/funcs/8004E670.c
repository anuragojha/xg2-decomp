typedef struct { s32 a; s32 b; s32 c; s32 d; } E16;
extern E16 D_8004B8B0[];
s32 *P32 func_8004D7A0();
void func_8004E670(s32 i, u8 * P32 a1, u8 * P32 a2) { E16 *t = D_8004B8B0; s32 v = *(s32 *)func_8004D7A0(t + i); *(s32 *)(a2 + 108) = v; *(s32 *)(a1 + 12) = *(s32 *)PC_ADDR((v + 48)); *(s32 *)(a1 + 1612) = 1; }
