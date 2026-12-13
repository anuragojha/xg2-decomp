typedef struct 
{
  s32 f0;
  s32 f4;
  s32 f8;
  s32 fC;
  s32 f10;
  u8 pad14[16];
  union 
  {
    s32 w;
    struct
    {
#ifdef TARGET_PC /* the flag word's low half comes first on PC */
      u16 lo;
      u16 hi;
#else
      u16 hi;
      u16 lo;
#endif
    } h;
  } f24;
  u8 pad28[12];
} ME;
typedef s32 (*P32 DistFn)(s32, s32, ME *);
s32 func_800D85E8(ME *);
void func_8005CCE0(s32, f32, s32, s32, s32);
s32 func_800D8A4C(s32, s32, ME *);
s32 func_800D8B54(s32, s32, ME *);
s32 func_800D89C8(s32, s32, ME *);
s32 func_800D8AD0(s32, s32, ME *);
s32 func_800D8D28(s32, s32, ME *);
s32 func_800D8CB8(s32, s32, ME *);
s32 func_800D8C48(s32, s32, ME *);
s32 func_800D8BD8(s32, s32, ME *);
void func_800D8D9C(ME * P32 m, u32 b)
{
  s32 c = func_800D85E8(m);
  ME *cur;
  ME *e;
  ME *best;
  DistFn fn;
  s32 k;
  s32 i;
  s32 bd;
  s32 cx;
  s32 cy;
  s32 d;
  s32 pan;
  if (c <= -1)
  {
    k = 0;
  }
  else
  {
    k = c;
  }
  cur = &m[k];
  if (((b & 0xA00) == 0xA00) || ((b & 0xA0000) == 0xA0000))
  {
    fn = func_800D8A4C;
  }
  else
    if (((b & 0x600) == 0x600) || ((b & 0x60000) == 0x60000))
  {
    fn = func_800D8B54;
  }
  else
    if (((b & 0x900) == 0x900) || ((b & 0x90000) == 0x90000))
  {
    fn = func_800D89C8;
  }
  else
    if (((b & 0x500) == 0x500) || ((b & 0x50000) == 0x50000))
  {
    fn = func_800D8AD0;
  }
  else
    if (b & 0x80800)
  {
    fn = func_800D8D28;
  }
  else
    if (b & 0x40400)
  {
    fn = func_800D8CB8;
  }
  else
    if (b & 0x20200)
  {
    fn = func_800D8C48;
  }
  else
    if (b & 0x10100)
  {
    fn = func_800D8BD8;
  }
  else
  {
    return;
  }
  best = 0;
  bd = 0x7FFFFFFF;
  cx = cur->f4 + (cur->fC / 2);
  cy = cur->f8 + (cur->f10 / 2);
  for (i = 0; m[i].f0 != 0; i++)
  {
    if (!(m[i].f24.w & 3))
    {
      d = PC_FN(fn)(cx, cy, &m[i]);
      if (d < bd)
      {
        best = &m[i];
        bd = d;
      }
    }
  }

  if (best != 0)
  {
    pan = ((best->f4 + (best->fC / 2)) * 63) / 320;
    func_8005CCE0(24, 1.0f, 0x10000, ((((pan + 32) <= 127) ? (pan + 32) : (127)) <= 0) ? (0) : (((pan + 32) <= 127) ? (pan + 32) : (127)), 0);
    cur->f24.h.lo &= ~1;
    best->f24.h.lo |= 1;
  }
}

