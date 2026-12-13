typedef struct 
{
  s32 f0;
  s32 f4;
  s32 f8;
  s32 f12;
  s32 f16;
  s32 f20;
  u8 pad[20];
} E44;
typedef struct 
{
  E44 e[8];
  s32 f352;
} GG;
typedef struct 
{
  s32 v;
  u8 pad[40];
} F44;
typedef struct 
{
  u8 pad[908];
  F44 f[16];
} GH;
typedef struct 
{
  void *P32 fn;
  s32 f4;
  s32 f8;
  s32 f12;
  u8 pad[12];
  s32 f28;
  u8 pad2[20];
} M;
extern GG D_801887D0;
extern GH D_801887D0_h;
extern M D_800E4234[];
extern s32 D_800E6E30;
extern s32 D_80092CC4;
extern s32 D_800E4408;
extern s32 D_800E440C;
extern s32 D_800E4410;
extern s32 D_800E6E2C;
extern u16 D_800E6E28;
s32 func_80061884();
void func_80063E4C();
void *P32 func_80061894();
u16 func_80065560();
void func_800D867C();
void func_800D8620();
void func_80071200();
u16 func_80063B0C();
void func_800DC0BC(s32 a)
{
  GG *g = &D_801887D0;
  E44 *e = &g->e[g->f352];
  s32 de;
  s32 fr;
  s32 id;
  s32 i;
  de = func_80061884() == 0x64654445;
  fr = func_80061884() == 0x66724652;
  D_800E6E30 = D_80092CC4;
  D_80092CC4 = e->f4;
  for (i = 15; i >= 0; i--)
  {
    ((GH *) g)->f[i].v = 0;
  }

  func_80063E4C(16);
  D_800E4234[6].f12 = func_80065560(func_80061894(D_800E4234[6].f28));
  D_800E4234[7].f12 = func_80065560(func_80061894(D_800E4234[7].f28));
  D_800E4234[6].f4 = (de) ? (28) : (32);
  D_800E4234[7].f4 = (D_800E4234[6].f4 + D_800E4234[6].f12) + ((de) ? (10) : ((fr) ? (12) : (16)));
  func_800D867C(D_800E4234, a);
  func_800D8620(D_800E4234, 7);
  D_800E4408 = 0;
  D_800E440C = 16;
  id = e->f4;
  D_800E4410 = id;
  func_80071200(a, id);
  D_800E6E28 = func_80063B0C(105);
  D_800E6E2C = 0;
}

