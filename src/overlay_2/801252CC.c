typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  u8 pad[164];
  s32 f176;
  u8 pad1[296];
  s32 f476;
  u8 pad2[28];
  f32 dir[3];
  u8 pad3[24];
  f32 f544;
  u8 pad4[4];
} Cam;
typedef struct 
{
  u8 pad[1432];
  s32 f1432;
} P;
typedef struct 
{
  u8 pad[12];
  f32 x;
  f32 y;
  f32 z;
  u8 pad2[4];
  u16 h28;
  u16 h30;
  f32 f32;
  u8 pad3[1228];
  P *P32 p;
} O;
extern Cam D_80090EA0[];
extern s32 D_80174C14;
void func_801252CC(O * P32 o)
{
  s32 i;
  s32 out;
  s32 r;
  Cam *c;
  f32 d[3];
  if (o->p->f1432 == 1)
  {
    return;
  }
  for (i = 0; i < D_80174C14; i++)
  {
    c = &D_80090EA0[i];
    out = 0;
    if (c->f476 == 1)
    {
      out = 1;
    }
    else
    {
      r = (c->f176 + 500) * c->f544;
      if (!(o->h28 & 8))
      {
        d[0] = c->x - o->x;
        d[1] = c->y - o->y;
        d[2] = c->z - o->z;
        if ((((((d[0] > r) || (d[0] < (-r))) || (d[1] > r)) || (d[1] < (-r))) || (d[2] > r)) || (d[2] < (-r)))
        {
          out = 1;
        }
        else
          if (!(o->h28 & 2))
        {
          f32 *v = c->dir;
          if ((((d[0] * v[0]) + (d[1] * v[1])) + (d[2] * v[2])) >= o->f32)
          {
            if (r || out)
            {
              out = 1;
            }
            else
            {
              out = 1;
            }
          }
        }
      }
    }
    if (out == 0)
    {
      o->h30 |= 1 << i;
    }
  }

}

