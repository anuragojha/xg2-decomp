f64 func_800ABF10(f64 x, f64 * P32 coef, s32 N) { f64 ans; s32 i; f64 *p; p = coef; ans = *p++; i = N; do ans = ans * x + *p++; while (--i); return ans; }
