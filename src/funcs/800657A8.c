extern u8 D_80093110[];
void func_800657A8(u16 * P32 s, u32 v) {
    u32 n = 0;
    u32 i;
    u16 *p; u8 *h;
    *s++ = 36;
    h = D_80093110;
    p = s;
    do {
        n++;
        *p++ = *(u8 *)((v & 0xF) + (s32)h);
        v >>= 4;
    } while (v != 0);
    s[n] = 0;
    for (i = 0; i < n / 2; i++) {
        u16 t = s[i];
        s[i] = s[n - i - 1];
        s[n - i - 1] = t;
    }
}
