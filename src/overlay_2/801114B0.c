typedef struct { u8 pad[844]; s32 f34C; } PL;
#ifdef TARGET_PC
s32 xg2_test_weapon(s32);
#endif

void func_801114B0(PL * P32 p, s32 v) {
#ifdef TARGET_PC
    v = xg2_test_weapon(v); /* tests: XG2_FORCE_WEAPON=N gives every bike weapon N (port/src/testmode.cpp) */
#endif
    p->f34C = v;
}
