#ifdef TARGET_PC
/* 60 fps: tag the matrix with the code that placed it, so the renderer can blend it with last frame's (port/src/interp.cpp) */
void *_ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)
void xg2_mtx_tag(void *m, void *caller);
#endif
void func_8007B820(s32 *, f32, f32, f32); void func_80057B74(f32 *, f32 *, f32 *); void func_80056788(f32 *, f32 *, f32 *); void func_8007AC38(s32 *, s32 *, s32 *); void func_800586CC(s32 * P32 m, f32 ex, f32 ey, f32 ez, f32 ax, f32 ay, f32 az, f32 ux, f32 uy, f32 uz) { f32 mf[16]; f32 x[3], y[3], z[3]; s32 t[16]; s32 M[16]; s32 a, b, c;
#ifdef TARGET_PC
xg2_mtx_tag(m, _ReturnAddress());
#endif
 func_8007B820(t, ex, ey, ez); z[0] = ax - ex; z[1] = ay - ey; z[2] = ez - az; y[0] = ux; y[1] = uy; y[2] = uz; func_80057B74(z, y, x); func_80057B74(x, z, y); func_80056788(&x[0], &x[1], &x[2]); func_80056788(&y[0], &y[1], &y[2]); func_80056788(&z[0], &z[1], &z[2]); M[6] = 0; M[7] = 1; M[14] = 0; M[15] = 0; a = x[0] * 65536.0f; b = x[1] * 65536.0f; c = x[2] * 65536.0f; M[0] = (a & 0xFFFF0000) | ((u32)b >> 16); M[1] = c & 0xFFFF0000; M[8] = (a << 16) | (b & 0xFFFF); M[9] = c << 16; a = y[0] * 65536.0f; b = y[1] * 65536.0f; c = y[2] * 65536.0f; M[2] = (a & 0xFFFF0000) | ((u32)b >> 16); M[3] = c & 0xFFFF0000; M[10] = (a << 16) | (b & 0xFFFF); M[11] = c << 16; a = z[0] * 65536.0f; b = z[1] * 65536.0f; c = z[2] * 65536.0f; M[4] = (a & 0xFFFF0000) | ((u32)b >> 16); M[5] = c & 0xFFFF0000; M[12] = (a << 16) | (b & 0xFFFF); M[13] = c << 16; func_8007AC38(M, t, m); }

