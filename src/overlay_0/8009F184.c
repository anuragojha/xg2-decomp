void func_8009F11C(f32 *, f32, f32 *); void func_8009F184(f32 * P32 pts, s32 n, f32 * P32 out) { s32 i; for (i = 0; i < n; i++) { func_8009F11C(pts, (f32)i / (f32)(n - 1), out); out += 3; } }
