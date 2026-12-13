typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  u8 pad[164];
  s32 f176;
  u8 pad1[328];
  f32 dir[3];
  u8 pad3[24];
  f32 f544;
  u8 pad4[4];
} Cam;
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
} O;
extern Cam D_80090EA0[];
extern s32 D_80174C14;
void func_80097954(O * P32 o)
{
  s32 i;
  s32 out;
  s32 r;
  Cam *c;
  f32 d[3];
  for (i = 0; i < D_80174C14; i++)
  {
    c = &D_80090EA0[i];
    out = (c->f176 + 500) * c->f544;
    r = out;
    out = 0;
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
          out = 1;
        }
      }
    }
    if (out == 0)
    {
      o->h30 |= 1 << i;
    }
  }

}

