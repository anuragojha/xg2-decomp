typedef struct 
{
  f32 f0;
  f32 f4;
  s32 f8;
  s32 f12;
} A3;
typedef struct 
{
  s32 v;
  s8 w;
} PR;
typedef struct 
{
  u8 pad[12];
  PR *P32 f12;
  s32 f10;
  s32 a20[4];
  u16 f24;
} IT;
typedef struct 
{
  u8 pad[1284];
  f32 f504;
} MD;
extern u16 D_800E4A64;
extern s32 D_800E4A48;
extern s32 D_800E4A4C;
extern s32 D_80092B7C;
extern u8 *P32 D_800E1F44;
extern u8 D_800E3A44[];
extern u8 D_800E3848[];
extern s32 D_800E4AA0[];
void func_8005CCE0(s32, f32, s32, s32, s32);
void func_80061800(s32);
s32 func_80061884(void);
u16 func_80063730(s32);
void func_80063878(u16);
void *P32 func_800639B0(u16);
void func_800C0810(s32);
void func_800C9138(void *, s32);
void func_800CABA0(void *, void *, PC_DECL_AS(s8, s32));
void func_800D8570(void);
void func_800D9968(void *, s32, s32, s32);
void func_800D9A70(void *);
void func_800D9B68(void *);
s32 func_800CAF98(void * P32 menu, IT * P32 it, u32 msg, A3 * P32 d, s32 idx)
{
  s32 i;
  u8 *menu3a44;
  MD *m;
  switch (msg)
  {
    case 0:
      for (i = 0; i < it->f10; i++)
    {
      if (it->f12[i].v == func_80061884())
      {
        it->a20[idx] = i;
        break;
      }
    }

      D_800E4A64 = func_80063730(1340);
      m = func_800639B0(D_800E4A64);
      func_800D9968(m, 0, 0, 0);
      m->f504 = 1.5f;
      break;

    case 1:
      func_800D9A70(func_800639B0(D_800E4A64));
      func_80063878(D_800E4A64);
      break;

    case 15:
      d->f8 = 4;
      d->f12 = 4;
      d->f0 = d->f0 + d->f0;
      d->f4 = d->f4 * 1.5f;
      break;

    case 17:
      *((s32 *) d) = 0xFF202020;
      break;

    case 2:
      func_800D9B68(func_800639B0(D_800E4A64));
      break;

    case 13:
      func_8005CCE0(25, 1.0f, 0x10000, 64, 32);
      i = it->f12[it->a20[idx]].v;
      if (i != func_80061884())
    {
      func_800D8570();
      D_800E4A48 = 0;
      D_800E4A4C = 0;
    }
      func_80061800(i);
      D_80092B7C = 0;
      if (D_800E1F44 != D_800E3A44)
    {
      func_800C9138(D_800E3848, 0);
    }
    else
    {
      func_800C9138(D_800E1F44, 1);
    }
      break;

    case 14:
      if (D_800E1F44 == (menu3a44 = D_800E3A44))
    {
      func_800C9138(D_800E1F44, 1);
    }
    else
    {
      func_800C0810(4);
    }
      break;

    case 6:
      m = func_800639B0(D_800E4A64);
      func_800CABA0(m, func_800639B0(it->f24), PC_NUM_AS(s8, it->f12[D_800E4AA0[idx]].w));
      break;

  }

  return 0;
}

