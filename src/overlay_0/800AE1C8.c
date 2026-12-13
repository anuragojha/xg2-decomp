typedef struct 
{
  s32 f0;
  s32 f4;
  s32 off;
  u32 type;
  s32 size;
  s32 csize;
} AH;
typedef struct 
{
  s16 m[3][3];
  s16 pad;
  s32 t[3];
} MS;
extern s32 D_8004B6F8;
extern void *P32 D_8018F270;
extern MS D_8018F2D0;
void *P32 func_8004D4A8(s32);
void func_8005AB80(s32, s32, void *);
void func_8005AC70(s32, void *, s32, s32);
void func_8005B224(s32, void *, s32);
void func_8007B878(f32 *, f32, f32, f32, f32, f32, f32, f32);
void func_800AEDD4();
void func_800AE1C8(void)
{
  AH h;
  f32 m[4][4];
  s32 i;
  s32 j;
  void *p;
  func_8005AB80(D_8004B6F8, 24, &h);
  D_8018F270 = (p = func_8004D4A8(h.size));
  switch (h.type)
  {
    case 0x434F5059:
      func_8005AB80(D_8004B6F8 + h.off, h.size, p);
      break;

    case 0x4C5A5353:
      func_8005AC70(D_8004B6F8 + h.off, p, h.size, h.csize);
      break;

    case 0x4C485546:
      func_8005B224(D_8004B6F8 + h.off, p, h.size);
      break;

  }

  PC_HOOK(xg2_convert_anim_table((u8 *)p, h.size));
  func_8007B878(&m[0][0], 180.0f, 0.0f, 0.0f, 0.0295f, 0.0f, 0.0f, 0.0f);
  for (i = 0; i < 3; i++)
  {
    for (j = 0; j < 3; j++)
    {
      D_8018F2D0.m[i][j] = m[i][j] * 4096.0f;
    }

    D_8018F2D0.t[i] = m[3][i] * 4096.0f;
  }

  func_800AEDD4();
}

