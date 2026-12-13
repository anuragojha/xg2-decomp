typedef struct { s32 f0, f4, f8, fC; } P; s32 func_800CD188(P * P32 a, P * P32 b) { if (a->fC < 0) { return -1; } if (b->fC < 0) { return 1; } if (a->fC < b->fC) { return 1; } return -1; }
