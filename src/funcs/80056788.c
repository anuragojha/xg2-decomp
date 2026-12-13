void func_80056788(f32 * P32 x, f32 * P32 y, f32 * P32 z) { f32 l = sqrtf(*x * *x + *y * *y + *z * *z); f32 inv = 1.0f / l; *x = *x * inv; *y = *y * inv; *z = *z * inv; }
