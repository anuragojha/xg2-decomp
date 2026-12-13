typedef struct { u8 a, b, w, c; } CH;
extern CH D_801588C0[];
extern CH D_80158890[];
extern CH D_80158860[];
void func_801029D4(s32, s32, CH *);

s32 func_801042FC(s32 c, s32 x, s32 y, s32 font) {
    CH *p;
    s32 w;

    if (font == 1) goto a;
    if (font == 0) goto b;
    goto d;
a:
        { CH *t = D_801588C0; p = &t[c]; }
        w = p->w;
    goto e;
b:
        { CH *t = D_80158890; p = &t[c]; w = t->w; }
    goto e;
d:
        { CH *t = D_80158860; p = &t[c]; w = t->w; }
e:
    func_801029D4(x + (w - p->w) / 2, y, p);
    return p->w;
}