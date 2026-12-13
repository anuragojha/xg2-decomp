extern s32 D_80092B5C;
f32 func_8007B5A8(f32);
#define MIN255(x) ((x) < 255 ? (x) : 255)
#define CL(x) (0 >= MIN255(x) ? 0 : MIN255(x))
u32 func_800CF778(u32 a, u32 b)
{
  s32 ar = a & 0xFF;
  s32 ag = (a >> 8) & 0xFF;
  s32 ab = (a >> 16) & 0xFF;
  s32 br = b & 0xFF;
  s32 bg = (b >> 8) & 0xFF;
  s32 bb = (b >> 16) & 0xFF;
  f32 t = (func_8007B5A8(D_80092B5C * 0.125f) + 1.0f) * 0.5f;
  s32 rc;
  s32 r;
  s32 g;
  s32 bl;
  r = (ar * t) + (br * (1.0f - t));
  g = (ag * t) + (bg * (1.0f - t));
  bl = (ab * t) + (bb * (1.0f - t));
  rc = MIN255(r);
  return (0 >= rc ? 0 : MIN255(r)) | (CL(g) << 8) | (CL(bl) << 16) | 0xFF000000;
}
