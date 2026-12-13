typedef struct 
{
  s32 f0;
  s32 f4;
  s32 f8;
  s32 fC;
  s32 f10;
  s32 f14;
  s32 f18;
  s32 f1C;
} R;
extern s32 D_800E4A9C;
extern s32 D_800E4110;
extern s32 D_800E4114;
extern s32 D_800E6DE4;
extern u16 D_800E410C;
extern u8 D_800E40F8[];
s32 func_8006216C(void *);
R *P32 func_800639B0(u16);
void func_800D72A0(s32);
s32 func_800D7344(void);
void func_800D835C(s32, s32, s32);
void func_800D8100(s32 a, s32 b)
{
  R *r;
  R *e;
  R tmp;
  s32 i;
  if ((D_800E4A9C >= 3) && (D_800E4A9C <= 6))
  {
    return;
  }
  if ((func_8006216C(D_800E40F8) == 0) || (D_800E410C == 0))
  {
    D_800E4110 = a;
    D_800E4114 = b;
    return;
  }
  e = func_800639B0(D_800E410C);
  for (i = 0; i < D_800E6DE4; i++)
  {
    if ((e[i].f0 == a) && (e[i].f4 == b))
    {
      if (i != (D_800E6DE4 - 1))
      {
        tmp = e[i];
        while (i < (D_800E6DE4 - 1))
        {
          e[i] = e[i + 1];
          i++;
        }

        e[i] = tmp;
      }
      return;
    }
  }

  func_800D835C(0, b, 0);
  if (D_800E6DE4 < 16)
  {
    e = &e[D_800E6DE4];
    e->f0 = a;
    e->f4 = b;
    e->f8 = 0;
    func_800D72A0(a);
    while (func_800D7344() != 0)
    {
      e->f8++;
    }

    e->fC = -1;
    e->f10 = 0;
    e->f14 = 0;
    e->f18 = 0;
    e->f1C = 0;
    D_800E6DE4++;
  }
}

