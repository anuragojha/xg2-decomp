typedef struct 
{
  s16 x;
  s16 y;
  s16 z;
  s16 w;
} QT;
typedef struct 
{
  u8 pad0[0xC];
  s32 x;
  s32 y;
  s32 z;
  s16 n;
  u8 pad1A[2];
  QT q[1];
} AN;
static inline s16 inline_fn(QT *arg0)
{
  return arg0->w;
}

void func_800AFB94(AN * P32 a, AN * P32 b, s32 t, AN * P32 o)
{
  s32 n = a->n;
  QT *qa;
  QT *qb;
  s16 new_var;
  QT *qo;
  o->x = a->x + ((s32) ((((s64) (b->x - a->x)) * t) >> 16));
  o->y = a->y + ((s32) ((((s64) (b->y - a->y)) * t) >> 16));
  qa = a->q;
  qb = b->q;
  qo = o->q;
  o->z = a->z + ((s32) ((((s64) (b->z - a->z)) * t) >> 16));
  o->n = n;
  for (; n != 0; n--, qa++, qb++, qo++)
  {
    if ((inline_fn(qa) == 0x1000) && (inline_fn(qb) == inline_fn(qa)))
    {
      qo->w = inline_fn(qb);
      qo->x = 0;
      qo->y = 0;
      qo->z = 0;
    }
    else
      if ((((u32) qa->w) >> 31) != (((u32) qb->w) >> 31))
    {
      qo->x = ((s32) ((((s64) ((-qb->x) - qa->x)) * t) >> 16)) + qa->x;
      new_var = qa->y;
      qo->y = ((s32) ((((s64) ((-qb->y) - new_var)) * t) >> 16)) + qa->y;
      qo->z = ((s32) ((((s64) ((-qb->z) - qa->z)) * t) >> 16)) + qa->z;
      qo->w = ((s32) ((((s64) ((-qb->w) - qa->w)) * t) >> 16)) + qa->w;
    }
    else
    {
      qo->x = ((s32) ((((s64) (qb->x - qa->x)) * t) >> 16)) + qa->x;
      qo->y = ((s32) ((((s64) (qb->y - qa->y)) * t) >> 16)) + qa->y;
      qo->z = ((s32) ((((s64) (qb->z - qa->z)) * t) >> 16)) + qa->z;
      qo->w = ((s32) ((((s64) (qb->w - qa->w)) * t) >> 16)) + qa->w;
    }
  }

}

