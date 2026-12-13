typedef struct { f32 m[4][4]; } MF;
typedef struct { u8 pad[0xAC]; s32 fAC; f32 fB0; } PM;
typedef struct {
    u8 pad0[0xC];
    PM *P32 fC;
    u8 pad10[0x314];
    s32 f324;
    u8 pad328[4];
    s32 f32C;
    u8 pad330[0x20];
    s32 f350;
    u8 pad354[0xDC];
    s32 f430;
    u8 pad434[0xAC];
    s32 f4E0;
    u8 pad4E4[0x7C];
    s32 f560;
    u8 pad564[4];
    s32 f568;
    u8 pad56C[0x4C];
    s32 f5B8;
    s32 f5BC;
} PL;
typedef struct { Vec3f p[6]; f32 a, b; } SS;
typedef struct {
    u8 pad0[0xC];
    Vec3f pos;
    u8 pad18[6];
    s16 f1E;
    u8 pad20[0x110];
    MF f130;
    MF m[2];
    u8 pad1F0[0x300];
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
extern T4 D_8014D5B8[];
extern Vec3f D_8015C0DC[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
void func_80112500(EO *, PL *);
void func_80112674(EO *, PL *);
void func_801121A4(EO *, PL *);
void func_80112350(EO *, PL *, s32, PC_DECL_AS(f32, s32));
void func_80111E80(EO *);
void func_801252CC(EO *);
void func_80058294(MF *, f32, f32, f32, f32, f32, f32);
void func_80056A18(MF *, f32, f32, f32);
void func_80056EA8(MF *, MF *, MF *);
void func_800576FC(MF *, Vec3f *, Vec3f *);

void func_80119FDC(EO * P32 q) {
    MF mt;
    Vec3f v;
    EO *a = q;
    PL *p = a->p;
    SS *s = &a->s;
    s32 n, i;
    s32 k;
    f32 f;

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
            p->f324 = a->f534;
            p->f32C = D_8014D5B8[a->f534].f2;
            p->f350 = 0;
            a->st = 3;
            func_8005CFE0(118, p->f560);
            if (p->f568 != 0) {
                func_8005E04C(p, 81, 1.0f, 0x10000);
            }
        }
        f = D_8017CC58;
        s->b += 2.0f * f;
        s->a += f * 4.0f;
        break;
    case 3:
        if (a->f548 != 0 && a->f534 == 15) {
            a->st = 7;
            func_80112500(a, p);
            break;
        }
        if (p->f350 != 0) {
            p->f5BC = 15;
            if (a->f534 == 15) {
                a->f534 = 16;
            } else {
                a->st = 5;
                a->f538 = 30;
                if (p->f4E0 == -1) {
                    p->f4E0 = p->f430;
                } else {
                    p->f4E0 = -1;
                }
            }
            p->f350 = 0;
        }
        f = D_8017CC58;
        s->b += 2.0f * f;
        s->a += f * 4.0f;
        break;
    case 5:
        p->f5B8 += D_8017CC58 * 10;
        f = D_8017CC58;
        s->b += 2.0f * f;
        s->a += f * 4.0f;
        if (--a->f538 == 0) {
            a->st = 6;
            func_80112500(a, p);
        }
        break;
    case 6:
    case 7:
        f = D_8017CC58;
        s->b += 2.0f * f;
        s->a += f * 4.0f;
        func_80112674(a, p);
        break;
    }
    func_801121A4(a, p);
    func_80112350(a, p, p->fC->fAC, PC_ARG_AS(f32, s32, p->fC->fB0 + 20.0f));
    func_80111E80(a);
    func_801252CC(q);
    if (q->f1E != 0) {
        func_80058294(&a->f130, a->f524, a->f528, a->f52C, a->f500, a->f504, a->f508);
        if (a->st - 5U >= 2) {
            func_80056A18(&mt, s->b, 0.0f, s->a);
            n = 2;
            func_80056EA8(&mt, &a->f130, &a->m[0]);
            if (a->f534 == 15 || a->st == 7) {
                func_80056A18(&mt, s->a + 90.0f, 0.0f, s->b);
                n = 4;
                func_80056EA8(&mt, &a->f130, &a->m[1]);
            }
            k = 0;
            for (i = 0; i < n; i++) {
                if (i == 2) {
                    k++;
                }
                func_800576FC(&a->m[k], &D_8015C0DC[i], &v);
                s->p[i].x = a->pos.x + v.x;
                s->p[i].y = a->pos.y + v.y;
                s->p[i].z = a->pos.z + v.z;
            }
        }
    }
}
