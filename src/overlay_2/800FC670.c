typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3;
typedef struct 
{
  void *P32 f0;
  void *P32 f4;
  s32 f8;
  void *P32 f12;
  u8 pad[32];
  s32 f48;
  s32 f52;
  s32 f56;
  void *P32 f60;
  s32 f64;
  u8 pad2[16];
  s32 f84;
  f32 *P32 f88;
  f32 *P32 f92;
  s32 f96;
} S;
typedef struct 
{
  u8 pad[68];
  s32 f68;
  u8 pad1[4];
  s32 f76;
  s32 f80;
  u8 pad2[288];
  s32 f372;
} O;
extern S D_801636B8;
extern V3 D_801636A8;
extern s32 D_80163B1C;
extern s32 D_801636A0;
extern s32 D_80164714;
extern s32 D_80091FD0;
void func_800F9C98(S *, s32, s32);
void func_800576FC(s32, f32 *, f32 *);
void func_800FC670(O * P32 o, f32 * P32 a1, f32 * P32 a2, s32 a3, f32 * P32 out, s32 m, s32 a6)
{
  f32 v1[4];
  f32 v2[4];
  s32 v76;
  f32 t[4];
  D_801636A8.x = a2[0] - a1[0];
  D_801636A8.y = a2[1] - a1[1];
  D_80163B1C = 0;
  D_801636A8.z = a2[2] - a1[2];
  D_801636B8.f48 = o->f80;
  D_801636A0 = 0;
  D_80164714 = 0;
  D_801636B8.f52 = o->f68;
  v76 = o->f76;
  D_801636B8.f0 = a2;
  D_801636B8.f4 = a1;
  D_801636B8.f8 = a3;
  D_801636B8.f12 = out;
  D_801636B8.f60 = o;
  D_801636B8.f64 = m;
  v1[0] = (v1[1] = (v1[2] = 0.0f));
  v2[0] = (v2[1] = (v2[2] = 0.0f));
  D_801636B8.f88 = v1;
  D_801636B8.f56 = v76;
  D_801636B8.f92 = v2;
  D_801636B8.f84 = D_80091FD0;
  D_801636B8.f96 = o->f372;
  func_800F9C98(&D_801636B8, a6, 5);
  func_800576FC(m, v1, t);
  out[0] += t[0];
  out[1] += t[1];
  out[2] += t[2];
  func_800576FC(m, v2, t);
  out[3] += t[0];
  out[4] += t[1];
  out[5] += t[2];
}

