/* CC_FLAGS: -fforce-addr */
typedef struct { s16 a; u16 b; } SP;
extern s32 D_80182EA4; extern SP D_80182E88;
u8 *P32 func_80063F7C(u16, s32 *, s32);

/* callers declare it s32: on PC return it widened (MSVC leaves the upper half of a narrow return undefined) */
#ifdef TARGET_PC
s32
#else
u16
#endif
func_80065560(u16 * P32 s) {
    u16 w = 0;
    s32 k;
    while (*s != 0) {
        u8 *g = func_80063F7C(*s, &k, 0);
        if (g != 0) w += (u32)(*g * k) >> 16; else w += D_80182EA4 / 4 + 6;
        s++;
        if (*s == 0) {
            return w;
        }
        w += D_80182E88.b;
    }
    return w;
}
