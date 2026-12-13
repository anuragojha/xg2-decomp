typedef struct {
s16 f0, idx, f4, f6;
Vec3f a[2], b[2], c[2], d[2];
u8 pad68[0x10];
f32 f78, f7C;
u8 pad80[8];
} TP;
typedef struct {
s32 w[66];
} BK;
typedef struct {
u8 pad0[0x78];
f32 f78, f7C;
u8 pad80[0x110];
BK bk;
Vec3f f298;
u8 pad2A4[0x10C];
TP trk;
u8 pad438[0xA8];
s32 f4E0;
} PR;
typedef struct HM_ {
TP trk;
BK bk;
Vec3f p190;
u8 pad19C[0xC];
s32 f1A8, f1AC;
PR *P32 src;
struct HM_ *P32 pair;
f32 f1B8;
s32 f1BC, f1C0;
s16 f1C4, f1C6, f1C8, f1CA;
u8 pad1CC[0xCC];
Vec3f tgt;
u8 pad2A4[4];
u16 f2A8;
u8 pad2AA[6];
void *P32 fn2B0, *P32 fn2B4;
} HM;
typedef struct {
Vec3f v;
} V3W;
extern s16 D_8017C8A6;
#ifdef TARGET_PC
extern s32 D_8017C8A4;
#define D_8017C8A6 (*(s16 *)&D_8017C8A4) /* the word's low half: N64 +2, PC +0 */
#endif
extern s32 D_8016B678[2];
HM *P32 func_800FF954();
void func_8005E004(u8 *a0, s32 a1);
void func_80128664();
void func_8012921C();
void func_80126E14(PR * P32 p) {
HM *a, *b, *q;
a = func_800FF954(15);
if (a == 0) return;
a->fn2B0 = func_80128664;
a->fn2B4 = func_8012921C;
a->tgt.x = p->trk.a[p->trk.idx].x;
a->tgt.y = p->trk.a[p->trk.idx].y;
a->tgt.z = p->trk.a[p->trk.idx].z;
a->f2A8 |= 1;
q = a;
b = func_800FF954(16);
if (b == 0) return;
b->fn2B0 = func_80128664;
b->fn2B4 = func_8012921C;
b->tgt.x = p->trk.a[p->trk.idx].x;
b->tgt.y = p->trk.a[p->trk.idx].y;
b->tgt.z = p->trk.a[p->trk.idx].z;
b->f2A8 |= 1;
q->pair = b;
q->src = p;
q->bk = p->bk;
q->trk = p->trk;
q->p190 = p->f298;
q->f1C8 = 300;
q->f1C4 = 0;
q->f1C6 = 0;
q->f1BC = 0;
q->f1C0 = 0;
q->f1CA = D_8017C8A6 - 1;
q->f1A8 = D_8016B678[0];
q->f1AC = D_8016B678[1];
q->f1B8 = (q->trk.f78 + q->trk.f7C) * 0.0025f;
b->pair = q;
b->src = p;
b->bk = p->bk;
b->trk = p->trk;
b->p190 = p->f298;
b->f1C4 = 1;
b->f1C6 = 1;
b->f1BC = 0;
b->f1C0 = 0;
b->f1CA = D_8017C8A6 - 1;
b->f1A8 = q->f1A8;
b->f1AC = q->f1AC;
p->f4E0 = -1;
func_8005E004(p, 52);
}
