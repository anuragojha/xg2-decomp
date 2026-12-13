void func_80065618(u16 * P32 dst, u16 * P32 src) {
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
}
