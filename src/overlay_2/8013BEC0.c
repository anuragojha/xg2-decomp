typedef struct 
{
  s16 f0;
  s16 idx;
  s16 f4;
  s16 f6;
  Vec3f a[2];
  Vec3f b[2];
  Vec3f c[2];
  Vec3f d[2];
  u8 pad68[0x20];
} TP;
typedef struct 
{
  u8 pad0[0x1C];
  TP trk;
  f32 x;
  f32 y;
  f32 z;
  Vec3f c;
  Vec3f nb;
  Vec3f v;
  u8 padD4[0x34];
} PK;
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  u8 padC[4];
  Vec3f e0;
  Vec3f e1;
  Vec3f e0b;
  Vec3f e1b;
  Vec3f n;
  u8 pad4C[0x6C];
  Vec3f vB8;
  Vec3f vC4;
  Vec3f vD0;
  Vec3f vDC;
  u8 padE8[0xC];
  Vec3f dF4;
  Vec3f cr;
  u8 pad10C[0x228];
  Vec3f dir;
  Vec3f dir2;
  u8 pad34C[0x4C];
  Vec3f vel;
  u8 pad3A4[0xC];
  TP trk;
  u8 pad438[0x120];
  s32 f558;
  u8 pad55C[0x2C];
  s32 f588;
  u8 pad58C[0xDC];
} PR;
extern PK *P32 D_8016BE48;
extern PR D_80170880[];
void func_80057B74(Vec3f *, Vec3f *, Vec3f *);
static inline PR *as_pr(PR *arg0)
{
  return arg0;
}

void func_8013BEC0(s32 n)
{
  PR *p = &D_80170880[n + 1];
  PK *k = &D_8016BE48[n];
  PK *pk;
  p->x = k->x;
  p->y = k->y;
  p->z = k->z;
  (&p->e0)->x = k->x + (k->c.x * 16.0f);
  p->e0.y = k->y + (k->c.y * 16.0f);
  p->e0.z = k->z + (k->c.z * 16.0f);
  p->e1.x = k->x - (k->c.x * 16.0f);
  as_pr(p)->e1.y = k->y - (k->c.y * 16.0f);
  p->e1.z = k->z - (k->c.z * 16.0f);
  p->e0b = p->e0;
  p->e1b = p->e1;
  p->n = k->nb;
  p->dF4 = k->c;
  p->vel = k->v;
  p->vB8 = k->v;
  p->vC4 = k->v;
  p->vD0 = k->v;
  p->vDC = k->v;
  func_80057B74(&k->c, &k->nb, &p->cr);
  p->dir = k->c;
  p->dir2 = k->c;
  p->trk = (*(pk = &D_8016BE48[n])).trk;
  p->f588 = 2;
  D_80170880[n + 1].f558 = 0;
}

