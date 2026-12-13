typedef struct {
f32 x, y, z;
} V3;
typedef struct {
u8 pad[84];
V3 a, b;
} Q;
typedef struct {
u8 pad[12];
Q *P32 q;
u8 pad2[12];
V3 pos;
u8 pad3[904];
u8 trk[4];
} P;
typedef struct {
P *P32 owner;
u8 pad[4];
V3 a, b;
u8 pad1[24];
V3 v56[16];
s16 h[3][16][3];
s32 f536, f540, f544;
f32 f548, f552, f556;
s32 f560, f564;
u8 pad2[4];
s32 f572, f576, f580;
u8 pad3[80];
V3 pos;
u8 pad4[4];
u16 h680;
u8 pad5[6];
void *P32 fn688, *P32 fn692;
} O;
O *P32 func_800FF954(s32);
s16 func_80058940(s32);
void func_8009B718(P *, O *, void *);
void func_8012ACEC();
void func_8012B444();
void func_8012AB28(P * P32 p) {
O *o = func_800FF954(20);
O *q;
s32 i, j;
if (o != 0) {
o->fn688 = func_8012ACEC;
o->fn692 = func_8012B444;
o->h680 |= 3;
o->pos = p->pos;
o->a = p->q->a;
o->b = p->q->b;
o->f572 = 20;
o->owner = p;
o->f564 = 0;
o->f560 = 16;
o->f544 = 0;
o->a.z += 25.0f;
o->b.z += 25.0f;
o->f536 = func_80058940(-0x8000);
q = o;
if (func_80058940(2) != 0) o->f540 = 0x1000;
else o->f540 = -0x1000;
q->f548 = 50.0f;
q->f576 = 600;
q->f552 = 3.846153974533081f;
q->f556 = -(q->f548 * 0.25f);
for (i = 0;
i < 16;
i++) {
q->v56[i].x = 0;
q->v56[i].y = 0;
q->v56[i].z = 0;
for (j = 0;
j < 3;
j++) {
q->h[j][i][0] = 0;
q->h[j][i][1] = 0;
q->h[j][i][2] = 0;
} } q->f580 = -1;
func_8009B718(p, o, p->trk);
} }