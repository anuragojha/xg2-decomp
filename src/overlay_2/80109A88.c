typedef struct 
{
  s16 f0;
  s16 idx;
  s16 nx[2];
  Vec3f a[2];
  Vec3f b[2];
  f32 c[2][3];
  u8 pad50[0x38];
} TP;
typedef struct 
{
  u8 pad0[0x334];
  f32 dir[3];
  u8 pad340[0x70];
  TP trk;
  u8 pad438[0x128];
  s32 f560;
  u8 pad564[0x10];
  s32 f574;
} PR;
extern s32 D_80091E74;
extern s32 D_80158A20;
extern s32 D_80168EC8[];
extern u8 D_80173CC0[];
extern u8 D_801822B0[];
extern char D_800E7BF0[];
f32 func_8007B5A8(f32);
void func_80065224(void *);
int func_80063F18(s32);
void func_80066574();
void func_80065274(void *);
#ifdef TARGET_PC
s32 xg2_wrong_way_hidden(void);
#endif
void func_80109A88(PR * P32 p, s32 x, s32 y)
{
  s32 n = p->f560;
  s32 w;
  s32 k;
  s32 s;
  s32 a;
  f32 *d;
  f32 *c;
  if (n >= 4)
  {
    return;
  }
  if (D_80091E74 < 780)
  {
    D_80168EC8[n] = 0;
  }
  w = p->f574 == 0;
  for (k = 0; k < 2; k++)
  {
    if ((p->trk.nx[k] != (-1)) && ((d = p->dir, c = (f32 *) ((((u8 *) p) + (k * 12)) + 1000), (((d[0] * c[0]) + (d[1] * c[1])) + (d[2] * c[2])) >= 0.0f)))
    {
      w = 0;
    }
  }

  if (w != 0)
  {
    a = D_80168EC8[n] + 24;
    if (a >= 256)
    {
      a = 255;
    }
    D_80168EC8[n] = a;
  }
  else
  {
    s32 b = D_80168EC8[n] - 16;
    if (b < 0)
    {
      b = 0;
    }
    D_80168EC8[n] = b;
  }
  if (D_80168EC8[n] >= 9)
  {
    s = (func_8007B5A8(D_80091E74 * 0.125f) * 96.0f) + 159.0f;
    s = (s * D_80168EC8[n]) / 255;
    s = (s * D_80158A20) / 255;
#ifdef TARGET_PC
    if (xg2_wrong_way_hidden()) s = 0; /* Graphics > Hide "Wrong way" (port/src/menu.cpp): not drawn, all else as ever */
#endif
    if (s >= 9)
    {
      func_80065224(D_80173CC0);
      func_80063F18(0);
      func_80066574(D_80173CC0, D_800E7BF0, 0, 20, 0x4040FF, s, x, y, 1, 1, D_801822B0);
      func_80065274(D_80173CC0);
    }
  }
}

