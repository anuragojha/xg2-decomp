#ifdef TARGET_PC
/* 60 fps: tag the matrix with the code that placed it, so the renderer can blend it with last frame's (port/src/interp.cpp) */
void *_ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)
void xg2_mtx_tag(void *m, void *caller);
#endif
void func_80057884(f32 * P32 mf, s32 * P32 m) { s32 a, b, c, d;
#ifdef TARGET_PC
xg2_mtx_tag(m, _ReturnAddress());
#endif
 a = mf[0 * 4 + 0] * 65536.0f; b = mf[0 * 4 + 1] * 65536.0f; c = mf[0 * 4 + 2] * 65536.0f; d = mf[0 * 4 + 3] * 65536.0f; m[0 * 2] = (a & 0xFFFF0000) | ((u32)b >> 16); m[0 * 2 + 1] = (c & 0xFFFF0000) | ((u32)d >> 16); m[0 * 2 + 8] = (a << 16) | (b & 0xFFFF); m[0 * 2 + 9] = (c << 16) | (d & 0xFFFF); a = mf[1 * 4 + 0] * 65536.0f; b = mf[1 * 4 + 1] * 65536.0f; c = mf[1 * 4 + 2] * 65536.0f; d = mf[1 * 4 + 3] * 65536.0f; m[1 * 2] = (a & 0xFFFF0000) | ((u32)b >> 16); m[1 * 2 + 1] = (c & 0xFFFF0000) | ((u32)d >> 16); m[1 * 2 + 8] = (a << 16) | (b & 0xFFFF); m[1 * 2 + 9] = (c << 16) | (d & 0xFFFF); a = mf[2 * 4 + 0] * 65536.0f; b = mf[2 * 4 + 1] * 65536.0f; c = mf[2 * 4 + 2] * 65536.0f; d = mf[2 * 4 + 3] * 65536.0f; m[2 * 2] = (a & 0xFFFF0000) | ((u32)b >> 16); m[2 * 2 + 1] = (c & 0xFFFF0000) | ((u32)d >> 16); m[2 * 2 + 8] = (a << 16) | (b & 0xFFFF); m[2 * 2 + 9] = (c << 16) | (d & 0xFFFF); a = mf[3 * 4 + 0] * 65536.0f; b = mf[3 * 4 + 1] * 65536.0f; c = mf[3 * 4 + 2] * 65536.0f; d = mf[3 * 4 + 3] * 65536.0f; m[3 * 2] = (a & 0xFFFF0000) | ((u32)b >> 16); m[3 * 2 + 1] = (c & 0xFFFF0000) | ((u32)d >> 16); m[3 * 2 + 8] = (a << 16) | (b & 0xFFFF); m[3 * 2 + 9] = (c << 16) | (d & 0xFFFF); }
