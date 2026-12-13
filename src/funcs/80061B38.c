u64 func_80061B38(u64 a, u64 b) { u64 r, q; s32 i; q = r = 0; for (i = 0; i < 64; i++) { q <<= 1; r <<= 1; r |= a >> 63; a <<= 1; if (r >= b) { r -= b; q |= 1; } } return q; }
