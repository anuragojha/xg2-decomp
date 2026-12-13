#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 f0, x, y, w, h; } R; s32 func_800D8AD0(s32 px, s32 py, R * P32 r) { s32 cx = r->x + r->w / 2; s32 cy = r->y + r->h / 2; s32 dx; if (cx < px || r->y < py) return 0x7FFFFFFF; dx = cx - px; return dx + (cy - py) + ABS(dx + cy - py) * 4; }
