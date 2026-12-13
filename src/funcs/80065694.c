void func_80065694(u16 * P32 s, s32 v) {
    u32 n;
    s32 neg;
    u32 i;

    s32 q;
    s32 r;
    n = 0;
    if (v < 0) {
        v = -v;
        neg = 1;
    } else {
        neg = 0;
    }
    do {
        q = v / 10;
        r = q;
        r = v - r * 10;
        v = q;
        s[n++] = r + 48;
    } while (v != 0);
    if (neg) {
        s[n++] = 45;
    }
    s[n] = 0;
    for (i = 0; i < n / 2; i++) {
        r = s[i];
        s[i] = s[n - i - 1];
        s[n - i - 1] = r;
    }
}
