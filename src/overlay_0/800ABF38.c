f64 func_800ABF38(f64 x, f64 * P32 coef, s32 N) { f64 ans; f64 *p; s32 i; p = coef; ans = x + *p++; i = N - 1; do ans = ans * x + *p++; while (--i); return ans; }
