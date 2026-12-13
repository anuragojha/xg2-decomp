s32 func_801042FC(s32, s32, s32, s32);

void func_801043B4(s32 n, s32 x, s32 y, s32 font) {
    s32 h, t, o, sp, cx;

    if (n >= 1000) {
        n = 999;
    }
    h = n / 100;
    t = n % 100 / 10;
    o = n % 10;
    sp = 8;
    if (font == 2) {
        sp = 15;
    }
    cx = x;
    if (n >= 100) {
        func_801042FC(h, cx, y, font);
    }
    cx += sp;
    if (n >= 10) {
        func_801042FC(t, cx, y, font);
    }
    cx += sp;
    func_801042FC(o, cx, y, font);
}