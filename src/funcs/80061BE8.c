u64 func_80061BE8(u64 a, u64 b) { u64 r; s32 i; r = 0; i = 63; do { r <<= 1; r |= a >> 63; a <<= 1; if (r >= b) { r -= b; } } while (--i >= 0); return r; }
