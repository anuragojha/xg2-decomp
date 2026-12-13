s32 func_80070560(u8 * P32 p, u32 n) {
    s32 sum = 31;
    s32 sh = 0;
    s32 r = 0;
    while (n--) {
        sum += (*p++ ^ ((r >> 9) & 0xFF)) << sh;
        r += 5; r *= 13;
        sh++;
        if (sh >= 17) {
            sh = 0;
        }
    }
    return sum;
}
