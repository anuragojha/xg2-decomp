typedef struct 
{
  u16 pad;
  u16 n;
  u8 *P32 p;
} L3;
typedef struct 
{
  u8 pad[4];
  u16 n;
  u16 pad2;
  L3 *P32 p;
} L2;
typedef struct 
{
  u16 n;
  u16 pad;
  L2 *P32 p;
} L1;
extern u32 D_8004B650;
extern u32 D_8004B654;
extern L1 *P32 D_801823E8;
L1 *P32 func_8004D4A8();
void func_8004D138();
void func_80063C08();
void func_80063CD8(void)
{
  u32 i = D_8004B654;
  u32 j = D_8004B650;
  u32 k;
  L1 *h;
  D_801823E8 = func_8004D4A8(i);
  func_8004D138(j, D_801823E8, i);
  D_801823E8->p = (L2 *) (((u8 *) D_801823E8) + ((s32) D_801823E8->p));
  ;
  for (i = 0; i < D_801823E8->n; i++)
  {
    L2 *b = &D_801823E8->p[i];
    b->p = (L3 *) (((u8 *) D_801823E8) + ((s32) b->p));
    for (j = 0; j < b->n; j++)
    {
      L3 *c = &b->p[j];
      c->p = ((u8 *) D_801823E8) + ((s32) c->p);
      for (k = 0; k < c->n; k++)
      {
        L3 *d = &((L3 *) c->p)[k];
        d->p = ((u8 *) D_801823E8) + ((s32) d->p);
      }

    }

  }

  func_80063C08();
}

