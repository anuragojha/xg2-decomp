typedef struct { u8 pad0[0x1DC]; s32 state; u8 pad1E0[0x18]; f32 thr; u8 pad1FC[0x18]; s32 f214; } PL; typedef struct { u8 pad0[0x560]; s32 n; u8 pad564[4]; PL *P32 pl; } OB; typedef struct { u8 pad0[8]; u32 accel, brake; u8 pad10[0x14]; u32 f24, f28; } KM; typedef struct { u8 pad0[0x54]; f32 f54; s32 f58; } HU; typedef struct { u8 pad[5880]; HU *P32 hud[4]; } GS; extern GS D_80182EA8; extern s32 D_80092B88;
#ifdef TARGET_PC
s32 xg2_look_bits(void); /* port/src/menu.cpp: the look cheats that are Graphics options on PC, as their bits */
#define D_80092B88 (D_80092B88 | xg2_look_bits()) /* (this file only reads it) */
#endif
void func_80097F10(PL *, s32);
#ifdef TARGET_PC
s32 xg2_cam_zoom(s32 player, s32 dir); /* port/src/menu.cpp: Improved camera's extra zoom range */
#endif
void func_800F2958(OB * P32 o, u16 * P32 btn, s32 prev, KM * P32 km) { u16 cur = *btn; u32 pr = (cur ^ prev) & cur; HU *h; s32 v; PL *p; if (o->pl == 0) return; switch (o->pl->state) { case 0: if (cur & km->accel) {
#ifdef TARGET_PC
if (xg2_cam_zoom(o->n, -1)) o->pl->f214 = 1; else /* Improved camera: in from its extra range first */
#endif
{ o->pl->f214 = 1; o->pl->thr -= 0.015f; if (o->pl->thr < 0.0f) { if (pr & km->accel) { o->pl->thr = -1.0f; o->pl->state = 1; func_80097F10(o->pl, 1); } else o->pl->thr = 0.0f; } } } else if ((cur & km->brake) && (o->pl->thr > 0.0f || (pr & km->brake))) { o->pl->f214 = 1; o->pl->thr += 0.015f; if (1.0f < o->pl->thr) o->pl->thr = 1.0f;
#ifdef TARGET_PC
if (o->pl->thr >= 1.0f) xg2_cam_zoom(o->n, 1); /* Improved camera: out past the N64's farthest */
#endif
} D_80182EA8.hud[o->n]->f54 = o->pl->thr; break; case 1: if (cur & km->brake) { o->pl->thr = 0.0f; o->pl->state = 0; o->pl->f214 = 1; func_80097F10(o->pl, 1); } break; } if (pr & km->f24) { h = D_80182EA8.hud[o->n]; h->f58 = h->f58 == 0; } if (*btn & km->f28) { if (o->pl->state != 7) { o->pl->state = 7; o->pl->f214 = 1; func_80097F10(o->pl, 1); } } else { p = o->pl; if (p->state == 7) { if (D_80092B88 & 8) v = 5; else if (p->thr >= 0.0f) v = 0; else v = 1; p->state = v; o->pl->f214 = 1; func_80097F10(o->pl, 1); }
#ifdef TARGET_PC
else if (p->state == 5 ? !(D_80092B88 & 8) : ((D_80092B88 & 8) && (p->state == 0 || p->state == 1))) { /* Graphics > Overhead camera switched: change the view now, as after looking back */
if (D_80092B88 & 8) v = 5; else if (p->thr >= 0.0f) v = 0; else v = 1; p->state = v; p->f214 = 1; func_80097F10(p, 1); }
#endif
} }
