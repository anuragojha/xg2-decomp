typedef struct { s32 a; s32 b; s32 c; s32 d; } E16;
typedef struct { u8 pad[52]; f32 f[6]; } T;
typedef struct { u8 pad[48]; T *P32 q; u8 pad2[12]; f32 f[6]; } S2;
extern E16 D_8004B8B0[];
s32 *P32 func_8004D7A0();
T *P32 func_8004E6F4(s32 i) { E16 *t = D_8004B8B0; S2 *s = *(S2 *P32 *)func_8004D7A0(t + i); s->q->f[0] = s->f[0]; s->q->f[1] = s->f[1]; s->q->f[2] = s->f[2]; s->q->f[3] = s->f[3]; s->q->f[4] = s->f[4]; s->q->f[5] = s->f[5]; return s->q; }
