void func_800D4418(s32, s32, s32 *, s32 *, s32 *);
void func_800D44E0(s32 n, s32 i, s32 * P32 oA, s32 * P32 cntA, s32 * P32 listA, s32 * P32 oB, s32 * P32 cntB, s32 * P32 listB, s32 * P32 res)
{
  s32 j;
  s32 k;
  s32 l;
  s32 m;
  *cntA = 0;
  *cntB = 0;
  func_800D4418(n, i * 2, cntA, listA, oA);
  func_800D4418(n, (i * 2) | 1, cntB, listB, oB);
  k = 2;
  j = 3;
  loop1:
  if (i < (n - k))
  {
    k <<= 1;
    if ((--j) > 0)
    {
      goto loop1;
    }
  }

  m = 2;
  l = 3;
  loop2:
  if (m < n)
  {
    if ((--l) >= 0)
    {
      m <<= 1;
      goto loop2;
    }
  }

  *res = j - l;
}

