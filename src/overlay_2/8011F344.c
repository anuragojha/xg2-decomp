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
    u8 pad354[0x204];
    s32 f558;
    u8 pad55C[4];
    s32 f560;
    u8 pad564[4];
    s32 f568;
    u8 pad56C[0x4C];
    s32 f5B8;
    s32 f5BC;
} PL;
typedef struct { Vec3f pos; s32 f0C; s32 f10; s32 f14; f32 ang[10]; f32 spd[10]; s32 dly[10]; } SS;
typedef struct {
    u8 pad0[0xC];
    Vec3f pos;
    u8 pad18[6];
    s16 f1E;
    u8 pad20[0x110];
    MF mt[11];
    u8 pad3F0[0x100];
    PL *P32 p;
    u8 pad4F4[0xC];
    f32 f500, f504, f508;
    u8 pad50C[0x18];
    f32 f524, f528, f52C;
    s32 st;
    s32 f534;
    s32 f538;
    u8 pad53C[8];
    s32 f544;
    s32 f548;
    u8 pad54C[4];
    SS s;
} EO;
typedef struct { s16 f0, f2; } T4;
extern s32 D_8017CC58;
extern f32 D_8015BA34[];
extern T4 D_8014D5B8[];
extern Vec3f D_8015C220[];
extern Vec3f D_8015C298[];
void func_8005CFE0(s32, s32);
void func_8005E04C(PL *, s32, f32, s32);
void func_8005E004(PL *, s32);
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

void func_8011F344(EO * P32 q) {
    MF tmp;
    Vec3f v;
    EO *a = q;
    PL *p = a->p;
    SS *s = &a->s;
    s32 on = 0;
    s32 n, i, j, k;
    Vec3f *vp;
    MF *m0;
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
            func_8005CFE0(132, p->f560);
            if (p->f568 != 0) {
                func_8005E04C(p, 81, 1.0f, 0x10000);
            }
        }
        break;
    case 2:
        on = 1;
        for (i = 0; i < 10; i++) {
            if (s->dly[i] > 0) {
                s->dly[i] -= D_8017CC58;
                if (s->dly[i] <= 0) {
                    s->dly[i] = 0;
                    if (p->f568 != 0) {
                        func_8005E04C(p, 84, 1.75f, 0x10000);
                    }
                }
            } else {
                s->ang[i] = func_80058A00(s->ang[i], s->spd[i], f);
                if (s->spd[i] < 0.0f) {
                    if (s->ang[i] <= -90.0f) {
                        s->ang[i] = -90.0f;
                        s->dly[i] = -1;
                    }
                } else if (90.0f <= s->ang[i]) {
                    s->ang[i] = 90.0f;
                    s->dly[i] = -1;
                }
            }
        }
        if (s->dly[9] == -1) {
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
        } else {
            on = 1;
            if (p->f350 != 0) {
                a->f544 = 1200;
                a->f538 = 128;
                a->st = 4;
                func_8005E004(p, 69);
                p->f350 = 0;
            }
        }
        break;
    case 4:
        p->f5BC = 15;
        on = 1;
        a->f538 -= D_8017CC58;
        if (a->f538 <= 0) {
            a->st = 5;
            p->f350 = 0;
            p->f558 = 255;
        } else {
            p->f558 = 255 - a->f538 * 2;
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
    if (on) {
        s->f14 -= D_8017CC58;
        if (s->f14 <= 0) {
            if (++s->f10 >= 5) {
                s->f10 = 0;
            }
            if (a->st == 4) {
                s->f14 = 4;
            } else {
                s->f14 = 16;
            }
        }
    }
    func_801121A4(a, p);
    func_80112350(a, p, p->fC->fA0, p->fC->fA4);
    func_80111E80(a);
    func_801252CC(q);
    if (q->f1E != 0) {
        m0 = &a->mt[0];
        func_80058294(m0, a->f524, a->f528, a->f52C, a->f500, a->f504, a->f508);
        j = 1;
        for (i = 0; i < 10; i++) {
            func_80056980(&tmp, s->ang[i]);
            func_80056ADC(&tmp, &tmp, D_8015C220[i].x, D_8015C220[i].y, D_8015C220[i].z);
            func_80056EA8(&tmp, m0, &a->mt[j++]);
        }
        if (a->st != 1 && a->st != 6) {
            vp = D_8015C298;
            func_800576FC(m0, &vp[s->f10], &v);
            s->pos.x = v.x + a->pos.x;
            s->pos.y = v.y + a->pos.y;
            s->pos.z = v.z + a->pos.z;
        }
    }
}
