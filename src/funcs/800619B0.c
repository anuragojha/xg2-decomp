void func_800619B0(u8 * P32 d, u8 * P32 s, u32 n) {
    if (s >= d || d >= s + n) {
        if (((u32)d & 3) == 0 && ((u32)s & 3) == 0) {
            while (n >= 4) {
                *(u32 *)d = *(u32 *)s;
                s += 4;
                n -= 4;
                d += 4;
            }
            while (n-- > 0) {
                *d++ = *s++;
            }
        } else {
            while (n-- > 0) {
                *d++ = *s++;
            }
        }
    } else {
        d += n - 1;
        s += n - 1;
        while (n-- > 0) {
            *d-- = *s--;
        }
    }
}
