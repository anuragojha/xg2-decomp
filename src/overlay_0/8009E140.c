typedef struct 
{
  u16 seg;
  u16 p2;
  u16 t;
  u16 p6;
} KN;
typedef struct 
{
  u8 pad0[0x18];
  f32 x;
  f32 y;
  f32 z;
  f32 dx;
  f32 dy;
  f32 dz;
  u8 pad30[0x10];
  f32 px;
  f32 py;
  f32 pz;
  u8 pad4C[4];
  s32 *P32 pts;
  KN *P32 kn;
} PF;
void func_8009F11C(f32 *, f32, f32 *);
void func_8009E140(PF * P32 o, s32 k0, s32 k1, f32 t)
{
  f32 a[12];
  f32 b[12];
  f32 pa[3];
  f32 pb[3];
  s32 i;
  s32 *q0;
  s32 *q1;
  KN *e0;
  KN *e1;
  f32 t0;
  f32 t1;
  f32 u;
  f32 dx;
  f32 dy;
  f32 dz;
  o->px = o->x;
  o->py = o->y;
  o->pz = o->z;
  if (o->kn != 0)
  {
    e0 = &o->kn[k0];
    e1 = &o->kn[k1];
    q1 = o->pts + (e1->seg * 24);
    t0 = e0->t * 1.5258789e-05f;
    q0 = o->pts + (e0->seg * 24);
    t1 = e1->t * 1.5258789e-05f;
    for (i = 0; i < 12; i++)
    {
      a[i] = q0[i] * 0.00390625f;
      b[i] = q1[i] * 0.00390625f;
    }

    func_8009F11C(a, t0, pa);
    func_8009F11C(b, t1, pb);
    u = 1.0f - t;
    o->x = (pa[0] * u) + (pb[0] * t);
    o->y = (pa[1] * u) + (pb[1] * t);
    o->z = (pa[2] * u) + (pb[2] * t);
  }
  dx = o->x - o->px;
  dy = o->y - o->py;
  dz = o->z - o->pz;
  if (0.001f < (((dx * dx) + (dy * dy)) + (dz * dz)))
  {
    o->dx = dx;
    o->dy = dy;
    o->dz = dz;
  }
}

