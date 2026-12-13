typedef struct { u32 w0, w1; } Gfx;
typedef struct { s16 ob[3]; u16 flag; s16 tc[2]; u8 cn[4]; } Vtx;
void func_8005B7D8(s32 a0);
s32 func_8005B864(void);
void func_8005AB28(void);
u16 func_80063730(s32);
Gfx *P32 func_800639B0(u16);

#define TRI(v) (((((v) >> 9) & 0x3E) << 16) | (((v) << 4) & 0x3E00) | (((v) & 0x1F) << 1))

s32 func_800DA8E8(s32 a0, Gfx * P32 buf) {
    s32 done = 0;
    s32 have;
    s32 nt, nv, size;
    s32 prev;
    s32 c, b, t;
    s32 n, i;
    Gfx *g;
    Vtx *v;

    func_8005B7D8(a0);
    have = done;
    nv = func_8005B864() << 8;
    nv |= func_8005B864();
    nt = func_8005B864() << 8;
    prev = done;
    nt |= func_8005B864();
    if (buf == 0) {
        size = func_80063730(nv * 8 + nt * 16);
        buf = func_800639B0(size);
    } else {
        size = 0;
    }
    g = buf;
    v = (Vtx *)((u8 *)g + nv * 8);
    while (!done) {
        c = func_8005B864();
        b = c;
        t = c;
        if (!(c & 0x80)) {
            c <<= 8;
            c |= func_8005B864();
        }
        if (have) {
            if (b & 0x80) {
                Gfx *_g = g++;
                _g->w0 = TRI(prev) | 0x05000000;
                _g->w1 = 0;
            } else {
                Gfx *_g = g++;
                _g->w0 = TRI(prev) | 0x06000000;
                _g->w1 = TRI(c);
            }
        }
        if (t & 0x80) {
            if (t & 0x40) {
                if (!(t & 0x3F)) {
                    done = 1;
                }
            } else if (!(t & 0x20)) {
                n = (t & 0x1F) + 1;
                {
                    Gfx *_g = g++;
                    _g->w0 = 0x01000000 | (n << 12) | (n << 1);
                    _g->w1 = (u32)v;
                }
                while (n-- > 0) {
                    v->ob[0] = func_8005B864() << 8;
                    v->ob[0] |= func_8005B864();
                    v->ob[1] = func_8005B864() << 8;
                    v->ob[1] |= func_8005B864();
                    v->ob[2] = func_8005B864() << 8;
                    v->ob[2] |= func_8005B864();
                    v->tc[0] = 0;
                    v->tc[1] = 0;
                    v->cn[0] = func_8005B864();
                    v->cn[1] = func_8005B864();
                    v->cn[2] = func_8005B864();
                    v->cn[3] = 0;
                    v++;
                }
            }
            have = 0;
        } else if (have) {
            have = 0;
        } else {
            have = 1;
            prev = c;
        }
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    func_8005AB28();
    if (size != 0) {
        return size;
    }
    return nv * 8 + nt * 16;
}
