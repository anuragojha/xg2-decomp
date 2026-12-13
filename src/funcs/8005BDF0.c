typedef struct C
{
  struct C *P32 next;
  struct C *P32 prev;
  s32 dev;
  s32 stamp;
  s32 buf;
} C;
typedef struct 
{
  s32 f0;
  C *P32 head;
  C *P32 free;
} H;
typedef struct 
{
  s32 w[6];
} IoMesg;
extern H D_80181E30;
extern s32 D_801816A8;
extern s32 D_800927D8;
extern IoMesg D_8017F448[];
extern u8 D_8017EFC8[];
s32 func_8007D688(s32);
void func_8007DA18(C *);
void func_8007DA48(C *, C *);
void func_8008E518(IoMesg *, s32, s32, s32, s32, s32, void *);
s32 func_8005BDF0(s32 d, s32 len)
{
  s32 dev = d;
  s32 new_var;
  C *c;
  C *prev = 0;
  C *h;
  s32 odd;
  s32 buf;
  s32 end = dev + len;
  for (c = D_80181E30.head; c != 0; c = c->next)
  {
    s32 e = c->dev + 0x300;
    if (dev < c->dev)
    {
      break;
    }
    prev = c;
    if (e >= end)
    {
      c->stamp = D_801816A8;
      return func_8007D688((c->buf + dev) - c->dev);
    }
  }

  c = D_80181E30.free;
  D_80181E30.free = c->next;
  func_8007DA18(c);
  buf = prev != 0;
  if (buf)
  {
    func_8007DA48(c, prev);
  }
  else
  {
    h = D_80181E30.head;
    if (h != 0)
    {
      prev = h;
      D_80181E30.head = c;
      c->next = prev;
      c->prev = 0;
      prev->prev = c;
    }
    else
    {
      D_80181E30.head = c;
      c->next = 0;
      c->prev = 0;
    }
  }
  buf = c->buf;
  odd = dev & 1;
  dev -= odd;
  c->dev = dev;
  c->stamp = D_801816A8;
  func_8008E518(&D_8017F448[D_800927D8++], 0, 0, dev, buf, 0x300, D_8017EFC8);
  return (new_var = func_8007D688(buf)) + odd;
}

