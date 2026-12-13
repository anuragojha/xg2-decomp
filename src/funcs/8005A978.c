typedef struct 
{
  s32 f0;
  u32 f4;
  s32 f8;
  s32 fC;
  s32 f10;
  s32 f14;
} DC;
extern u8 D_80190000[];
extern u8 D_8017EFB0[];
extern u8 D_8016DF70[];
extern s32 D_8017CDF8;
void func_8007BA98();
void func_8008E518();
void func_8005A978(DC * P32 c)
{
  u32 n = c->f4;
  DC *new_var;
  int new_var2;
  if (n > 1024)
  {
    n = 1024;
  }
  c->f14 = n;
  new_var2 = 7;
  if (0 != n)
  {
    u8 *b = D_80190000;
    s32 f0;
    n = (n + 7) & (~new_var2);
    func_8007BA98(b + ((1 - c->f8) << 10), (n + 7) & (~new_var2));
    f0 = c->f0;
    func_8008E518(D_8017EFB0, 0, 0, f0, D_80190000 + ((1 - c->f8) << 10), (n + 7) & (~new_var2), D_8016DF70);
    new_var = c;
    D_8017CDF8++;
    new_var->f0 += new_var->f14;
    new_var->f4 -= new_var->f14;
  }
}

