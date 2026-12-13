#define MIN(a, b) ((a) < (b) ? (a) : (b))
typedef struct { s32 f0, f4, f8, fC; } SC;
void func_8009E098(s32, SC *);
void func_8009E3E4(SC *, f32);

void func_8009E318(SC * P32 a, s32 n, s32 mode) {
    s32 i;

    if (mode != 0) {
        func_8009E098(a->f0, a);
        for (i = 0; i < n; i++) {
            func_8009E3E4(a, 1.0f);
        }
        return;
    }
    { s32 *p = &a->f4; *p = MIN((u32)(a->fC - 1), (u32)n) == 0 ? -1 : MIN((u32)(a->fC - 1), (u32)n) - 1; }
    a->f8 = 0;
    func_8009E3E4(a, 1.0f);
}