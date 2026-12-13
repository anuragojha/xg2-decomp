typedef struct {
u16 a, b;
} T2;
typedef struct {
u8 pad[32];
s32 f32;
} Q;
typedef struct {
u8 pad[276];
Q *P32 p276;
u8 pad2[1360];
} E;
extern E D_80170880[];
extern s32 D_80091968;
extern u16 *P32 D_80168FBC, *P32 D_80168FB8, *P32 D_80168FB4;
extern u16 D_80158590[16], D_80156440[256], D_80155060[256];
extern T2 D_80158930[];
u16 *P32 func_8004D4A8(s32);
void func_80102850(void) {
u16 *p;
s32 i;
s32 j;
u16 *base;
u16 *q;
T2 *t;
p = D_80168FBC = func_8004D4A8(D_80091968 << 5);
for (i = 0;
i < D_80091968;
i++) {
base = p;
for (j = 0;
j < 16;
j++) *p++ = D_80158590[j];
t = &D_80158930[D_80170880[i].p276->f32];
base[7] = t->a;
base[11] = t->a;
base[12] = t->b;
} D_80168FB8 = func_8004D4A8(0x800);
for (j = 0, q = D_80168FB8; j < 4; j++) for (i = 0; i < 256; i++) q[(j << 8) + i] = D_80156440[i];
D_80168FB4 = func_8004D4A8(0x800);
for (j = 0, q = D_80168FB4; j < 4; j++) for (i = 0; i < 256; i++) q[(j << 8) + i] = D_80155060[i];
}
