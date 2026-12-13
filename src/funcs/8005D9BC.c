typedef struct 
{
  Vec3f pos;
  u8 padC[0x444];
  s32 f450;
  u8 pad454[0x1F4];
  f32 f648;
} PT;
typedef struct 
{
  Vec3f eye;
  Vec3f at;
  Vec3f up;
  u8 pad24[0x9C];
  Vec3f vel;
  u8 padCC[4];
  PT *P32 tgt;
  u8 padD4[0x108];
  s32 mode;
  u8 pad1E0[0x38];
  s32 f218;
  u8 pad21C[0xC];
} CM;
extern CM D_80090EA0[];
extern s32 D_8017C950;
extern s32 D_80091E5C;
extern s8 D_80092A94[][4];
void func_800567DC(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
s32 func_8005D9BC(f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, f32 * P32 pitch, s32 * P32 vol, s32 * P32 pan, s32 * P32 pri, CM * P32 cam)
{
  Vec3f d;
  Vec3f v;
  Vec3f a;
  Vec3f u;
  Vec3f r;
  f32 dist;
  s32 idx;
  s32 ok;
  f32 new_var;
  s32 i;
  f32 dx;
  f32 dy;
  f32 dz;
  f32 dd;
  f32 dot;
  f32 f;
  f32 side;
  CM *e;
  f32 q_83;
  f32 q_106;
  PC_DEFINED(q_83 = 0;)  /* (tested below before anything sets it; both branches do the same: clang would drop a
                          * path that tests an unset value) */
  dist = 28672.0f;
  idx = 0;
  ok = 1;
  if (cam != 0)
  {
    idx = ((u32) (((u8 *) cam) - ((u8 *) D_80090EA0))) / (sizeof(CM));
    if (cam->tgt != 0)
    {
      d.x = cam->tgt->pos.x - x;
      d.y = cam->tgt->pos.y - y;
      d.z = cam->tgt->pos.z - z;
    }
    else
      if (q_83)
    {
      d.x = cam->at.x - x;
      d.y = cam->at.y - y;
      d.z = cam->at.z - z;
    }
    else
    {
      d.x = cam->at.x - x;
      d.y = cam->at.y - y;
      d.z = cam->at.z - z;
    }
    dd = (fabsf(d.x) + fabsf(d.y)) + fabsf(d.z);
    if (((cam->mode == 4) || (0.01f < dd)) || ((cam->tgt != 0) && (cam->tgt->f450 != 0)))
    {
      d.x = cam->eye.x - x;
      d.y = cam->eye.y - y;
      d.z = cam->eye.z - z;
      dist = sqrtf(((d.x * d.x) + (d.y * d.y)) + (d.z * d.z));
    }
    else
    {
      ok = 0;
    }
  }
  else
  {
    for (i = 0; i < D_8017C950; i++)
    {
      e = &D_80090EA0[i];
      dx = e->at.x - x;
      dy = e->at.y - y;
      dz = e->at.z - z;
      dd = sqrtf(((dx * dx) + (dy * dy)) + (dz * dz));
      if (dd < dist)
      {
        cam = e;
        idx = i;
        dist = dd;
        d.x = dx;
        d.y = dy;
        d.z = dz;
      }
    }

  }
  if (ok)
  {
    if ((cam == 0) || (28671.0f <= dist))
    {
      *vol = 0;
      return 0;
    }
    *vol = (*vol) * (1.0f - (dist * 3.4877234e-05f));
    v.x = cam->vel.x - vx;
    v.y = cam->vel.y - vy;
    v.z = cam->vel.z - vz;
    func_800567DC(&d.x, &d.y, &d.z);
    {
      q_83 = ((d.x * v.x) + (d.y * v.y)) + (d.z * v.z);
      q_83 = q_83 * 0.0026041667f;
      f = ((((1.0f - q_83) <= 1.5f) ? (1.0f - q_83) : (1.5f)) <= 0.5f) ? (0.5f) : (((1.0f - q_83) <= 1.5f) ? (1.0f - q_83) : (1.5f));
    }
    f = (((((*pitch) * f) <= 2.0f) ? ((*pitch) * f) : (2.0f)) <= 0.1f) ? (0.1f) : ((((*pitch) * f) <= 2.0f) ? ((*pitch) * f) : (2.0f));
    *pitch = f;
    a.x = cam->at.x - cam->eye.x;
    a.y = cam->at.y - cam->eye.y;
    a.z = cam->at.z - cam->eye.z;
    u.x = cam->up.x;
    u.y = cam->up.y;
    u.z = cam->up.z;
    func_80057B74(&a, &u, &r);
    func_800567DC(&r.x, &r.y, &r.z);
    new_var = d.z;
    dot = ((d.x * r.x) + (d.y * r.y)) + (new_var * r.z);
  }
  else
  {
    dot = 0.0f;
  }
  {
    q_106 = (*pan) - (dot * 64.0f);
    *pan = ((((q_106 + D_80092A94[D_80091E5C][idx]) <= 127.0f) ? (q_106 + D_80092A94[D_80091E5C][idx]) : (127.0f)) <= 0.0f) ? (0) : ((s32) (((q_106 + D_80092A94[D_80091E5C][idx]) <= 127.0f) ? (q_106 + D_80092A94[D_80091E5C][idx]) : (127.0f)));
  }
  *pri = cam->f218 / 3;
  if (cam->tgt != 0)
  {
    *vol = (*vol) * (1.0f - cam->tgt->f648);
  }
  return 1;
}
