#ifdef TARGET_PC
/* 60 fps: tag the matrix with the code that placed it, so the renderer can blend it with last frame's (port/src/interp.cpp) */
void *_ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)
void xg2_mtx_tag(void *m, void *caller);
#endif
void func_80057B74(f32 *, f32 *, f32 *); void func_80056788(f32 *, f32 *, f32 *); void func_80057DB4(s32 * P32 m, f32 dx, f32 dy, f32 dz, f32 ux, f32 uy, f32 uz) { f32 mf[16]; f32 x[3], y[3], z[3]; s32 a, b, c;
#ifdef TARGET_PC
xg2_mtx_tag(m, _ReturnAddress());
#endif
 z[0] = -dx; z[1] = -dy; z[2] = -dz; y[0] = -ux; y[1] = -uy; y[2] = -uz; if (z[0] == 0.0f && z[1] == 0.0f && z[2] == 0.0f) { z[2] = 1.0f; } if (y[0] == 0.0f && y[1] == 0.0f && y[2] == 0.0f) { y[1] = 1.0f; } func_80057B74(z, y, x); if (x[0] == 0.0f && x[1] == 0.0f && x[2] == 0.0f) { y[2] += 0.1f; func_80057B74(z, y, x); } func_80057B74(z, x, y); func_80056788(&x[0], &x[1], &x[2]); func_80056788(&y[0], &y[1], &y[2]); func_80056788(&z[0], &z[1], &z[2]); a = x[0] * 65536.0f; b = x[1] * 65536.0f; c = x[2] * 65536.0f; m[0] = (a & 0xFFFF0000) | ((u32)b >> 16); m[1] = c & 0xFFFF0000; m[8] = (a << 16) | (b & 0xFFFF); m[9] = c << 16; a = y[0] * 65536.0f; b = y[1] * 65536.0f; c = y[2] * 65536.0f; m[2] = (a & 0xFFFF0000) | ((u32)b >> 16); m[3] = c & 0xFFFF0000; m[10] = (a << 16) | (b & 0xFFFF); m[11] = c << 16; a = z[0] * 65536.0f; b = z[1] * 65536.0f; c = z[2] * 65536.0f; m[6] = 0; m[7] = 1; m[14] = 0; m[15] = 0; m[4] = (a & 0xFFFF0000) | ((u32)b >> 16); m[5] = c & 0xFFFF0000; m[12] = (a << 16) | (b & 0xFFFF); m[13] = c << 16; }
