typedef struct 
{
  s16 vscale[4];
  s16 vtrans[4];
} Vp;
typedef struct 
{
  Vp *P32 v0;
  Vp *P32 v1;
  s16 a;
  s16 b;
  s16 c;
  s16 d;
  u32 *P32 r0;
  u32 *P32 r1;
  s16 e;
  s16 f;
  s16 g;
  s16 h;
} VE;
extern VE D_80090D14[];
extern s32 D_8017CA44;
extern s32 D_80173C18;
extern f32 D_80178694;
extern f32 D_8017869C;
extern u32 D_800934E0[];
void func_8004D8C0(s32 w, s32 h)
{
  s32 i;
  f32 sx;
  f32 sy;
  Vp *v0;
  Vp *v1;
  u32 *r0;
  u32 *r1;
  u32 *g;
  D_80178694 = w * 0.003125f;
  D_8017CA44 = w;
  D_8017869C = h * 0.004166667f;
  D_80173C18 = h;
  sx = D_80178694;
  sy = D_8017869C;
  for (i = 0; i < 12; i++)
  {
    v0 = D_80090D14[i].v0;
    v1 = D_80090D14[i].v1;
    r0 = D_80090D14[i].r0;
    r1 = D_80090D14[i].r1;
    if (v0 != 0)
    {
      v0->vscale[0] = D_80090D14[i].a * sx;
      v0->vscale[1] = D_80090D14[i].b * sy;
      v0->vscale[2] = 511;
      v0->vscale[3] = 0;
      v0->vtrans[0] = D_80090D14[i].c * sx;
      v0->vtrans[1] = D_80090D14[i].d * sy;
      v0->vtrans[2] = 511;
      v0->vtrans[3] = 0;
    }
    if (v1 != 0)
    {
      v1->vscale[0] = (-D_80090D14[i].a) * sx;
      v1->vscale[1] = D_80090D14[i].b * sy;
      v1->vscale[2] = 511;
      v1->vscale[3] = 0;
      v1->vtrans[0] = D_80090D14[i].c * sx;
      v1->vtrans[1] = D_80090D14[i].d * sy;
      v1->vtrans[2] = 511;
      v1->vtrans[3] = 0;
    }
    if (r0 != 0)
    {
      g = r0;
      g[0] = (0xED000000 | ((((s32) ((D_80090D14[i].e * sx) * 4.0f)) & 0xFFF) << 12)) | (((s32) ((D_80090D14[i].f * sy) * 4.0f)) & 0xFFF);
      g[1] = ((((s32) ((D_80090D14[i].g * sx) * 4.0f)) & 0xFFF) << 12) | (((s32) ((D_80090D14[i].h * sy) * 4.0f)) & 0xFFF);
    }
    if (r1 != 0)
    {
      if (v1)
      {
        g = r1;
        g[0] = (0xED000000 | ((((s32) ((D_80090D14[i].e * sx) * 4.0f)) & 0xFFF) << 12)) | (((s32) ((D_80090D14[i].f * sy) * 4.0f)) & 0xFFF);
        g[1] = ((((s32) ((D_80090D14[i].g * sx) * 4.0f)) & 0xFFF) << 12) | (((s32) ((D_80090D14[i].h * sy) * 4.0f)) & 0xFFF);
      }
      else
      {
        g = r1;
        g[0] = (0xED000000 | ((((s32) ((D_80090D14[i].e * sx) * 4.0f)) & 0xFFF) << 12)) | (((s32) ((D_80090D14[i].f * sy) * 4.0f)) & 0xFFF);
        g[1] = ((((s32) ((D_80090D14[i].g * sx) * 4.0f)) & 0xFFF) << 12) | (((s32) ((D_80090D14[i].h * sy) * 4.0f)) & 0xFFF);
      }
    }
  }

  D_800934E0[0] = 0xED000000;
  D_800934E0[1] = ((((s32) (D_80178694 * 1280.0f)) & 0xFFF) << 12) | (((s32) (D_8017869C * 960.0f)) & 0xFFF);
}

