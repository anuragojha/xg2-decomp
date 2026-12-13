f32 fabsf(f32); f32 func_800A78A8(f32 x, f32 y) { x = fabsf(x); y = fabsf(y); if (y < x) { return x + y * 0.5f; } return y + x * 0.5f; }
