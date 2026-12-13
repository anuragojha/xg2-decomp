typedef struct { f32 m[4][4]; } MF;
typedef struct { u8 pad[0xA0]; s32 fA0; s32 fA4; } PM;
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
typedef struct { Vec3f p[5]; f32 a, b; } SS;
typedef struct {
    u8 pad0[0xC];
    Vec3f pos;
    u8 pad18[6];
    s16 f1E;
    u8 pad20[0x110];
    MF mt[5];
    u8 pad270[0x280];
    PL *P32 p;
    u8 pad4F4[0xC];
    f32 f500, f504, f508;
    u8 pad50C[0x18];
    f32 f524, f528, f52C;
    s32 st;
    s32 f534;
    s32 f538;
    u8 pad53C[0xC];
    s32 f548;
    u8 pad54C[4];
    SS s;
} EO;
typedef struct { s16 f0, f2; } T4;
extern s32 D_8017CC58;
extern f32 D_8015BA34[];
extern T4 D_8014D5B8[];
extern Vec3f D_8015C334[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
f32 func_80058A00(f32, f32, f32);
void func_80112500(EO *, PL *);
void func_80112674(EO *, PL *);
void func_801121A4(EO *, PL *);
void func_80112350(EO *, PL *, s32, s32);
void func_80111E80(EO *);
void func_801252CC(EO *);
void func_80058294(MF *, f32, f32, f32, f32, f32, f32);
void func_80056980(MF *, f32);
void func_80056ADC(MF *, MF *, f32, f32, f32);
void func_80056EA8(MF *, MF *, MF *);
void func_800576FC(MF *, Vec3f *, Vec3f *);

void func_801229D8(EO * P32 a) {
    Vec3f v;
    MF r1;
    MF r2;
    MF tmp;
    PL *p = a->p;
    EO *q = a;
    SS *s = &a->s;
    s32 n, i;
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
            func_8005CFE0(119, p->f560);
            if (p->f568 != 0) {
                func_8005E04C(p, 81, 1.0f, 0x10000);
                if (p->f568 != 0) {
                    func_8005E04C(p, 83, 0.7f, 0x10000);
                }
            }
        }
        break;
    case 2:
        s->a = func_80058A00(s->a, -40.0f, f);
        s->b = func_80058A00(s->b, -70.0f, f);
        if (s->a <= -30.0f) {
            s->a = -30.0f;
        }
        if (s->b <= -60.0f) {
            s->b = -60.0f;
            s->a = -30.0f;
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
            p->f5BC = 15;
            a->st = 5;
            p->f350 = 0;
        }
        break;
    case 5:
        p->f5B8 += D_8017CC58 * 10;
        a->st = 6;
        func_80112500(a, p);
        break;
    case 6:
    case 7:
        func_80112674(a, p);
        break;
    }
    func_801121A4(a, p);
    func_80112350(a, p, p->fC->fA0, p->fC->fA4);
    func_80111E80(a);
    func_801252CC(q);
    if (q->f1E != 0) {
        func_80058294(&a->mt[0], a->f524, a->f528, a->f52C, a->f500, a->f504, a->f508);
        func_80056980(&r1, -s->a);
        func_80056ADC(&r1, &tmp, -25.192205f, 5.7339082f, -14.96987f);
        func_80056EA8(&tmp, &a->mt[0], &a->mt[1]);
        func_80056980(&r2, -s->b);
        func_80056ADC(&r2, &tmp, -49.161522f, -1.0322852f, -2.670288e-05f);
        func_80056EA8(&tmp, &a->mt[1], &a->mt[2]);
        r1.m[0][1] = -r1.m[0][1];
        r1.m[1][0] = -r1.m[1][0];
        func_80056ADC(&r1, &tmp, 25.467533f, 5.763618f, -14.969849f);
        func_80056EA8(&tmp, &a->mt[0], &a->mt[3]);
        r2.m[0][1] = -r2.m[0][1];
        r2.m[1][0] = -r2.m[1][0];
        func_80056ADC(&r2, &tmp, 49.024677f, -0.48653984f, -1.7166138e-05f);
        func_80056EA8(&tmp, &a->mt[3], &a->mt[4]);
        for (i = 0; i < 5; i++) {
            func_800576FC(&a->mt[i], &D_8015C334[i], &v);
            s->p[i].x = a->pos.x + v.x;
            s->p[i].y = a->pos.y + v.y;
            s->p[i].z = a->pos.z + v.z;
        }
    }
}
