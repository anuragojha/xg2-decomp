void func_800567DC(f32 * P32 x, f32 * P32 y, f32 * P32 z) { f32 l = sqrtf(*x * *x + *y * *y + *z * *z); if (l >= 0.001f) { *x /= l; *y /= l; *z /= l; } else { *x = *y = *z = 0.0f; } }
