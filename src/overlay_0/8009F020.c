void func_8009F020(f32 ax, f32 ay, f32 az, f32 bx, f32 by, f32 bz, f32 * P32 ox, f32 * P32 oy, f32 * P32 oz) { *ox = ay * bz - az * by; *oy = az * bx - ax * bz; *oz = ax * by - ay * bx; }
