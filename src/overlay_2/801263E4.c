typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3;
typedef struct 
{
  u8 pad[28];
  V3 v;
} P;
typedef struct 
{
  u8 pad[12];
  V3 v;
  u8 pad2[132];
  P *P32 p;
  u8 pad3[12];
  s32 f172;
  s32 f176;
} O;
extern s32 D_8017CC58;
void func_801263E4(O * o)
{
  P *p = o->p;
  O **po;
  if (o->f172 == 0)
  {
    o->v = p->v;
    o->f176 -= D_8017CC58;
    if (o->f176 <= 0)
    {
      o->f172 = 1;
    }
  }
  else
  {
    (*(po = &o))->v = p->v;
  }
}

