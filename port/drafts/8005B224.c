/* CC_FLAGS: -fforce-addr */
typedef struct { s32 x0, x4, x8; u32 xC, x10; s32 x14; } T;
extern u16 D_8017CE08[];
extern u16 D_8017DA58[];
extern s16 D_8017D2F8[];
extern T *P32 D_8017DF44;
extern s16 D_8017DF3E;
extern u8 D_8017DF40;
extern u32 D_8017DF48;
extern s32 D_8017DF4C;
extern u8 D_80190000[];
extern u8 D_800925D0[];
extern u8 D_800926D0[];
void func_8005AA64(s32 *a0, s32 a1, s32 a2);
void func_8005AA98(T *t);
void func_8005AB28(void);
void func_8005AEB4(void);
void func_8005AFC4(void);

void func_8005B224(s32 src, u8 * P32 out, u32 size) {
    s16 *gp188;
    u8 buf[4160];
    T st;
    s16 i;
    u32 r;
    u32 count;

    s16 p;
    s16 f;
    s16 l;
    u16 b8;
    u16 hi;
    u16 n;
    u16 pos;
    u8 x;
    /* PC: loading an overlay's code block resets its data instead (the code is built into the exe); other
       streams are unpacked by the port's verified LZHUF decoder (this draft misdecodes when built for PC) */
    PC_HOOK(if (xg2_overlay_load(out, size) || xg2_unlzhuf(src, out, size)) return;)
    D_8017DF44 = &st;
    func_8005AA64(&st, src, -1);
    func_8005AEB4();
    D_8017DF3E = 0;
    D_8017DF40 = 0;
    D_8017DF4C = 0;
    for (i = 0; i < 4036; i++) {
        buf[i] = 0;
    }
    r = 4036;
    count = 0;
    while (count < size) {
        u32 c;
        s16 ch;
        s16 j, k;

        c = D_8017DA58[626];
        while (c < 627) {
            if (D_8017DF4C == 0) {
                T *s = D_8017DF44;
                u32 v;
                if (s->xC >= s->x10) {
                    func_8005AA98(s);
                }
                D_8017DF4C = 32;
                v = *(u32 *)&D_80190000[(s->x8 << 10) + s->xC];
                s->xC += 4;
                D_8017DF48 = v;
            }
            c = D_8017DA58[(u16)(c + (D_8017DF48 >> 31))];
            D_8017DF48 <<= 1;
            D_8017DF4C--;
        }
        ch = c - 627;
        {
            if (D_8017CE08[626] == 0x8000) {
                func_8005AFC4();
            }
            p = D_8017D2F8[ch + 627];
            do {
                f = ++D_8017CE08[(s16)p];
                if (f > D_8017CE08[(s16)(p + 1)]) {
                    l = p + 2;
                    while (f > D_8017CE08[l]) {
                        l++;
                    }
                    do {
                        l--;
                    } while (0);
                    {
                        s16 a, b;
                        D_8017CE08[(s16)p] = D_8017CE08[l];
                        a = D_8017DA58[(s16)p];
                        D_8017CE08[l] = f;
                        D_8017D2F8[a] = l;
                        if (a < 627) {
                            gp188 = D_8017D2F8;
                            gp188[a + 1] = l;
                        }
                        b = D_8017DA58[l];
                        D_8017DA58[l] = a;
                        D_8017D2F8[b] = p;
                        if (b < 627) {
                            D_8017D2F8[b + 1] = p;
                        }
                        D_8017DA58[(s16)p] = b;
                    }
                    p = l;
                }
            } while ((p = D_8017D2F8[(s16)p]) != 0);
        }
        if (ch < 256) {
            *out++ = ch;
            buf[r] = ch;
            r = (r + 1) & 0xFFF;
            count++;
        } else {

            b8 = D_8017DF48 >> 24;
            if (D_8017DF4C < 8) {
                s32 sh = 8 - D_8017DF4C;
                T *s = D_8017DF44;
                u32 v, w;
                u32 m = ~((u32)-1 >> sh);
                if (s->xC >= s->x10) {
                    func_8005AA98(s);
                }
                w = *(u32 *)&D_80190000[(s->x8 << 10) + s->xC];
                s->xC += 4;
                D_8017DF4C = 32 - sh;
                b8 |= (w & m) >> D_8017DF4C;
                D_8017DF48 = w << sh;
            } else {
                D_8017DF4C -= 8;
                D_8017DF48 <<= 8;
            }
            hi = D_800925D0[b8] << 6;
            n = D_800926D0[b8] - 2;
            while (n--) {
                if (D_8017DF4C == 0) {
                    T *s = D_8017DF44;
                    u32 v;
                    if (s->xC >= s->x10) {
                        func_8005AA98(s);
                    }
                    D_8017DF4C = 32;
                    v = *(u32 *)&D_80190000[(s->x8 << 10) + s->xC];
                    s->xC += 4;
                    D_8017DF48 = v;
                }
                b8 = (b8 << 1) | (D_8017DF48 >> 31);
                D_8017DF48 <<= 1;
                D_8017DF4C--;
            }
            {
                pos = (~(hi | (b8 & 0x3F)) + r) & 0xFFF;
                j = ch - 253;
                for (k = 0; k < j && count < size; k++) {
                    x = buf[(pos + k) & 0xFFF];
                    *out++ = x;
                    do {
                        buf[r] = x;
                    } while (0);
                    r = (r + 1) & 0xFFF;
                    count++;
                }
            }
        }
    }
    func_8005AB28();
}
