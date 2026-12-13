typedef struct 
{
  u8 pad[52];
  Vec3f v34;
  Vec3f v40;
} MD;
typedef struct 
{
  u8 pad[24];
  s32 f18;
} PS;
typedef struct 
{
  s16 f0;
  s16 idx;
  s16 n[2];
  Vec3f a[2];
  Vec3f b[2];
  Vec3f c[2];
  Vec3f d[2];
  f32 len[2];
  f32 t[2];
  f32 f78;
  f32 f7C;
  s32 f80;
  u8 pad84[4];
} TP;
typedef struct 
{
  Vec3f p0;
  MD *P32 m;
  Vec3f pos;
  Vec3f f1C;
  Vec3f f28;
  Vec3f f34;
  Vec3f up;
  s32 f4C;
  s32 f50;
  u8 pad54[100];
  Vec3f fB8;
  Vec3f fC4;
  Vec3f fD0;
  Vec3f fDC;
  Vec3f fE8;
  Vec3f fF4;
  Vec3f f100;
  f32 f10C;
  s32 f110;
  PS *P32 f114;
  u8 f118[56];
  u8 f150[56];
  s32 f188;
  u8 pad18C[4];
  u8 f190[264];
  u8 f298[12];
  s32 f2A4;
  s32 f2A8;
  s32 f2AC;
  s32 f2B0[7];
  s32 f2CC;
  s32 f2D0;
  s32 f2D4;
  s32 f2D8;
  s32 f2DC;
  s32 f2E0;
  s32 f2E4;
  s16 f2E8[6];
  s32 f2F4;
  u8 pad2F8[16];
  s32 f308;
  f32 f30C;
  s32 f310;
  s32 f314;
  f32 f318;
  u8 pad31C[4];
  s32 f320;
  s32 f324;
  u8 pad328[12];
  Vec3f f334;
  Vec3f f340;
  s32 f34C;
  s32 f350;
  u8 pad354[60];
  s32 f390;
  u8 pad394[28];
  TP trk;
  s32 f438;
  u8 pad43C[12];
  s32 f448;
  u8 pad44C[4];
  s32 f450;
  s32 f454;
  u8 pad458[4];
  s32 f45C;
  u8 pad460[8];
  u8 f468[56];
  u8 f4A0[56];
  s32 f4D8;
  s32 f4DC;
  s32 f4E0;
  s32 f4E4;
  s32 f4E8;
  s32 f4EC;
  f32 f4F0;
  s32 f4F4;
  u8 pad4F8[32];
  Vec3f f518;
  Vec3f f524;
  Vec3f f530;
  Vec3f f53C;
  s32 f548;
  u8 pad54C[8];
  s32 f554;
  s32 f558;
  s32 f55C;
  u8 pad560[4];
  s32 f564[9];
  s32 f588;
  u8 pad58C[8];
  s16 f594;
  u8 pad596[2];
  s32 f598;
  s32 f59C;
  s32 f5A0;
  s32 f5A4;
  s32 f5A8;
  s32 f5AC;
  s32 f5B0;
  s32 f5B4;
  s32 f5B8;
  s32 f5BC;
  s32 f5C0;
  s32 f5C4;
  u8 pad5C8[52];
  Vec3f f5FC;
  Vec3f f608;
  s32 f614;
  s32 f618;
  s32 f61C;
  u8 pad620[40];
  s32 f648;
  s32 f64C;
  s32 f650;
  u8 pad654[4];
  s32 f658;
} PL;
extern s32 D_80184580;
extern s32 D_8017C958;
f32 sqrtf(f32);
void func_80058294(f32 *, f32, f32, f32, f32, f32, f32);
void func_800576FC(f32 *, Vec3f *, Vec3f *);
void func_8004E594(void *);
void func_8004E5D8(void *);
void func_8004EF78(Vec3f *, TP *, s32);
s32 func_800F1604(TP *, Vec3f *, Vec3f *);
void func_800EEC78(void *, f32, f32, f32, PL *);
s32 func_801114CC(PL *);
s32 func_801304A8(PL *);
void func_8004F2F0(void *);
void func_80056788(f32 *, f32 *, f32 *);
void func_80057B74(f32 *, f32 *, f32 *);
void func_8005252C(PL * P32 a, Vec3f * P32 dir, Vec3f * P32 pos, s32 arg3)
{
  f32 mtx[16];
  Vec3f tv;
  Vec3f v;
  Vec3f o;
  MD *m;
  f32 dx;
  f32 dy;
  f32 dz;
  f32 len;
  s32 i;
  s32 n;
  s32 neg;
  f32 *px;
  f32 *py;
  f32 *pz;
  int new_var;
  m = a->m;
  if (m == 0)
  {
    return;
  }
  func_80058294(mtx, dir->x, dir->y, dir->z, 0.0f, 1.0f, 0.0f);
  v.x = m->v34.x;
  v.y = m->v34.y;
  v.z = m->v34.z;
  func_800576FC(mtx, &v, &o);
  a->pos.x = pos->x + o.x;
  a->pos.y = pos->y + o.y;
  a->pos.z = pos->z + o.z;
  v.x = m->v40.x;
  v.y = m->v40.y;
  v.z = m->v40.z;
  func_800576FC(mtx, &v, &o);
  a->f1C.x = pos->x + o.x;
  a->f1C.y = pos->y + o.y;
  a->f1C.z = pos->z + o.z;
  a->up.x = 0.0f;
  a->up.y = 1.0f;
  a->up.z = 0.0f;
  a->f5FC = a->up;
  a->f608 = a->up;
  dx = a->pos.x - a->f1C.x;
  dy = a->pos.y - a->f1C.y;
  dz = a->pos.z - a->f1C.z;
  a->f4C = 5;
  a->f50 = 0;
  a->fE8.x = 0.0f;
  a->fE8.y = 0.0f;
  a->fE8.z = 0.0f;
  a->fF4.x = dx;
  a->fF4.y = dy;
  a->fF4.z = dz;
  a->f10C = sqrtf(((dx * dx) + (dy * dy)) + (dz * dz));
  a->fF4.x /= a->f10C;
  a->fF4.y /= a->f10C;
  a->fF4.z /= a->f10C;
  a->fB8.x = 0.0f;
  a->fB8.y = 0.0f;
  a->fB8.z = 0.0f;
  a->fC4.x = 0.0f;
  a->fC4.y = 0.0f;
  a->fC4.z = 0.0f;
  a->f28 = a->pos;
  a->f34 = a->f1C;
  a->fD0 = a->fB8;
  a->fDC = a->fC4;
  a->f518 = a->pos;
  a->f524 = a->f1C;
  a->f530 = a->pos;
  a->f53C = a->f1C;
  a->f448 = 0;
  a->p0.x = a->f1C.x + ((a->pos.x - a->f1C.x) * 0.5f);
  a->p0.y = a->f1C.y + ((a->pos.y - a->f1C.y) * 0.5f);
  a->p0.z = a->f1C.z + ((a->pos.z - a->f1C.z) * 0.5f);
  a->f110 = 0;
  a->f188 = 0;
  func_8004E594(a->f190);
  func_8004E5D8(a->f298);
  func_8004EF78(&a->f1C, &a->trk, arg3);
  func_800F1604(&a->trk, &a->f1C, &tv);
  a->f450 = 0;
  a->f454 = -1;
  a->f45C = -1;
  a->f5A4 = 0;
  a->f2F4 = 0;
  func_800EEC78(a->f190, a->f1C.x, a->f1C.y, a->f1C.z, a);
  a->f2DC = 0;
  if (a->f588 == 1)
  {
    n = 6;
  }
  else
  {
    n = D_80184580;
    if (n != 1)
    {
      n = 3;
    }
  }
  new_var = -1;
  a->f2E4 = (a->f2E0 = n);
  if (D_8017C958 != 0)
  {
    a->f64C = 1;
  }
  else
  {
    a->f64C = 0;
  }
  if (D_8017C958 != 0)
  {
    a->f64C = 1;
  }
  else
  {
    a->f64C = 0;
  }
  for (i = 0; i < a->f2E4; i++)
  {
    a->f2E8[i] = -1;
  }

  a->f2A4 = new_var;
  a->f2A8 = 0;
  a->f2AC = -1;
  for (i = 0; i < 7; i++)
  {
    a->f2B0[i] = -1;
  }

  if (D_80184580 == 4)
  {
    a->f2CC = 10800;
  }
  else
  {
    a->f2CC = 0;
  }
  neg = -1;
  px = &a->f334.x;
  py = &a->f334.y;
  pz = &a->f334.z;
  a->f2D0 = 0;
  a->f2D4 = 0;
  a->f2D8 = 0;
  a->f314 = a->f114->f18;
  a->f324 = 60;
  a->f318 = 100.0f;
  a->f320 = 0;
  a->f350 = 0;
  a->f34C = neg;
  a->f30C = 100.0f;
  a->f308 = 0;
  *px = 0.0f;
  *py = 0.0f;
  *pz = 1.0f;
  a->f4E0 = neg;
  if (a->f594 == 0)
  {
    a->f390 = func_801114CC(a);
    a->f310 = func_801304A8(a);
    a->f594 = 1;
  }
  a->f438 = 1;
  a->f4E4 = 0;
  a->f4E8 = 0;
  a->f4EC = 0;
  a->f4F0 = 1.0f;
  a->f4F4 = 0;
  a->f548 = 0;
  a->f558 = 0;
  a->f55C = 0;
  func_8004F2F0(a->f118);
  func_8004F2F0(a->f150);
  func_8004F2F0(a->f468);
  func_8004F2F0(a->f4A0);
  a->f4D8 = 0;
  a->f4DC = 0;
  a->f564[0] = 0;
  a->f564[1] = 0;
  a->f564[2] = 0;
  a->f564[3] = 0;
  a->f564[4] = 0;
  a->f564[5] = 0;
  a->f564[6] = 0;
  a->f564[7] = 0;
  a->f564[8] = 0;
  a->f598 = 0;
  a->f59C = 0;
  a->f5A0 = 0;
  a->f5A8 = 0;
  a->f554 = 0;
  a->f5AC = neg;
  a->f5B0 = neg;
  a->f5B8 = 0;
  a->f5BC = 0;
  a->f5B4 = 0;
  a->f5C0 = 1020;
  a->f5C4 = 0;
  a->f614 = 0;
  *px = a->pos.x - a->f1C.x;
  *py = a->pos.y - a->f1C.y;
  *pz = a->pos.z - a->f1C.z;
  func_80056788(px, py, pz);
  a->f340 = a->f334;
  func_80057B74(&a->f334.x, &a->up.x, &a->f100.x);
  func_80056788(&a->f100.x, &a->f100.y, &a->f100.z);
  a->f618 = 0;
  a->f61C = 0;
  a->f648 = 0;
  a->f650 = 0;
  a->f658 = 0;
}

