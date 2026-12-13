typedef struct { u8 pad0[0x10]; u16 n; u16 m; u8 pad14[4]; u8 d[1]; } KA;
extern u8 D_8018F378[], D_8018F4A8[], D_8018F5D8[];
void func_800AF62C(s32, u8 *, s32, u8 *, s32);
void func_800AFB94(u8 *, u8 *, s32, u8 *);
void func_800B08A0(u8 *, s32, s32);
s32 func_800B0B24(u8 *p, s32 n, s32 lim, s32 *sum, s32 *last);

void func_800B0B6C(s32 arg0_, KA * P32 a, s32 t, KA * P32 b, s32 t2, u16 fl, s32 arg6) {
    s32 arg0;
    u32 hi;
    s32 lo;
    u8 *idx;
    u8 *ka;
    s32 n;
    s32 m;
    u8 *kb;
    s32 i0, i1;
    u8 *out;
    s32 f;

    u16 bm;
    u8 * p;
    arg0 = arg0_;
    idx = 0;
    ka = a->d;
    n = a->n;
    m = a->m;

    if (t < 0) t = 0;
    if (n << 8 < t) t = n << 8;
    do {
        if (n != m) {
            idx = ka;
            ka += m;
        }
    } while (0);
    if (b != 0) {
        s32 f_b;
        kb = b->d;
        p = kb;  /* the N64 code passes b->d when there is no index table (p was left unset) */
        if (t2 < 0) t2 = 0;
        if (b->n << 8 < t2) t2 = b->n << 8;
        if (idx != 0) {
            bm = b->m;
            p = kb;
            p += bm;
            i1 = func_800B0B24(kb, bm, t2 >> 8, &lo, &hi);
            i0 = func_800B0B24(idx, m, t >> 8, &lo, &hi) + 1;
            lo <<= 8;
            hi <<= 8;
        } else {
            i0 = 2;
            if (i0 >= n) i0 = n - 1;
            i1 = t2 >> 8;
        }
        f_b = (t << 16) / 512;
        do {
            func_800AF62C(arg0, p, i1, D_8018F378, fl);
            func_800AF62C(arg0, ka, i0, D_8018F4A8, fl);
            func_800AFB94(D_8018F378, D_8018F4A8, f_b, D_8018F5D8);
            out = D_8018F5D8;
        } while (0);
    } else if ((t & 0xFF) || idx != 0) {
        if (idx != 0) {
            i1 = func_800B0B24(idx, m, t >> 8, &lo, &hi);
            i0 = i1 + 1;
            lo <<= 8;
            hi <<= 8;
        } else {
            i1 = t >> 8;
            i0 = i1 + 1;
            lo = i1 << 8;
            hi = i0 << 8;
            if (i0 >= n) i0 = 0;
        }
        if (t != lo) {
            func_800AF62C(arg0, ka, i1, D_8018F378, fl);
            func_800AF62C(arg0, ka, i0, D_8018F4A8, fl);
            func_800AFB94(D_8018F378, D_8018F4A8, ((t - lo) << 16) / (hi - lo), D_8018F5D8);
            out = D_8018F5D8;
        } else {
            goto one;
        }
    } else {
one:
        func_800AF62C(arg0, ka, t >> 8, D_8018F378, fl);
        out = D_8018F378;
    }
    func_800B08A0(out, arg0, arg6);
}
