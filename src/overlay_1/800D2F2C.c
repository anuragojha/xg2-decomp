typedef struct 
{
  u32 w0;
  u32 w1;
} Gfx;
typedef struct 
{
  s32 id;
  s32 f4;
} ME;
typedef struct 
{
  u8 pad0[0xC];
  ME *P32 e;
  s32 f10;
  s32 f14[4];
} MN;
typedef struct 
{
  f32 f0;
  f32 f4;
  s32 f8;
  s32 fC;
  f32 f10;
  f32 f14;
  f32 f18;
  f32 f1C;
  f32 f20;
  s32 f24;
  s32 f28;
  f32 f2C;
  f32 f30;
  f32 f34;
  u8 pad38[0x50 - 0x38];
  s32 f50;
  s32 f54;
} FP;
typedef struct 
{
  u8 pad0[0x14];
  s32 f14;
  u8 pad18[0x24 - 0x18];
} PAD;
typedef struct 
{
  u8 pad[0x1108];
  s32 f1108;
  u8 pad110C[0x16D8 - 0x110C];
  s32 f16D8;
} GS;
extern GS D_80182EA8;
extern Gfx *P32 D_80173CC0;
extern void *P32 D_800E1F44;
extern u8 D_800E1794[];
extern u8 D_800E3D28[];
extern u8 D_800E3D94[];
extern u8 D_800E3E00[];
extern u8 D_800E6980[];
extern u8 D_800E6780[];
extern u8 D_800E6580[];
extern u8 D_800E4220[];
extern f32 D_800E64E8;
extern s32 D_800E651C;
extern s32 D_800E64EC;
extern s32 D_80092B5C;
extern s32 D_800E64D8;
extern s32 D_800E64DC;
extern s32 D_800E64E0;
extern s32 D_800E64D0;
extern s32 D_800E64D4;
extern f32 D_800E64E4;
extern f32 D_800E6514;
extern f32 D_800E6518;
extern f32 D_800E1F78;
extern u32 D_800E6984;
extern s32 D_800E4A9C;
extern s32 D_800E64BC;
extern s32 D_800E64B8;
extern s32 D_800E655C;
extern s32 D_800E64CC;
extern s32 D_80092CC8;
extern s32 D_800E64C0;
extern s32 D_80184580;
extern s32 D_800E6544;
extern s32 D_800E3C70;
extern s32 D_800E0084;
extern s32 D_800E64C4;
extern s32 D_800E64C8;
extern s32 D_800E6508;
extern char D_800B6B6C[];
extern char D_800B6B74[];
extern char D_800B6B7C[];
extern char D_800B6B84[];
extern char D_800B69D0[];
extern u8 D_800E4438[];
f32 fabsf(f32);
void func_800CF594(void);
void func_800C549C(void *, void *, f32, s32);
void func_800C5700(void *, void *, f32, s32);
s32 func_800C5798(void *, void *, f32, s32);
void func_800C5834(FP *);
#ifdef TARGET_PC
s32 func_800CC98C(s32);
#else
s32 func_800CC98C(void);
#endif
void func_800DEE78(void);
void func_800D2E34(void);
s32 func_8006216C(void *);
s32 func_800CCB0C();
void func_800D8100(void *, MN *);
void func_8005CCE0(s32, f32, s32, s32, s32);
void func_8005C8EC(s32, s32);
void func_8005C88C(s32);
void func_800C9138(void *, s32);
void func_800D0FC8(void);
s32 func_80066574();
s32 func_80061894(s32);
s32 func_800CF778(s32, s32);
void func_8006541C(Gfx *P32 *);
void func_800D1454(void);
void func_800D1A60(void);
void func_800D1FC8(void);
void func_800D2638(void);
void func_800D2518(void);
s32 func_800D2F2C(PAD * P32 pads, MN * P32 m, u32 msg, FP * P32 p, s32 idx)
{
  f32 t;
  FP *q;
  FP *r;
  f32 vol;
  f32 d;
  s32 v;
  void *sel;
  switch (msg)
  {
    case 0:
      D_800E651C = 0;
      D_800E64E4 = 0.0f;
      D_800E64E8 = 0.0f;
      D_800E6514 = 1.0f;
      D_800E6518 = 1.0f;
      if ((((D_800E1F44 == D_800E1794) || (D_800E1F44 == D_800E3D28)) || (D_800E1F44 == D_800E3D94)) || (D_800E1F44 == D_800E3E00))
    {
      m->f14[0] = 0;
    }
      D_800E64EC = D_80092B5C;
      break;

    case 1:
      func_800CF594();
      return 0;

    case 15:
      p->f8 = 32;
      p->f24 = 40;
      p->fC = 0;
      p->f28 = 30;
      p->f4 *= 2.0f;
      p->f0 *= 2.8f;
      break;

    case 18:
      p->f0 = 0.0f;
      break;

    case 19:
      q = p;
      if (D_800E1F78 < 0.5f)
    {
      t = 2.0f * (D_800E1F78 * D_800E1F78);
    }
    else
    {
      t = 1.0f - (2.0f * ((1.0f - D_800E1F78) * (1.0f - D_800E1F78)));
    }
      q->f50 = 0;
      q->f54 = 0;
      q->f0 = (-t) * 36.0f;
      q->f4 = t * 32.0f;
      q->f18 = (t * 1.9f) + 1.0f;
      q->f34 = (t * 1.15f) + 1.0f;
      break;

    case 16:
      r = p;
      func_800C549C(&r->fC, &r->f0, 0.0f, 1);
      func_800C549C(&r->f10, &r->f4, 0.0f, 1);
      func_800C5834(r);
      func_800C5700(&r->f28, &r->f1C, 0.0f, 1);
      func_800C5700(&r->f30, &r->f24, 0.0f, 1);
      if (D_800E64D8 == D_800E64DC)
    {
      func_800C549C(&r->f2C, &r->f20, 0.0f, -1);
    }
    else
      if (func_800C5798(&r->f2C, &r->f20, (D_800E64E0 > 0) ? (270.0f) : (90.0f), -D_800E64E0) != 0)
    {
      if (r->f20 < 180.0f)
      {
        r->f20 += 180.0f;
      }
      else
      {
        r->f20 -= 180.0f;
      }
      D_800E64DC = D_800E64D8;
      if (D_800E64D8 == 1)
      {
        D_800E64D0 = 1;
      }
      else
        if (D_800E64D8 == 2)
      {
        D_800E64D4 = 1;
      }
    }
      D_800E64E4 = r->f20;
      D_800E64E8 = *((f32 *) (&r->f8));
      return 1;

    case 20:
      return 2;

    case 25:
      return (D_800E6984 != 1) && (D_800E6984 != 10);

    case 2:
      if (D_800E4A9C == 6)
    {
      D_800E6518 = 0.0f;
    }
    else
    {
      D_800E6518 = (D_800E651C != 0) ? (0.25f) : (1.0f);
    }
    {
      f32 *pc = &D_800E6514;
      f32 c = *pc;
      f32 g = D_800E6518;
      f32 d;
      if (g < c)
      {
        d = c - g;
        d = c - ((0.05f <= d) ? (0.05f) : (d));
      }
      else
      {
        d = g - c;
        d = c + ((0.05f <= d) ? (0.05f) : (d));
      }
      if (D_800E64DC)
      {
        *pc = d;
      }
      else
      {
        *pc = d;
      }
    }
      if (fabsf(D_800E6514 - D_800E6518) < 0.001f)
    {
      D_800E651C = 0;
    }
      if (((D_800E4A9C != 2) && (func_800CC98C(PC_N64_ARG((s32)pads)) != 0)  /* (N64: pads was still in a0) */) && (p != 0))
    {
      if (D_800E64BC == 2)
      {
        func_800DEE78();
        D_800E64B8 = 1;
        D_800E64BC = 0;
      }
      else
        if (D_800E64BC == 1)
      {
        func_800D2E34();
      }
    }
      if ((((D_800E6984 >= 2) && (D_800E6984 != 10)) && (D_800E6984 != 9)) && (func_8006216C(D_800E4220) == 0))
    {
      v = D_800E655C + 16;
      if (v > 255)
      {
        v = 255;
      }
      D_800E655C = v;
    }
    else
    {
      D_800E655C = ((D_800E655C - 16) < 0) ? (0) : (D_800E655C - 16);
    }
      if (((D_800E6984 >= 2) && (D_800E6984 != 10)) && (D_800E6984 != 9))
    {
      func_800D8100((void *) PC_ADDR(func_800CCB0C()), m);
    }
    else
      if (D_800E6984 == 9)
    {
      func_800D8100(D_800E6980, m);
    }
    else
      if (D_800E6984 == 1)
    {
      func_800D8100(D_800E6780, m);
    }
    else
    {
      func_800D8100(D_800E6580, m);
    }
      return 0;

    case 12:
      if (D_800E64CC > 0)
    {
      PAD *pd = &pads[D_80092CC8];
      if (pd->f14 & 5)
      {
        if ((++D_800E64D8) > D_800E64CC)
        {
          D_800E64D8 = 0;
        }
        D_800E64E0 = 1;
        D_800E651C = 1;
        func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
        return 1;
      }
      if (pd->f14 & 10)
      {
        if ((--D_800E64D8) < 0)
        {
          D_800E64D8 = D_800E64CC;
        }
        D_800E64E0 = -1;
        D_800E651C = 1;
        func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
        case 21:
          return 1;

      }
    }
      break;

    case 13:
      vol = 1.0f;
      func_8005CCE0(25, vol, 0x10000, 64, 32);
      D_800E64BC = m->e[m->f14[idx]].id;
      if (((D_800E64CC == 2) && (D_800E64D4 == 0)) && ((D_800E64BC == 2) || ((D_800E64BC == 1) && (D_800E64C0 == 0))))
    {
      D_800E64D8 = 2;
      D_800E64E0 = 1;
      D_800E651C = 1;
      D_800E64BC = 0;
      func_8005CCE0(16, vol, 0x10000, 64, 0);
      return 0;
    }
      if ((((D_800E64CC == 1) && (D_800E64D0 == 0)) && (D_800E64BC == 2)) && (((u32) (D_80184580 - 4)) < 2))
    {
      D_800E64D8 = 1;
      D_800E64E0 = 1;
      D_800E651C = 1;
      D_800E64BC = 0;
      func_8005CCE0(16, 1.0f, 0x10000, 64, 0);
      break;
    }
      if (D_800E64BC == 3)
    {
      if (D_800E6544 != 0)
      {
        func_8005C8EC(30, 0);
        func_8005C88C(21);
        D_800E6544 = 0;
      }
      D_800E3C70 = 1;
      func_800C9138(((D_80182EA8.f16D8 == 5) || ((D_80182EA8.f16D8 == 11) && (D_80182EA8.f1108 >= 3))) ? (D_800E3D94) : (D_800E3D28), 0);
      D_800E64BC = 0;
    }
    else
      if (D_800E64BC == 4)
    {
      if (D_800E6544 != 0)
      {
        func_8005C8EC(30, 0);
        func_8005C88C(21);
        D_800E6544 = 0;
      }
      D_800E0084 = 1;
      func_800C9138(D_800E1794, 0);
      D_800E64BC = 0;
    }
    else
      if (D_800E6984 == 1)
    {
      D_800E6984 = 2;
    }
      return 0;

    case 8:
      func_800D0FC8();
      if ((D_800E64C4 != 0) || (D_800E64C8 > 0))
    {
      if (D_80184580 == 10)
      {
        func_80066574(&D_80173CC0, D_800B6B6C, 0, 14, -1, 0, 72, 1, 1);
      }
      else
      {
        func_80066574(&D_80173CC0, D_800B6B74, 0, 16, 0, 104, 1, 1);
      }
      if ((D_800E64C4 != 0) && ((D_800E64DC != 2) || (D_80184580 == 10)))
      {
        func_80066574(&D_80173CC0, D_800B6B7C, 0x808080, func_80061894(194), D_800B69D0, 0xFFFFFF, D_800E4438);
      }
      else
        if ((D_800E64C8 > 0) && (D_800E64DC == 2))
      {
        s32 col;
        if (D_800E64C0 == 0)
        {
          col = 0x808080;
          if (D_800E6508 == 0)
          {
            col = func_800CF778(0x808080, 0xFF4040FF);
          }
        }
        else
        {
          col = 0x808080;
        }
        func_80066574(&D_80173CC0, D_800B6B84, col, func_80061894(226), D_800B69D0, D_800E64C8);
      }
    }
      func_8006541C(&D_80173CC0);
    {
      Gfx *g = D_80173CC0++;
      g->w0 = 0xD8380002;
      g->w1 = 0x40;
    }
      break;

    case 7:
      func_800D1454();
      return 0;

    case 10:
      func_800D1A60();
      func_800D1FC8();
      func_800D2638();
      func_800D2518();
      break;

  }

  return 0;
}

