#ifdef TARGET_PC
/* 60 fps: tag the matrix with the code that placed it, so the renderer can blend it with last frame's (port/src/interp.cpp);
   mf, when it is an object's own stored matrix, names the object */
void *_ReturnAddress(void);
#pragma intrinsic(_ReturnAddress)
void xg2_mtx_tag_src(void *m, void *caller, const void *src);
#endif
void func_80056C2C(f32 * P32 mf, s32 * P32 m, f32 x, f32 y, f32 z)
{
  f32 tmp[16];
  s32 a;
  s32 b;
  s32 c;
  s32 d;
  int new_var;
#ifdef TARGET_PC
  xg2_mtx_tag_src(m, _ReturnAddress(), mf);
#endif
  a = mf[(0 * 4) + 0] * 65536.0f;
  new_var = 0 * 2;
  b = mf[(0 * 4) + 1] * 65536.0f;
  c = mf[(0 * 4) + 2] * 65536.0f;
  d = mf[(0 * 4) + 3] * 65536.0f;
  m[new_var] = (a & 0xFFFF0000) | (((u32) b) >> 16);
  m[new_var + 1] = (c & 0xFFFF0000) | (((u32) d) >> 16);
  m[new_var + 8] = (a << 16) | (b & 0xFFFF);
  m[new_var + 9] = (c << 16) | (d & 0xFFFF);
  a = mf[(1 * 4) + 0] * 65536.0f;
  b = mf[(1 * 4) + 1] * 65536.0f;
  c = mf[(1 * 4) + 2] * 65536.0f;
  d = mf[(1 * 4) + 3] * 65536.0f;
  m[1 * 2] = (a & 0xFFFF0000) | (((u32) b) >> 16);
  m[(1 * 2) + 1] = (c & 0xFFFF0000) | (((u32) d) >> 16);
  m[(1 * 2) + 8] = (a << 16) | (b & 0xFFFF);
  m[(1 * 2) + 9] = (c << 16) | (d & 0xFFFF);
  a = mf[(2 * 4) + 0] * 65536.0f;
  b = mf[(2 * 4) + 1] * 65536.0f;
  c = mf[(2 * 4) + 2] * 65536.0f;
  d = mf[(2 * 4) + 3] * 65536.0f;
  m[2 * 2] = (a & 0xFFFF0000) | (((u32) b) >> 16);
  m[(2 * 2) + 1] = (c & 0xFFFF0000) | (((u32) d) >> 16);
  m[(2 * 2) + 8] = (a << 16) | (b & 0xFFFF);
  m[(2 * 2) + 9] = (c << 16) | (d & 0xFFFF);
  a = (mf[12] + x) * 65536.0f;
  b = (mf[13] + y) * 65536.0f;
  c = (mf[14] + z) * 65536.0f;
  d = mf[15] * 65536.0f;
  m[6] = (a & 0xFFFF0000) | (((u32) b) >> 16);
  m[7] = (c & 0xFFFF0000) | (((u32) d) >> 16);
  m[14] = (a << 16) | (b & 0xFFFF);
  m[15] = (c << 16) | (d & 0xFFFF);
}

