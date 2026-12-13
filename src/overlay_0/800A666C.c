typedef struct 
{
  s32 snd;
  u32 id;
  u8 flags;
  u8 minp;
  u8 fA;
  u8 fB;
  u8 padC[8];
} TD;
typedef struct 
{
  s16 type;
  u8 pad2[0x12];
  f32 f14;
  f32 f18;
  f32 f1C;
  u8 pad20[0x48];
} PT;
typedef struct MI_
{
  u8 pad0[0x10];
  u32 n;
  u8 pad14[4];
  PT part[26];
  u8 padAC8_[(0xAC8 - 0x18) - (26 * 0x68)];
  TD *P32 def;
  s32 snd;
  s32 fAD0;
  s32 fAD4;
  s32 fAD8;
  s32 fADC;
  u32 fAE0;
  f32 ax;
  f32 ay;
  f32 az;
  struct MI_ *P32 next;
  u8 padAF4[4];
} MI;
extern MI *P32 D_8018D73C;
extern TD D_800B3348[13];
extern s32 D_80091FD0;
extern s32 D_8017C950;
MI *P32 func_8004D4A8(s32);
void func_8009F528(u32 id);
s32 func_800ABD7C(s32);
void func_8009DC54(MI *);
void func_8009E098(s32, MI *);
void func_800A666C(u32 id)
{
  s32 i;
  u32 j;
  MI *m;
  TD *e;
  D_8018D73C = 0;
  if (id >= 19)
  {
    return;
  }
  func_8009F528(id);
  for (i = 0; i < 13; i++)
  {
    e = &D_800B3348[i];
    if (((e->id == id) && (e->flags & D_80091FD0)) && (e->minp >= D_8017C950))
    {
      m = func_8004D4A8(0xAF8);
      m->def = e;
      m->fAD0 = e->fB == 1;
      m->fAD4 = 0xFFFF0000;
      m->fAD8 = 0xFFFF0000;
      m->fADC = -1;
      m->snd = func_800ABD7C(m->def->snd);
      func_8009DC54(m);
      func_8009E098(m->snd, m);
      for (j = 0; j < m->n; j++)
      {
        if (m->part[j].type == 12)
        {
          m->ax = m->part[j].f14 * 16.0f;
          m->ay = m->part[j].f1C * 16.0f;
          m->az = m->part[j].f18 * 16.0f;
          break;
        }
      }

      if (j >= m->n)
      {
        m->ax = 0.0f;
        m->ay = 0.0f;
        m->az = 0.0f;
      }
      m->fAE0 = 0;
      for (j = 0; j < m->n; j++)
      {
        if (m->part[j].type >= 13)
        {
          if (e->minp || id)
          {
            m->fAE0 = j;
            break;
          }
          else
          {
            m->fAE0 = j;
            break;
          }
        }
      }

      m->next = D_8018D73C;
      D_8018D73C = m;
    }
  }

}

