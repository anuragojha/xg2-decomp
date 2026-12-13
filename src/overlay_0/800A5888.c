typedef struct 
{
  u32 w0;
  u32 w1;
} Gfx;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3;
typedef struct 
{
  u8 pad0[4];
  s16 f4;
  u8 pad6[0xE];
  f32 f14;
  V3 f18;
  V3 f24;
  V3 f30;
} OB;
typedef struct 
{
  void *P32 dl[3];
  u8 padC[0x28];
  f32 a[3];
  f32 b[3];
  u8 pad4C[0x54 - 0x4C];
  V3 f54;
  V3 f60;
} MD;
typedef struct PS
{
  void (*P32 fn)(struct PS *, s32);
  void (*P32 f4)(void *, struct PS *, s32);
  u8 pad8[4];
  V3 fC;
  Gfx *P32 f18;
  u8 pad1C[0x28 - 0x1C];
  f32 f28;
  f32 f2C;
  f32 f30;
  V3 f34;
  u8 pad40[8];
  u8 f48[3];
} PS;
typedef struct 
{
  u8 pad0[0xA];
  u8 r;
  u8 g;
  u8 b;
  u8 padD[0x14 - 0xD];
  f32 f14;
  u8 pad18[0x3C - 0x18];
  f32 f3C;
  u8 pad40[0x58 - 0x40];
  PS *P32 f58;
  s32 f5C;
} EF;
extern Gfx *P32 D_80173CC0;
extern OB *P32 D_8018D644;
extern V3 D_8018D648;
extern MD *P32 D_801822E0[];
extern s32 D_800B3320;
extern void *P32 D_8018D618;
extern void *P32 D_8018D614;
extern s32 D_8018D62C;
extern s32 D_80091E74;
extern s32 D_80091E70;
extern s32 D_800B2A20;
extern PS *P32 D_8018D628;
extern void *P32 D_8018D610;
void func_8009F020(f32, f32, f32, f32, f32, f32, f32 *, f32 *, f32 *);
void func_800A2764(OB *, f32, f32, f32, f32, s32, s32, s32, s32);
void func_800A5888(EF * P32 e)
{
  V3 a;
  V3 b;
  V3 c;
  V3 o;
  V3 save;
  PS *ps;
  MD *md;
  OB *m;
  OB *n;
  s32 alpha;
  f32 ss;
  f32 t;
  m = D_8018D644;
  ps = e->f58;
  if ((m == 0) || (e->f14 <= 1.001f))
  {
    return;
  }
  ss = m->f14;
  save.x = m->f18.x;
  save.y = m->f18.y;
  save.z = m->f18.z;
  m->f18.x = D_8018D648.x;
  m->f18.y = D_8018D648.y;
  m->f18.z = D_8018D648.z;
  if (m->f4 == 39)
  {
    md = D_801822E0[0];
    m->f14 = 1.0f;
  }
  else
    if (m->f4 == 36)
  {
    md = D_801822E0[0];
    m->f24.x = -m->f24.x;
    m->f14 = 7.0f;
    m->f24.y = -m->f24.y;
    m->f24.z = -m->f24.z;
  }
  else
    if (m->f4 == 13)
  {
    md = D_801822E0[D_800B3320];
  }
  else
  {
    md = D_801822E0[m->f4 - 14];
  }
  a = md->f54;
  b = md->f60;
  a.x -= (md->a[0] + md->b[0]) * 0.5f;
  a.y -= (md->a[1] + md->b[1]) * 0.5f;
  a.z -= (md->a[2] + md->b[2]) * 0.5f;
  b.x -= (md->a[0] + md->b[0]) * 0.5f;
  b.y -= (md->a[1] + md->b[1]) * 0.5f;
  b.z -= (md->a[2] + md->b[2]) * 0.5f;
  if (D_8018D644->f4 == 36)
  {
    a.y -= 8.0f;
    b.y -= 8.0f;
    a.z -= 12.0f;
    b.z -= 12.0f;
  }
  if (0.0f < e->f3C)
  {
    {
      Gfx *_g = (Gfx *) (D_80173CC0++);
      _g->w0 = 0xDA380000 | 7;
      _g->w1 = (u32) D_8018D618;
    }
    ;
    ps->f48[0] = e->r;
    ps->f48[1] = e->g;
    ps->f48[2] = e->b;
    ps->f28 = D_8018D644->f14 * 0.125f;
    ps->f2C = (D_8018D644->f14 * e->f3C) * 0.0625f;
    ps->f30 = D_8018D644->f14 * 0.125f;
    ps->f34.x = -D_8018D644->f24.x;
    ps->f34.y = -D_8018D644->f24.z;
    ps->f34.z = -D_8018D644->f24.y;
    if (D_8018D62C < D_80091E74)
    {
      do
      {
        PC_FN(D_8018D628->fn)(D_8018D628, 0);
        if ((++D_8018D62C) < (D_80091E74 - 5))
        {
          D_8018D62C = D_80091E74;
        }
      }
      while (D_8018D62C < D_80091E74);
      PC_FN(D_8018D628->f4)(D_8018D610, D_8018D628, D_80091E70);
    }
    while (e->f5C < D_80091E74)
    {
      PC_FN(e->f58->fn)(e->f58, 0);
      if ((++e->f5C) < (D_80091E74 - 5))
      {
        e->f5C = D_80091E74;
      }
    }

    for (alpha = 0; alpha < 2; alpha++)
    {
      if (alpha != 0)
      {
        c = a;
      }
      else
      {
        c = b;
      }
      e->f58->fC.x = -D_8018D644->f18.x;
      e->f58->fC.y = -D_8018D644->f18.z;
      e->f58->fC.z = -D_8018D644->f18.y;
      e->f58->fC.x += (D_8018D644->f24.x * c.z) * D_8018D644->f14;
      e->f58->fC.y += (D_8018D644->f24.z * c.z) * D_8018D644->f14;
      e->f58->fC.z += (D_8018D644->f24.y * c.z) * D_8018D644->f14;
      e->f58->fC.x += (D_8018D644->f30.x * c.y) * D_8018D644->f14;
      e->f58->fC.y += (D_8018D644->f30.z * c.y) * D_8018D644->f14;
      e->f58->fC.z += (D_8018D644->f30.y * c.y) * D_8018D644->f14;
      func_8009F020(D_8018D644->f24.x, D_8018D644->f24.y, D_8018D644->f24.z, D_8018D644->f30.x, D_8018D644->f30.y, D_8018D644->f30.z, &o.x, &o.y, &o.z);
      e->f58->fC.x += (o.x * c.x) * D_8018D644->f14;
      e->f58->fC.y += (o.z * c.x) * D_8018D644->f14;
      e->f58->fC.z += (o.y * c.x) * D_8018D644->f14;
      D_800B2A20 = 1;
      PC_FN(e->f58->f4)(D_8018D610, e->f58, D_80091E70);
      {
        Gfx *_g = (Gfx *) (D_80173CC0++);
        _g->w0 = 0xDE000000;
        _g->w1 = (u32) e->f58->f18;
      }
      ;
      D_800B2A20 = 0;
    }

    {
      Gfx *_g = (Gfx *) (D_80173CC0++);
      _g->w0 = 0xDA380000 | 7;
      _g->w1 = (u32) D_8018D614;
    }
    ;
  }
  t = e->f14 - 1.0f;
  alpha = ((((t * 255.0f) < 255.0f) ? (t * 255.0f) : (255.0f)) <= 0.0f) ? (0) : ((s32) (((t * 255.0f) < 255.0f) ? (t * 255.0f) : (255.0f)));
  func_800A2764(D_8018D644, a.x, b.y, b.z, 0.6f, e->r, e->g, e->b, alpha);
  func_800A2764(D_8018D644, b.x, b.y, b.z, 0.6f, e->r, e->g, e->b, alpha);
  n = D_8018D644;
  n->f14 = ss;
  n->f18.x = save.x;
  n->f18.y = save.y;
  n->f18.z = save.z;
  if (n->f4 == 36)
  {
    n->f24.x = -n->f24.x;
    n->f24.y = -n->f24.y;
    n->f24.z = -n->f24.z;
  }
}

