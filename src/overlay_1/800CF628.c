#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define CL(x) (0 >= MIN(x, 255) ? 0 : MIN(x, 255))
u32 func_800CF628(u32 c, s32 a, s32 b) { s32 k, r, g, bl; a = a * 2 / 3; b = b * 4 / 3 - 256; k = a - b; if (k > 256) k = 256; r = c & 0xFF; g = (c >> 8) & 0xFF; bl = (c >> 16) & 0xFF; r = CL(r * k / 256); g = CL(g * k / 256); bl = CL(bl * k / 256); return r | (g << 8) | (bl << 16); }
