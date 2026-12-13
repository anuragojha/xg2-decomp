typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
  s32 d;
} E16;
typedef struct 
{
  u8 pad[8];
  s32 f8;
} Q;
typedef struct 
{
  u8 pad[5880];
  Q *P32 a[8];
} GG;
typedef struct 
{
  u8 pad[28];
  f32 x;
  f32 y;
  f32 z;
  u8 pad2[1336];
  s32 f1376;
} P;
typedef struct 
{
  void *P32 f0;
  void *P32 f4;
  u8 pad[4];
  f32 x;
  f32 y;
  f32 z;
  u8 pad2[4];
  u16 h28;
  u8 pad3[6];
  P *P32 owner;
  f32 a;
  f32 b;
  f32 c;
  u8 b52;
  u8 b53;
  u8 b54;
  u8 b55;
  u8 b56;
  u8 b57;
  u8 pad4[2];
  s32 f60;
  s32 f64;
  f32 f68;
  s32 f72;
  u8 pad5[52];
  E16 e[8];
} O;
extern GG D_80182EA8;
extern s32 D_8016BE38;
extern s32 D_8016BE3C;
extern s32 D_8016BE40;
extern s32 D_80173C28;
extern s32 D_80184580;
extern s32 D_8017C958;
s32 func_800ABD7C(s32);
O *P32 func_800978BC(s32);
void func_80137D64();
void func_80138620();
void func_80137A00(P * P32 p, f32 a, f32 b, f32 c, s32 a4, s32 a5, s32 a6, s32 a7)
{
  O *o;
  s32 i;
  D_8016BE38 = func_800ABD7C(0x1004A);
  D_8016BE3C = func_800ABD7C(0x1004B);
  D_8016BE40 = func_800ABD7C(0x1004C);
  o = func_800978BC(256);
  if (o != 0)
  {
    o->f0 = func_80137D64;
    o->f4 = func_80138620;
    o->h28 |= 1;
    o->x = p->x;
    o->y = p->y;
    o->z = p->z;
    o->owner = p;
    o->a = a;
    o->b = b;
    o->c = c;
    o->b55 = a4;
    o->b52 = a5;
    i = a7;
    o->b53 = a6;
    o->b54 = i;
    for (i = 7; i > (-1); i--)
    {
      o->e[i].d = -1;
    }

    o->b57 = 0;
    o->f60 = 0;
    o->f64 = 0;
    if (a4 != 0)
    {
      o->f68 = 1.0f;
    }
    else
    {
      o->f68 = 0;
    }
    o->f72 = -1;
    {
      s32 k = p->f1376;
      if ((k >= D_80173C28) && (D_80184580 != 14))
      {
        o->b56 = 0;
        return;
      }
      if (D_8017C958 != 0)
      {
        o->b56 = 0;
        return;
      }
      {
        s32 t = D_80182EA8.a[k]->f8;
        if ((((t == 2) || (t == 4)) || (t == 10)) || (t == 12))
        {
          o->b56 = 1;
        }
        else
        {
          o->b56 = 0;
        }
      }
    }
  }
}

