typedef struct 
{
  s32 v;
  u8 pad[17];
  char name[71];
} E92;
typedef struct 
{
  u8 pad[4356];
  s32 f4356;
  u8 pad2[12];
  E92 e[1];
} GG;
extern GG D_80182EA8;
extern s32 D_80092B5C;
extern u8 D_800E6B9C[];
extern u8 D_800B6DA4[];
extern char D_800B6DB4[];
f32 func_8007B5A8(f32);
void func_80066574();
void func_800D52B8(s32 x, s32 y, s32 i, s32 k, s32 oA, s32 cntA, s32 * P32 listA, s32 oB, s32 cntB, s32 * P32 listB)
{
  u32 c0;
  u32 c1;
  s32 a;
  if (i < D_80182EA8.f4356)
  {
    c0 = 0xFF606060;
    if (i < D_80182EA8.e[*listA].v)
    {
      c0 = -1;
    }
    c1 = 0xFF606060;
    if (i < D_80182EA8.e[*listB].v)
    {
      c1 = -1;
    }
    a = 255;
  }
  else
    if (i == D_80182EA8.f4356)
  {
    c0 = (c1 = 0xFFFF);
    a = (func_8007B5A8(D_80092B5C * 0.16666667f) * 127.0f) + 128.0f;
  }
  else
  {
    c1 = 0xFFFFFF;
    c0 = 0xFFFFFF;
    a = 255;
  }
  func_80066574(D_800E6B9C, D_800B6DA4, 0, 10, 12, -1, c0, a, x, y + 10, 52, 28, (cntA == 1) ? (D_80182EA8.e[*listA].name) : (D_800B6DB4), c1, (cntB == 1) ? (D_80182EA8.e[*listB].name) : (D_800B6DB4));
}

