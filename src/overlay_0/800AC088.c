extern f64 D_800B39B8;
extern f64 D_800B39C0;
f64 func_800ABF68(f64);
f64 func_800AC088(f64 y, f64 x)
{
  s16 code = 0;
  s32 t;
  f64 w;
  if (x < 0.0)
  {
    code = 2;
  }
  if (y < 0.0)
  {
    code |= 1;
  }
  t = x;
  if (t < 0)
  {
    t = -t;
  }
  if (t < 0.001f)
  {
    if (code & 1)
    {
      return D_800B39B8;
    }
    return 0.0;
  }
  t = y;
  if (t < 0)
  {
    t = -t;
  }
  if (t < 0.001f)
  {
    if (code & 2)
    {
      return D_800B39C0;
    }
    if (code)
    {
      return D_800B39C0 * 3.0;
    }
    else
    {
      return D_800B39C0 * 3.0;
    }
  }
  switch (code)
  {
    default:

    case 0:

    case 1:
      w = 0.0;
      break;

    case 2:
      w = D_800B39B8;
      break;

    case 3:
      w = -D_800B39B8;
      break;

  }

  return (w + func_800ABF68(y / x)) + (D_800B39C0 * 3.0);
}

