extern s32 D_80182E70, D_801823EC, D_801823F0;
extern s32 D_80182EA4;
s32 func_80063F24(u8 * P32 p) { s32 a = p[1]; s32 b = D_80182EA4; s32 d; if (a < b) { d = (b - a) * 2; if (p[0] != D_80182E70) d += 256; return d; } d = a - b; if (p[0] != D_80182E70) d += 256; return d; }
