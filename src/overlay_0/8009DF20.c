typedef struct 
{
  s32 f0;
  s16 id;
  s16 a;
  u16 b;
  u8 c[4];
  u8 pad0[2];
  s32 f16;
  u8 pad[56];
  s32 x;
  s32 y;
  s32 z;
  u8 pad2[16];
} E;
typedef struct 
{
  s32 f0;
  s32 f4;
  s32 f8;
  s32 f12;
  s32 f16;
  E e[24];
} H;
void func_800A1028(s32, E *, s32);
void func_8009DCB4(E *, u16 *, s32, s32);
void func_800A0F84(s32, E *, s32);
void func_8009DF20(H * P32 h, u16 * P32 req, s32 a2)
{
  s32 i;
  E *e;
  PC_DEFINED(e = 0;)  /* (the third loop tests e before anything sets it; both branches do the same. Clang
                       * deletes a path that tests an unset value: the title screen's effects were never made) */
  for (i = 0; i < 24; i++)
  {
    if ((h->e[i].f0 == 0) && (h->e[i].id == (*req)))
    {
      e = &h->e[i];
      func_800A1028(h->e[i].id, e, 0);
      func_8009DCB4(e, req, a2, h->f12);
      func_800A0F84(*req, e, 0);
      return;
    }
  }

  for (i = 0; i < 24; i++)
  {
    if (((h->e[i].f0 == 0) && (h->e[i].id >= 0)) && (h->e[i].b >= 9))
    {
      e = &h->e[i];
      func_800A1028(*req, e, 1);
      func_8009DCB4(e, req, a2, h->f12);
      func_800A0F84(*req, e, 1);
      return;
    }
  }

  for (i = 0; i < 24; i++)
  {
    if ((h->e[i].f0 == 0) && (h->e[i].id < 0))
    {
      if (e)
      {
        e = &h->e[i];
        func_8009DCB4(e, req, a2, h->f12);
        func_800A0F84(*req, e, 1);
        return;
      }
      else
      {
        e = &h->e[i];
        func_8009DCB4(e, req, a2, h->f12);
        func_800A0F84(*req, e, 1);
        return;
      }
    }
  }

}

