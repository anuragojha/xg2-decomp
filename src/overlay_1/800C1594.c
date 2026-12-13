typedef struct 
{
  u8 pad[4];
  s32 title;
} M;
extern M *P32 D_800E1F6C;
extern M *P32 D_800E1F68;
extern s32 D_800E4A48;
extern s32 D_800E4A4C;
extern s32 D_800E4A50;
extern s32 D_800E4A54;
extern s32 D_800E4A58;
extern s32 D_800E4A5C;
extern s32 D_800E4A60;
extern s32 D_800E4898;
void func_80063E4C(s32);
s32 func_80061894(s32);
u16 func_80065560(s32);
static inline int inline_fn()
{
  return 2;
}

void func_800C1594(void)
{
  M *m;
  s32 d;
  if ((D_800E1F6C != 0) ? (D_800E4A48 == D_800E1F6C->title) : (D_800E4A48 == D_800E1F68->title))
  {
    D_800E4A4C = ((255 - D_800E4A4C) >= 4) ? (D_800E4A4C + 4) : (255);
  }
  else
  {
    D_800E4A50 = D_800E4A48;
    D_800E4A54 = D_800E4A4C;
    D_800E4A48 = (D_800E1F6C != 0) ? (D_800E1F6C->title) : (D_800E1F68->title);
    D_800E4A4C = 0;
    if (D_800E4A48 == 0)
    {
      D_800E4A5C = 0;
    }
    else
    {
      func_80063E4C(16);
      D_800E4A5C = func_80065560(func_80061894(D_800E4A48)) + 32;
    }
    if (D_800E4A50 == 0)
    {
      D_800E4A60 = 1;
      D_800E4A58 = D_800E4A5C;
    }
    else
    {
      D_800E4A60 = D_800E4898;
    }
  }
  if (D_800E4A50 != 0)
  {
    D_800E4A54 = (D_800E4A54 >= 4) ? (D_800E4A54 - 4) : (0);
    if (D_800E4A54 <= 0)
    {
      D_800E4A50 = 0;
    }
  }
  {
    s32 cur = D_800E4A58;
    s32 tgt = D_800E4A5C;
    if (tgt < cur)
    {
      d = cur - tgt;
      D_800E4A58 = (d >= inline_fn()) ? (cur - inline_fn()) : (cur - d);
    }
    else
      if (cur < tgt)
    {
      d = tgt - cur;
      D_800E4A58 = (d >= inline_fn()) ? (cur + inline_fn()) : (cur + d);
    }
  }
}

