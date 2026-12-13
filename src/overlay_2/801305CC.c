typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3;
typedef struct 
{
  f32 m[4][4];
} MT;
typedef struct 
{
  u8 pad0[0xC];
  s32 *P32 fC;
  V3 pos;
  u8 pad1C[0x40 - 0x1C];
  V3 fwd;
  u8 pad4C[0x318 - 0x4C];
  f32 f318;
  u8 pad31C[0x334 - 0x31C];
  V3 up;
  u8 pad340[0x568 - 0x340];
  s32 f568;
  u8 pad56C[0x614 - 0x56C];
  s32 f614;
} OW;
typedef struct 
{
  u8 pad0[0xC];
  V3 pos;
  u8 pad18[0x1E - 0x18];
  s16 f1E;
  u8 pad20[4];
  MT m;
  OW *P32 w;
  u8 pad68[0x74 - 0x68];
  f32 sx;
  f32 sy;
  f32 sz;
  u8 pad80[0x98 - 0x80];
  s32 state;
  s32 f9C;
  s32 fA0;
  s32 fA4;
  u8 padA8[4];
  s32 fAC;
  s32 fB0;
  s32 fB4;
  s32 fB8;
  s32 fBC;
  s32 fC0;
  s32 fC4;
  s32 fC8;
  s32 fCC;
  s32 fD0;
  f32 fD4;
  s32 fD8;
} OB;
extern s32 D_8017CC58;
extern s32 D_8017C958;
extern s32 D_80184580;
extern s32 D_80092B88;
f32 func_80058A00(f32, f32, f32);
void func_8010D09C(OW *, s32, s32, s32);
f32 func_8007B5A8(f32);
void func_8005E09C(OW *, s32, f32, s32, s32 *);
void func_8005CE14(s32);
void func_80097954(OB *);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
void func_801305CC(OB * P32 o)
{
  V3 v;
  MT m1;
  MT m2;
  OW *w;
  OB *e;
  s32 i;
  s32 done;
  s32 k;
  f32 a;
  f32 b;
  f32 f;
  f32 dx;
  f32 dy;
  f32 dz;
  f32 t;
  w = o->w;
  e = o;
  if ((*w->fC) == 0)
  {
    a = 50.0f;
    b = 10.0f;
  }
  else
  {
    a = 10.0f;
    b = 30.0f;
  }
  dx = (w->fwd.x * a) + (w->up.x * b);
  dy = (w->fwd.y * a) + (w->up.y * b);
  dz = (w->fwd.z * a) + (w->up.z * b);
  o->pos.x = w->pos.x + dx;
  o->pos.y = w->pos.y + dy;
  o->pos.z = w->pos.z + dz;
  for (i = 0; i < D_8017CC58; i++)
  {
    switch (o->state)
    {
      case 0:
        o->fCC++;
        if (o->fA4 != 0)
      {
        o->fB8 = 64;
        o->fB0 = -64;
        o->state = 1;
        o->fB4 = 0;
        o->fAC = 0;
        o->fBC = 0;
        o->sx = 0.05f;
        o->sy = 0.05f;
        o->sz = 0.05f;
        o->f9C++;
        if (o->fCC < 10)
        {
          o->fC8 = 1;
        }
        o->fCC = 0;
      }
        break;

      case 1:
        done = 0;
        if (o->fA4 != 0)
      {
        o->fBC = (++o->f9C) / 16;
        if (o->fC0 < o->fBC)
        {
          o->fBC = o->fC0;
        }
        if ((((D_8017C958 == 0) && (D_80184580 != 2)) && (!(D_80092B88 & 0x100))) && (o->fBC < o->fC0))
        {
          w->f318 -= 0.15625f;
        }
        switch (o->fBC)
        {
          case 0:
            o->sx = func_80058A00(o->sx, 0.025f, 512.0f);
            o->sy = func_80058A00(o->sy, 0.075f, 512.0f);
            break;

          case 1:
            o->sx = func_80058A00(o->sx, 0.075f, 512.0f);
            o->sy = func_80058A00(o->sy, 0.025f, 512.0f);
            break;

          case 2:
            o->sy = func_80058A00(o->sy, 0.075f, 512.0f);
            break;

          case 3:

          case 4:

          default:
            if (o->state || w)
          {
            o->sx = func_80058A00(o->sy, 0.1f, 512.0f);
            o->sy = func_80058A00(o->sy, 0.1f, 512.0f);
            break;
          }
          else
          {
            o->sx = func_80058A00(o->sy, 0.1f, 512.0f);
            o->sy = func_80058A00(o->sy, 0.1f, 512.0f);
            break;
          }

        }

        o->fAC += 4;
        o->fB0 += 8;
        if (o->fB0 > 0)
        {
          o->fB0 = 0;
        }
        o->fB8 += o->fBC + 2;
        k = (o->fC4 * 16) + 12;
        if (o->fC8 != 0)
        {
          if (o->f9C >= k)
          {
            done = 1;
          }
        }
        else
        {
          o->fC4 = o->fBC;
        }
      }
      else
        if (o->fC8 != 0)
      {
        o->fC8 = 0;
        o->fCC = 10;
      }
        if ((o->fA4 == 0) || (done != 0))
      {
        o->state = 2;
        o->fA0 = 6;
        func_8010D09C(w, 0, o->fBC, 0);
        if (w->f614 != 0)
        {
          func_8010D09C(w, 0, o->fBC, 1);
        }
      }
        break;

      case 2:
        o->sx = func_80058A00(o->sx, 0.01f, 1024.0f);
        o->sy = func_80058A00(o->sy, 0.01f, 1024.0f);
        o->sz = func_80058A00(o->sz, 0.01f, 1024.0f);
        if (o->sx <= 0.02f)
      {
        o->f9C = 0;
        if ((o->fC8 != 0) && (o->fA4 != 0))
        {
          o->state = 1;
          o->sx = 0.05f;
          o->sy = 0.05f;
          o->sz = 0.05f;
        }
        else
        {
          o->state = 0;
          if (o->fC8 != 0)
          {
            o->fC8 = 0;
            o->fCC = 10;
          }
        }
      }
        break;

    }

  }

  if ((w->f568 != 0) && (o->state == 1))
  {
    f = o->f9C * 0.0625f;
    if (!(f <= o->fC0))
    {
      f = o->fC0;
    }
    t = (f * 0.14285715f) + 0.5f;
    o->fD4 = t + (func_8007B5A8(2.0f * (f * 3.1415927f)) * 0.02273642f);
    o->fD8 = (f * 14000.0f) + 40000.0f;
  }
  else
  {
    o->fD8 -= D_8017CC58 << 12;
    if (o->fD8 < 0)
    {
      o->fD8 = 0;
    }
  }
  if (o->fD8 > 0)
  {
    func_8005E09C(w, 74, o->fD4, o->fD8, &o->fD0);
  }
  else
    if (o->fD0 != 0)
  {
    func_8005CE14(o->fD0);
    o->fD0 = 0;
  }
  o->fA4 = 0;
  func_80097954(e);
  if (e->f1E != 0)
  {
    func_80058294(&m1, -w->up.x, -w->up.y, -w->up.z, w->fwd.x, w->fwd.y, w->fwd.z);
    func_80056E5C(&m2, o->sx, o->sy, o->sz);
    func_80056EA8(&m2, &m1, &o->m);
  }
}

