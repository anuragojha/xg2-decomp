f32 func_8009D93C(f32 a, f32 b, f32 step) { s32 d = a - b; if (d == 0) return a; if (d < 0) { if ((f32)-d < step) return b; return a + step; } if ((f32)d < step) return b; return a - step; }
