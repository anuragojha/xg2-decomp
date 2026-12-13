typedef struct 
{
  u8 pad[796];
  s32 a796[4];
} GG;
extern GG D_801887D0;
extern u8 D_80093EE4[];
extern u32 D_800E6984;
extern void *P32 D_800E1F68;
extern u8 D_800E1EF0[];
extern s32 D_800E64C0;
extern s32 D_800E64BC;
extern s32 D_800E6520[4];
s32 func_8006216C();
s32 func_80070ED4();
void func_80070C88();
void func_800CC3FC();
void func_80070E40();
void func_800CC3E8();
s32 func_800CC98C(s32 a0)
{
  u8 *t;
  s32 i;
  void *P32 *pcur;
  if (func_8006216C(D_80093EE4) != 0)
  {
    return 0;
  }
  switch (D_800E6984)
  {
    case 0:
      pcur = &D_800E1F68;
      t = D_800E1EF0;
      if (t == (*pcur))
    {
      return 0;
    }
      if (func_80070ED4() >= 0)
    {
      D_800E6984 = 2;
    }
    else
    {
      D_800E6984 = 1;
    }
      break;

    case 2:
      if (func_80070ED4() < 0)
    {
      func_80070C88(a0, func_800CC3E8);
      D_800E6984 = 3;
      break;
    }

    case 4:

    case 6:
      func_800CC3FC(a0);
      return 0;

    case 8:
      D_800E6984 = 10;
      if (D_800E64C0 == 0)
    {
      break;
    }
      if (D_800E64BC != 2)
    {
      return 0;
    }
      for (i = 0; i < 4; i++)
    {
      if ((D_800E6520[i] != 0) && (D_801887D0.a796[i] != 5))
      {
        func_80070E40(a0, func_800CC3E8, i, 70, 185, 0, 0);
        D_800E6984 = 9;
        break;
      }
    }

      break;

    case 1:

    case 3:

    case 5:

    case 7:

    case 9:
      break;

    case 10:

    default:
      return 1;

  }

  return 0;
}

