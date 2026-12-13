typedef struct 
{
  s32 time;
  u8 id;
  char name[11];
} REC;
typedef struct 
{
  u8 pad[0x18];
  REC rec[12];
} TRK;
typedef struct 
{
  s32 f0;
  TRK trk[27];
  u8 pad16CC[12];
  s32 mode;
  s32 track;
  s32 cls;
} GG;
typedef struct 
{
  s32 w[4];
} Q16;
typedef struct 
{
  u8 pad0[8];
  s32 f8;
  u8 padC[9];
  char name[15];
  s32 f24;
} DRV;
typedef struct 
{
  u8 pad[688];
  s32 laps[7];
} PS;
typedef struct 
{
  s32 f0;
  DRV *P32 drv;
  PS *P32 ps;
  u8 padC[8];
  s32 f14;
  u8 pad18[8];
  s32 f20;
  u8 pad24[4];
} EN;
extern GG D_80182EA8;
extern Q16 *P32 D_80093350;
extern Q16 D_800E6530;
extern s32 D_80092B8C;
#ifdef TARGET_PC
s32 xg2_cheats_entered(void); /* port/src/menu.cpp: D_80092B8C, or 0 with "Save progress with cheats on" chosen */
#define D_80092B8C xg2_cheats_entered()
#endif
extern s32 D_800E64B0;
extern s32 D_800E6540;
extern EN *P32 D_800E6484;
extern char D_800E6560[];
extern char D_800B6814[];
void func_80065958(char *, char *, s32, s32, s32);
void func_800DFEFC(DRV *, char *, char *, s32);
void func_800CCBE8(s32 save)
{
  s32 best = 0x7FFFFFFF;
  s32 bi = -1;
  s32 lbest = 0x7FFFFFFF;
  s32 li = -1;
  s32 lj = -1;
  s32 i;
  s32 j;
  EN *e;
  TRK *t;
  t = &D_80182EA8.trk[D_80182EA8.track];
  D_800E6530 = *D_80093350;
  if (D_80092B8C != 0)
  {
    return;
  }
  for (i = 0; i < D_800E64B0; i++)
  {
    for (j = 0; j < 7; j++)
    {
      if (D_800E6484[i].ps->laps[j] <= 0)
      {
        break;
      }
      if ((D_800E6484[i].ps->laps[j] < best) && (D_800E6484[i].drv->f24 != 0))
      {
        best = D_800E6484[i].ps->laps[j];
        bi = i;
      }
      if (D_800E6484[i].ps->laps[j] < lbest)
      {
        lbest = D_800E6484[i].ps->laps[j];
        li = i;
        lj = j;
      }
    }

  }

  if (bi >= 0)
  {
    e = &D_800E6484[bi];
    if ((((save != 0) && (e->drv->f24 != 0)) && (e->drv->f8 < 13)) && (best < D_80093350->w[0]))
    {
      if (D_80182EA8.mode != 9)
      {
        e->f14++;
      }
      t->rec[D_80182EA8.cls].time = best;
      t->rec[D_80182EA8.cls].id = e->drv->f8;
      for (j = 0; e->drv->name[j] != 0; j++)
      {
        t->rec[D_80182EA8.cls].name[j] = e->drv->name[j];
      }

      t->rec[D_80182EA8.cls].name[j] = 0;
      func_80065958(D_800E6560, D_800B6814, best / 3600, (best / 60) % 60, ((best % 60) * 100) / 60);
      func_800DFEFC(e->drv, t->rec[D_80182EA8.cls].name, D_800E6560, 1);
      D_800E6540 = 1;
    }
  }
  if (li >= 0)
  {
    D_800E6484[li].f20 = lj;
  }
}

