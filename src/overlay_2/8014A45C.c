typedef struct 
{
  f32 m[4][4];
} MF;
typedef struct 
{
  u8 pad0[0xC];
  Vec3f pos;
  u8 pad18[0xC];
  Vec3f d1;
  Vec3f d2;
  Vec3f d3;
  f32 len1;
  f32 len2;
  f32 len3;
  Vec3f base;
  Vec3f delta;
  Vec3f up;
  f32 t;
  f32 r0;
  f32 r1;
  f32 r2;
  f32 rot;
  s32 snd;
} PO;
extern s32 D_8017CC58;
s16 func_80058940(s32);
void func_800567DC(f32 *, f32 *, f32 *);
void func_80057B74(Vec3f *, Vec3f *, Vec3f *);
void func_8007B30C(MF *, f32, f32, f32, f32);
void func_8007ABD8(MF *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_8005E1B4(Vec3f *, Vec3f *, s32, f32, s32, s32 *);
void func_8014A45C(PO * P32 o)
{
  Vec3f old;
  Vec3f tmp;
  Vec3f v;
  MF mtx;
  Vec3f *p;
  s32 retry;
  f32 k;
  f32 a;
  f32 u;
  f32 e;
  f32 w;
  s32 vol;
  retry = 0;
  o->t += D_8017CC58 * 0.01f;
  p = &o->pos;
  if (1.0f <= o->t)
  {
    o->t = 0.0f;
    k = 0.003921569f;
    o->r0 = func_80058940(256) * k;
    o->r1 = func_80058940(256) * k;
    o->r2 = func_80058940(256) * k;
    o->rot = ((func_80058940(256) * k) - 0.5f) * 1080.0f;
    retry = 1;
  }
  loop:
  old = *p;

  *p = o->base;
  a = o->len1 * o->t;
  p->x += o->d1.x * a;
  p->y += o->d1.y * a;
  p->z += o->d1.z * a;
  if (o->t < 0.5f)
  {
    a = o->t + o->t;
    if (a < 0.5f)
    {
      a = (a * a) + (a * a);
    }
    else
    {
      a = 1.0f - (((1.0f - a) * (1.0f - a)) + ((1.0f - a) * (1.0f - a)));
    }
    w = o->r1;
    w = (w * a) + (o->r0 * (1.0f - a));
  }
  else
  {
    a = (o->t - 0.5f) + (o->t - 0.5f);
    if (a < 0.5f)
    {
      a = (a * a) + (a * a);
    }
    else
    {
      a = 1.0f - (((1.0f - a) * (1.0f - a)) + ((1.0f - a) * (1.0f - a)));
    }
    w = (o->r2 * a) + (o->r1 * (1.0f - a));
  }
  a = o->len2 * w;
  p->x += o->d2.x * a;
  p->y += o->d2.y * a;
  p->z += o->d2.z * a;
  a = 1.0f - (fabsf(0.5f - o->t) + fabsf(0.5f - o->t));
  if (a < 0.5f)
  {
    a = (a * a) + (a * a);
  }
  else
  {
    a = 1.0f - (((1.0f - a) * (1.0f - a)) + ((1.0f - a) * (1.0f - a)));
  }
  a = a * o->len3;
  p->x += o->d3.x * a;
  p->y += o->d3.y * a;
  p->z += o->d3.z * a;
  if (retry)
  {
    retry = 0;
    o->t += 0.01f;
    goto loop;
  }
  o->delta.x = p->x - old.x;
  o->delta.y = p->y - old.y;
  o->delta.z = p->z - old.z;
  func_800567DC(&o->delta.x, &o->delta.y, &o->delta.z);
  o->up.x = 0.0f;
  o->up.z = 0.0f;
  o->up.y = 1.0f;
  func_80057B74(&o->delta, &o->up, &tmp);
  func_80057B74(&tmp, &o->delta, &o->up);
  func_800567DC(&o->up.x, &o->up.y, &o->up.z);
  func_8007B30C(&mtx, (o->t - 0.5f) * o->rot, o->delta.x, o->delta.y, o->delta.z);
  func_8007ABD8(&mtx, o->up.x, o->up.y, o->up.z, &o->up.x, &o->up.y, &o->up.z);
  v.x = (p->x - old.x) / D_8017CC58;
  v.y = (p->y - old.y) / D_8017CC58;
  v.z = (p->z - old.z) / D_8017CC58;
  if (o->t < 0.3f)
  {
    vol = o->t * 183333.33f;
  }
  else
    if (o->t > 0.7f)
  {
    vol = (1.0f - o->t) * 183333.33f;
  }
  else
  {
    vol = 55000;
  }
  func_8005E1B4(p, &v, 75, 0.8f, vol, &o->snd);
}

