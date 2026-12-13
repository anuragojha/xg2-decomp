/* CC_FLAGS: -fforce-addr */
/* from permuter job 800521BC, output-1005-1 */

typedef struct 
{
  u32 w0;
  u32 w1;
} Gfx;
typedef struct ND
{
  struct ND *P32 next;
  u8 pad4[0x80];
  struct RS *P32 f84;
} ND;
typedef struct RS
{
  u8 pad0[8];
  s32 f8;
} RS;
extern s32 D_8017CCBC;
extern RS *P32 D_8017CCB8;
extern Gfx *P32 D_801786A8;
extern Gfx *P32 D_80174BE8;
extern Gfx *P32 D_80173D0C;
extern Gfx *P32 D_80178698;
extern ND *P32 D_80174BF8;
extern void *P32 D_8004B9C8[];
extern u8 D_80091FF8[];
extern u8 D_80091FD8[];
s32 func_8004D380(void);
void *P32 func_8004D434(s32);
void *P32 func_800503F8(s32, void *, RS *P32 *, s32);
void func_80050260(s32);
void func_800521BC(s32 idx)
{
  Gfx *g;
  Gfx *start;
  ND *n;
  ND *prev;
  void *r;
  D_8017CCBC = func_8004D380();
  g = (Gfx *) PC_ADDR(func_8004D380());
  start = g;
  D_801786A8 = g;
  {
    Gfx *p = g++;
    p->w0 = 0xFD100000;
    p->w1 = (u32) D_80091FF8;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xF5100080;
    p->w1 = 0x07014050;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xE6000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xF3000000;
    p->w1 = 0x070FF400;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xE7000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xF5000480;
    p->w1 = 0x01114050;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xF2000000;
    p->w1 = 0x0107C07C;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xFD100000;
    p->w1 = (u32) D_80091FD8;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xE8000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xF5000110;
    p->w1 = 0x07000000;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xE6000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xF0000000;
    p->w1 = 0x0703C000;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xE7000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xFC117E04;
    p->w1 = 0xFFFFF3F8;
  }
  D_80174BE8 = g;
  {
    Gfx *p = g++;
    p->w0 = 0xF2000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xF2000000;
    p->w1 = 0x01000000;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xDF000000;
    p->w1 = 0;
  }
  D_80173D0C = g;
  {
    Gfx *p = g++;
    p->w0 = 0xF2000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xDF000000;
    p->w1 = 0;
  }
  D_80178698 = g;
  {
    Gfx *p = g++;
    p->w0 = 0xF2000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xFB000000;
    p->w1 = 0;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xFC127E0C;
    p->w1 = 0xFFFFF3F8;
  }
  {
    Gfx *p = g++;
    p->w0 = 0xDF000000;
    p->w1 = 0;
  }
  func_8004D434(((u8 *) g) - ((u8 *) start));
  r = D_8004B9C8[idx];
  n = func_8004D434(136);
  n->next = 0;
  D_80174BF8 = n;
  r = func_800503F8(idx, r, &n->f84, 1);
  while (r != 0)
  {
    prev = n;
    n = func_8004D434(136);
    n->next = 0;
    prev->next = n;
    r = func_800503F8(idx, r, &n->f84, 0);
  }

  D_8017CCB8 = D_80174BF8->f84;
  func_80050260(D_8017CCB8->f8);
  D_8017CCBC = func_8004D380() - D_8017CCBC;
}

