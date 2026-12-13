typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3;
typedef struct 
{
  s16 f0;
  s16 idx;
  s16 h[2];
  V3 p[2];
  V3 q[2];
  V3 n[2];
  V3 t[2];
  V3 r0;
  f32 f74;
  f32 f78;
  f32 f7C;
  s32 f80;
  s32 f84;
} PS;
typedef struct 
{
  u8 pad0[0x34];
  void *P32 f34;
} CL;
typedef struct 
{
  u8 pad0[0x324];
  s32 f324;
  u8 pad328[0x3B0 - 0x328];
  PS ps;
} RC;
typedef struct 
{
  u8 pad0[0x298];
  V3 pos;
  u8 pad2A4[0x2B0 - 0x2A4];
  void *P32 f2B0;
  void *P32 f2B4;
} OB;
typedef struct 
{
  u8 pad0[0x188];
  s32 f188;
  s32 f18C;
  s32 f190;
  s32 f194;
  V3 f198;
  V3 f1A4;
  V3 vel;
  V3 f1BC;
  V3 f1C8;
  V3 f1D4;
  V3 f1E0;
  V3 f1EC;
  V3 f1F8;
  void *P32 f204;
  f32 f208;
  f32 f20C;
  s32 f210;
  s32 f214;
  s32 f218;
  s32 f21C;
  s32 f220;
} WP;
OB *P32 func_800FF954(s32);
void func_80139F24(OB *);
void func_8013A6A8(OB *);
void func_800F1604(PS *, V3 *, V3 *);
void func_80056788(f32 *, f32 *, f32 *);
void func_800FDA98(V3 *, V3 *, s32, CL *);
void func_8004E594(WP *);
void func_800F1B64(WP *, PS *);
void func_8009B718(RC *, OB *, s32);
void func_8005E004(RC *, s32);
f32 sqrtf(f32);
static inline float inline_fn(f32 arg0, f32 arg1)
{
  return arg0 * arg1;
}

OB *P32 func_80139840(RC * P32 r, V3 * P32 pos)
{
  PS s;
  CL col;
  V3 a;
  V3 b;
  V3 c;
  f32 unused[16];
  OB *o;
  WP *w;
  s32 i;
  f32 k;
  f32 lo;
  f32 hi;
  f32 zero;
  f32 da;
  f32 db;
  f32 dc;
  o = func_800FF954(r->f324);
  if (o == 0)
  {
    return 0;
  }
  w = (WP *) o;
  o->f2B0 = func_80139F24;
  o->f2B4 = func_8013A6A8;
  o->pos.x = pos->x;
  o->pos.y = pos->y;
  o->pos.z = pos->z;
  s = r->ps;
  w->f188 = s.idx;
  w->f18C = s.h[0];
  w->f190 = s.h[1];
  w->f194 = (u16) s.f80;
  w->vel = s.q[s.idx];
  w->f1BC.x = -s.q[s.idx].x;
  w->f1BC.y = -s.q[s.idx].y;
  w->f1BC.z = -s.q[s.idx].z;
  w->f1C8 = s.n[s.idx];
  k = -100.0f;
  a = s.p[s.idx];
  for (i = 0; i < 10; i++)
  {
    b = s.n[s.idx];
    b.x *= k;
    b.y *= k;
    b.z *= k;
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    func_800F1604(&s, &a, &c);
    a = s.p[s.idx];
  }

  lo = -s.f78;
  hi = s.f7C;
  func_80056788(&c.x, &c.y, &c.z);
  zero = 0.0f;
  c.x *= -zero;
  c.y *= -zero;
  c.z *= -zero;
  w->f1D4.x = c.x + (a.x + inline_fn(s.t[s.idx].x, hi));
  w->f1D4.y = c.y + (a.y + inline_fn(s.t[s.idx].y, hi));
  w->f1D4.z = c.z + (a.z + inline_fn(s.t[s.idx].z, hi));
  w->f1E0.x = c.x + (a.x + inline_fn(s.t[s.idx].x, lo));
  w->f1E0.y = c.y + (a.y + inline_fn(s.t[s.idx].y, lo));
  w->f1E0.z = c.z + (a.z + inline_fn(s.t[s.idx].z, lo));
  a.x = pos->x - w->f1D4.x;
  da = inline_fn(a.x, a.x);
  a.y = pos->y - w->f1D4.y;
  da += inline_fn(a.y, a.y);
  a.z = pos->z - w->f1D4.z;
  da += inline_fn(a.z, a.z);
  a.x = pos->x - w->f1E0.x;
  db = inline_fn(a.x, a.x);
  a.y = pos->y - w->f1E0.y;
  db += inline_fn(a.y, a.y);
  a.z = pos->z - w->f1E0.z;
  db += inline_fn(a.z, a.z);
  a.x = w->f1D4.x - w->f1E0.x;
  dc = inline_fn(a.x, a.x);
  a.y = w->f1D4.y - w->f1E0.y;
  dc += inline_fn(a.y, a.y);
  a.z = w->f1D4.z - w->f1E0.z;
  dc += inline_fn(a.z, a.z);
  w->f20C = zero;
  w->f208 = sqrtf(dc);
  func_80056788(&a.x, &a.y, &a.z);
  if (da < db)
  {
    w->f1EC = w->f1D4;
    w->f218 = 0;
    a.x = -a.x;
    a.y = -a.y;
    a.z = -a.z;
  }
  else
  {
    w->f1EC = w->f1E0;
    w->f218 = 1;
  }
  w->f1F8.x = inline_fn(a.x, 20.0f);
  w->f1F8.y = inline_fn(a.y, 20.0f);
  w->f1F8.z = inline_fn(a.z, 20.0f);
  w->f210 = 5;
  w->f214 = 0;
  w->f21C = 0;
  w->f220 = 600;
  a = o->pos;
  a.x -= inline_fn(w->vel.x, 200.0f);
  a.y -= inline_fn(w->vel.y, 200.0f);
  a.z -= inline_fn(w->vel.z, 200.0f);
  func_800FDA98(&a, &o->pos, 1, &col);
  if (col.f34 != 0)
  {
    o->pos = a;
    w->f21C = 1;
    o->pos.x -= inline_fn(w->f1BC.x, -18.547226f);
    o->pos.y -= inline_fn(w->f1BC.y, -18.547226f);
    o->pos.z -= inline_fn(w->f1BC.z, -18.547226f);
    w->f204 = col.f34;
  }
  else
  {
    w->f204 = 0;
  }
  func_8004E594(w);
  func_800F1B64(w, &s);
  func_8009B718(r, o, 0);
  func_8005E004(r, 51);
  return o;
}

