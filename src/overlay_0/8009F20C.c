f32 func_8009EF78(f32, f32, f32);
void func_8009EFA0(f32 *, f32 *, f32 *);
static inline float fsub(float arg0, f32 arg1)
{
  return arg0 - arg1;
}

void func_8009F20C(f32 * P32 out, f32 * P32 p0, f32 * P32 p1, f32 * P32 p2, f32 len, f32 t)
{
  Vec3f v[3];
  f32 y;
  f32 z;
  f32 x;
  f32 u;
  f32 s;
  if (p0 == 0)
  {
    out[0] = p1[0];
    out[1] = p1[1];
    out[2] = p1[2];
    return;
  }
  x = fsub(p1[0], p0[0]);
  y = fsub(p1[1], p0[1]);
  z = fsub(p1[2], p0[2]);
  v[0].x = x;
  v[0].y = y;
  v[0].z = z;
  func_8009EFA0(&v[0].x, &v[0].y, &v[0].z);
  x = fsub(p2[0], p1[0]);
  y = fsub(p2[1], p1[1]);
  z = fsub(p2[2], p1[2]);
  v[1].x = x;
  v[1].y = y;
  v[1].z = z;
  func_8009EFA0(&v[1].x, &v[1].y, &v[1].z);
  u = fsub(1.0f, t);
  v[2].x = (v[0].x * t) + (v[1].x * u);
  v[2].y = (v[0].y * t) + (v[1].y * u);
  v[2].z = (v[0].z * t) + (v[1].z * u);
  func_8009EFA0(&v[2].x, &v[2].y, &v[2].z);
  s = func_8009EF78(fsub(p1[0], p2[0]), fsub(p1[1], p2[1]), fsub(p1[2], p2[2])) * len;
  v[2].x *= s;
  v[2].y *= s;
  v[2].z *= s;
  out[0] = p1[0] + v[2].x;
  out[1] = p1[1] + v[2].y;
  out[2] = p1[2] + v[2].z;
}

