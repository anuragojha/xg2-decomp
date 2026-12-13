#ifdef TARGET_PC
/* 60 fps: tag the matrix with the code that placed it, so the renderer can blend it with last frame's (port/src/interp.cpp) */
void *_ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)
void xg2_mtx_tag(void *m, void *caller);
#endif
void func_80056B80(u32 * P32 m, f32 x, f32 y, f32 z)
{
  s32 ix = x * 65536.0f;
  s32 iy = y * 65536.0f;
  s32 iz;
#ifdef TARGET_PC
  xg2_mtx_tag(m, _ReturnAddress());
#endif
  m[0] = 0x10000;
  m[1] = 0;
  m[8] = 0;
  m[9] = 0;
  m[2] = 1;
  m[3] = 0;
  m[10] = 0;
  m[11] = 0;
  m[4] = 0;
  m[5] = 0x10000;
  m[12] = 0;
  m[13] = 0;
  iz = z * 65536.0f;
  m[6] = (ix & 0xFFFF0000) | (((u32) iy) >> 16);
  m[7] = (iz & 0xFFFF0000) | 1;
  m[14] = (ix << 16) | (iy & 0xFFFF);
  m[15] = iz << 16;
}

