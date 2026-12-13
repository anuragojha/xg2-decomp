typedef struct { s32 x0, x4, x8; u32 xC, x10; s32 x14; } T;
extern u16 D_8017CE08[];
extern u16 D_8017DA58[];
extern s16 D_8017D2F8[];
extern T *P32 D_8017DF44;
extern u32 D_8017DF48;
extern s32 D_8017DF4C;
extern s16 D_8017DF50;
extern s16 D_8017DF52;
extern s16 D_8017DF54;
extern s16 D_8017DF56;
extern u8 D_8017DF58[];
extern u8 D_80190000[];
extern u8 D_800925D0[];
extern u8 D_800926D0[];
void func_8005AA98(T *t);
void func_8005AFC4(void);


/* callers declare it s32: on PC return it widened (MSVC leaves the upper half of a narrow return undefined) */
#ifdef TARGET_PC
s32
#else
s16
#endif
func_8005B864(void) {
    u32 *gp188;
    s16 res;

    u32 c;
    u16 ch;
    s16 p;
    s16 f;
    s16 l;
    u16 b8;
    u16 hi;
    u8 n;
    PC_HOOK({ extern int xg2_lzhuf_stream_active(void); if (xg2_lzhuf_stream_active()) return (s16)xg2_lzhuf_stream_byte(); })
    res = 0;

    if (D_8017DF54 == D_8017DF52) {
        c = D_8017DA58[626];
        while (c < 627) {
            if (D_8017DF4C == 0) {
                T *s = D_8017DF44;
                u32 v;
                if (s->xC >= s->x10) {
                    func_8005AA98(s);
                }
                v = *(u32 *)&D_80190000[(s->x8 << 10) + s->xC];
                s->xC += 4;
                D_8017DF4C = 32;
                D_8017DF48 = v;
            }
            c += D_8017DF48 >> 31;
            c = D_8017DA58[(u16)c];
            D_8017DF48 <<= 1;
            D_8017DF4C--;
        }
        {
            if (D_8017CE08[626] == 0x8000) {
                func_8005AFC4();
            }
            p = D_8017D2F8[(s16)(c - 627) + 627];
            do {
                f = ++D_8017CE08[(s16)p];
                if (f > D_8017CE08[(s16)(p + 1)]) {
                    l = p + 2;
                    while (f > D_8017CE08[l]) {
                        l++;
                    }
                    l--;
                    {
                        s16 a, b;
                        D_8017CE08[(s16)p] = D_8017CE08[l];
                        D_8017CE08[l] = f;
                        a = D_8017DA58[(s16)p];
                        D_8017D2F8[a] = l;
                        if (a < 627) {
                            D_8017D2F8[a + 1] = l;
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
        res = (c - 627);
        if (res < 256) {
            D_8017DF58[D_8017DF56++] = res;
            D_8017DF56 &= 0xFFF;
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
                D_8017DF48 = w << sh;
                s->xC += 4;
                D_8017DF4C = 32 - sh;
                b8 |= (w & m) >> D_8017DF4C;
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
                    gp188 = &D_8017DF48;
                    if (s->xC >= s->x10) {
                        func_8005AA98(s);
                    }
                    v = *(u32 *)&D_80190000[(s->x8 << 10) + s->xC];
                    s->xC += 4;
                    D_8017DF4C = 32;
                    (*gp188) = v;
                }
                b8 = (b8 << 1) | (D_8017DF48 >> 31);
                D_8017DF48 <<= 1;
                D_8017DF4C--;
            }
            do {
                D_8017DF52 = res - 253;
                D_8017DF54 = 0;
            } while (0);
            D_8017DF50 = (~(hi | (b8 & 0x3F)) + D_8017DF56) & 0xFFF;
        }
    }
    if (D_8017DF54 < D_8017DF52) {
        res = D_8017DF58[(D_8017DF50 + D_8017DF54) & 0xFFF];
        D_8017DF58[D_8017DF56++] = res;
        D_8017DF56 &= 0xFFF;
        D_8017DF54++;
    }
    return res;
}