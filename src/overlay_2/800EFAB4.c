typedef struct CO_ { struct CO_ *P32 next, *P32 link; u8 pad8[4]; f32 x, y, z, r; } CO; typedef struct { f32 x, y, z, px, py, pz; u8 pad18[0x98]; s32 fB0; u8 padB4[0x9A]; s16 f14E; s16 f150[108]; } PL; typedef struct { u8 pad[0x30]; s32 f30; u8 pad34[4]; s32 f38; u8 pad3C[8]; s32 f44; } TR; typedef struct { u8 pad[8]; TR *P32 tr; } TW; extern TW *P32 D_8017CCB8; extern s32 D_80174C14, D_8017C110; extern PL D_80090EA0[]; extern s8 D_80163658[64]; extern CO *P32 D_8017C93C, *P32 D_80163698; void func_80056788(f32 *, f32 *, f32 *); void func_800EED34(s32, f32, s32, s32, s32, PL *, f32 *); void func_800EF40C(s32, f32, s32, s32, s32, PL *, f32 *); void func_800EFAB4(void) { TR *t = D_8017CCB8->tr; s32 a = t->f38; s32 b, c, i, j; s32 node; f32 rr; f32 d[3]; f32 dx, dy, dz; CO *co; PL *p; if (a == 0) return; b = t->f30; c = t->f44; for (i = 0; i < D_80174C14; i++) { p = &D_80090EA0[i]; { s8 *q; j = 63; q = D_80163658 + j; for (; j >= 0; j--) *q-- = 0; } co = D_8017C93C; D_80163698 = 0; node = p->f150[p->f14E]; 
#ifdef TARGET_PC
/* fB0 * fB0 in s32 overflows at high draw distances (Graphics > Draw distance) */
rr = (f32)p->fB0 * (f32)p->fB0 * 1.02f;
#else
rr = p->fB0 * p->fB0 * 1.02f;
#endif
 for (; co != 0; co = co->next) { dx = p->x - co->x; dy = p->y - co->y; dz = p->z - co->z; if (dx * dx + dy * dy + dz * dz < rr + co->r) { co->link = D_80163698; D_80163698 = co; } } d[0] = p->px - p->x; d[1] = p->py - p->y; d[2] = p->pz - p->z; func_80056788(&d[0], &d[1], &d[2]); func_800EED34(node, rr, a, b, c, p, d); func_800EF40C(node, rr, a, b, c, p, d); } D_8017C110++; }
