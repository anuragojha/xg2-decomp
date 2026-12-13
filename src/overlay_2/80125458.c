/* CC_FLAGS: -fno-cse-skip-blocks */
typedef struct {
s16 f0, idx, f4, f6;
} TPH;
typedef struct {
u8 pad0[0x40];
Vec3f pos;
u8 pad4C[0x2E8];
Vec3f dir;
u8 pad340[0x58];
f32 vx, vy, vz;
u8 pad3A4[0xC];
TPH trk;
} PR;
typedef struct {
u8 pad0[0x40];
Vec3f pos;
Vec3f from;
s32 f58;
Vec3f v[16];
s16 r[3][16][3];
s32 f23C, f240, f244;
f32 f248, f24C, f250, f254;
s16 f258, f25A, f25C, f25E, f260, f262, f264, f266, f268;
u8 pad26A[0x2E];
Vec3f tgt;
u8 pad2A4[4];
u16 f2A8;
u8 pad2AA[6];
void *P32 fn2B0, *P32 fn2B4;
} SH;
SH *P32 func_800FF954(s32);
s16 func_80058940(s32);
void func_8005E004(PR *, s32);
void func_800732D8(PR *, s32, s32);
void func_80125688();
void func_80125BFC();
float sqrtf(float);
void func_80125458(PR * P32 p, f32 * P32 at, f32 * P32 d) {
SH *s = func_800FF954(((s32 *)p)[201]);
SH *q;
s32 i, k;
s16 v;
if (s != 0) {
s->fn2B0 = func_80125688;
s->fn2B4 = func_80125BFC;
s->f2A8 |= 1;
q = s;
q->tgt.x = at[0];
q->tgt.y = at[1];
q->tgt.z = at[2];
q->f248 = sqrtf(p->vx * p->vx + (p->vy * p->vy + p->vz * p->vz));
q->pos.x = d[0] * 40.0f + p->dir.x * q->f248;
q->pos.y = d[1] * 40.0f + p->dir.y * q->f248;
q->pos.z = d[2] * 40.0f + p->dir.z * q->f248;
q->f264 = 200;
q->f262 = 3;
q->f266 = 0;
q->from = p->pos;
q->f268 = -1;
q->f260 = 0;
q->f25E = 16;
q->f25C = 0;
q->f258 = func_80058940(-0x8000);
if (func_80058940(2) != 0) q->f25A = 0x1000; else q->f25A = -0x1000;
q->f24C = 40.0f;
q->f58 = 0;
q->f250 = 3.0769231f;
q->f254 = -(q->f24C * 0.25f);
for (i = 0;
i < 16;
i++) {
q->v[i].x = 0;
q->v[i].y = 0;
q->v[i].z = 0;
for (k = 0;
k < 3;
k++) {
q->r[k][i][0] = 0;
q->r[k][i][1] = 0;
q->r[k][i][2] = 0;
} } q->f23C = p->trk.idx;
q->f240 = p->trk.f4;
q->f244 = p->trk.f6;
func_8005E004(p, 51);
func_800732D8(p, 8, 0);
} }
