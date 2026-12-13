typedef struct { f32 m[4][4]; } MF;
typedef struct { u8 pad[0xA0]; f32 fA0; s32 fA4; } PM;
typedef struct {
    u8 pad0[0xC];
    PM *P32 fC;
    u8 pad10[0x314];
    s32 f324;
    u8 pad328[4];
    s32 f32C;
    u8 pad330[0x20];
    s32 f350;
    u8 pad354[0x20C];
    s32 f560;
    u8 pad564[4];
    s32 f568;
    u8 pad56C[0x4C];
    s32 f5B8;
    s32 f5BC;
} PL;
typedef struct { Vec3f p[4]; f32 f30; s32 f34; s32 f38; } SS;
typedef struct {
    u8 pad0[0xC];
    Vec3f pos;
    u8 pad18[6];
    s16 f1E;
    u8 pad20[0x110];
    MF mt[2];
    u8 pad1B0[0x340];
    PL *P32 p;
    u8 pad4F4[0xC];
    f32 f500, f504, f508;
    u8 pad50C[0x18];
    f32 f524, f528, f52C;
    s32 st;
    s32 f534;
    s32 f538;
    s32 f53C;
    u8 pad540[8];
    s32 f548;
    u8 pad54C[4];
    SS s;
} EO;
typedef struct { s16 f0, f2; } T4;
extern s32 D_8017CC58;
extern f32 D_8015BA34[];
extern T4 D_8014D5B8[];
extern Vec3f D_8015C370[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
void func_8005E09C(PL *, s32, f32, s32, s32 *);
void func_8005CE14(s32);
f32 func_80058A00(f32, f32, f32);
s32 func_800589DC(s32, s32, s32);
void func_80112500(EO *, PL *);
void func_80112674(EO *, PL *);
void func_801121A4(EO *, PL *);
void func_80112350(EO *, PL *, PC_DECL_AS(f32, s32), s32);
void func_80111E80(EO *);
void func_801252CC(EO *);
void func_80058294(MF *, f32, f32, f32, f32, f32, f32);
void func_80056980(MF *, f32);
void func_80056EA8(MF *, MF *, MF *);
void func_800576FC(MF *, Vec3f *, Vec3f *);

void func_801234E0(EO * P32 q) {
    MF m0;
    MF r;
    Vec3f v;
    EO *a = q;
    PL *p = a->p;
    SS *s = &a->s;
    s32 n, i, k;
    f32 f;

    n = D_8017CC58;
    if (n >= 20) {
        n = 19;
    }
    f = D_8015BA34[n];
    if (p->f5BC > 0) {
        p->f5BC -= D_8017CC58;
    }
    if (p->f5BC < 0) {
        p->f5BC = 0;
    }
    switch (a->st) {
    case 1:
        a->f538 += D_8017CC58 * 384;
        if (a->f538 > 32767) {
            a->f538 = 0;
            a->st = 2;
            func_8005CFE0(125, p->f560);
            if (p->f568 != 0) {
                func_8005E04C(p, 81, 1.0f, 0x10000);
                if (p->f568 != 0) {
                    func_8005E04C(p, 84, 1.0f, 0x10000);
                }
            }
        }
        break;
    case 2:
        s->f30 = func_80058A00(s->f30, 40.0f, f);
        if (30.0f <= s->f30) {
            s->f30 = 30.0f;
            p->f324 = a->f534;
            p->f32C = D_8014D5B8[a->f534].f2;
            p->f350 = 0;
            a->st = 3;
        }
        break;
    case 3:
        if (a->f548 != 0) {
            a->st = 7;
            func_80112500(a, p);
        } else if (p->f350 != 0) {
            a->st = 4;
            a->f538 = 948;
            a->f53C = 0;
            p->f350 = 0;
            func_8005E04C(p, 66, 0.75f, 0x10000);
        }
        break;
    case 4:
        p->f5BC = 15;
        a->f538 -= D_8017CC58;
        if (a->f538 <= 0) {
            func_8005E04C(p, 67, 0.75f, 0x10000);
            if (a->f53C != 0) {
                func_8005CE14(a->f53C);
                a->f53C = 0;
            }
            a->st = 5;
            p->f350 = 0;
        } else {
            func_8005E09C(p, 71, 1.0f, 0x10000, &a->f53C);
        }
        break;
    case 5:
        p->f5B8 += D_8017CC58 * 10;
        s->f30 = func_800589DC(s->f30, -5, f);
        if (s->f30 <= 0.0f) {
            s->f30 = 0.0f;
            a->st = 6;
            func_80112500(a, p);
        }
        break;
    case 6:
    case 7:
        func_80112674(a, p);
        break;
    }
    s->f38 -= D_8017CC58;
    if (s->f38 <= 0) {
        if (a->st == 4) {
            s->f38 = 4;
        } else {
            s->f38 = 8;
        }
        s->f34 += 2;
        if (s->f34 >= 12) {
            s->f34 = 2;
        }
    }
    func_801121A4(a, p);
    func_80112350(a, p, PC_ARG_AS(f32, s32, p->fC->fA0 - 50.0f), p->fC->fA4);
    func_80111E80(a);
    func_801252CC(q);
    if (q->f1E != 0) {
        func_80058294(&m0, a->f524, a->f528, a->f52C, a->f500, a->f504, a->f508);
        func_80056980(&r, s->f30);
        func_80056EA8(&r, &m0, &a->mt[0]);
        r.m[0][1] = -r.m[0][1];
        r.m[1][0] = -r.m[1][0];
        func_80056EA8(&r, &m0, &a->mt[1]);
        k = 0;
        for (i = 0; i < 4; i++) {
            func_800576FC(&a->mt[i & 1], &D_8015C370[k], &v);
            v.x += a->pos.x;
            v.y += a->pos.y;
            v.z += a->pos.z;
            s->p[i] = v;
            k++;
            if (i == 1) {
                k = s->f34;
            }
        }
    }
}
