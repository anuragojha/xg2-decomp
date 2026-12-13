#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 f0, x, y, w, h; } R; s32 func_800D8A4C(s32 px, s32 py, R * P32 r) { s32 cx = r->x + r->w / 2; s32 cy = r->y + r->h / 2; s32 dx; if (px < cx || py < r->y) return 0x7FFFFFFF; dx = px - cx; return dx + (py - cy) + ABS(dx + py - cy) * 4; }

