typedef struct { s32 a, b, c, d; } ST;
typedef struct { u8 pad[84]; ST *P32 st; } T2;
typedef struct { u8 pad[8]; T2 *P32 t; } T1;
typedef struct { u8 pad[20]; u16 id; } IT;
typedef struct { u8 pad[780]; f32 spd; } PR;
extern T1 *P32 D_8017CCB8;
extern PR D_80170880[];
extern f32 D_80091E90, D_80091E94;
#ifdef TARGET_PC
const void *xg2_stray_view(const void *p, int what);  /* port/src/assets.cpp: ia / ib can be no nodes (func_800F8088) */
#define SV(e) ((ST *)xg2_stray_view(e, 1))
#else
#define SV(e) (e)
#endif

f32 func_800F7E9C(IT * P32 ia, IT * P32 ib, PR * P32 p) {
    ST *x;
    ST *y;
    f32 k, ra, rb, t;

    k = 30.0f / (p->spd + 1.0f);
    x = SV((ST *)((ia->id * sizeof(ST)) + (u32)D_8017CCB8->t->st));
    y = SV((ST *)((ib->id * sizeof(ST)) + (u32)D_8017CCB8->t->st));
    t = x->a + y->a;
    ra = x->a / t;
    rb = y->a / t;
    t = x->b + y->b;
    ra += x->b / t;
    rb += y->b / t;
    t = (x->d + y->d) / k;
    ra += (100 - x->d) / t;
    rb += (100 - y->d) / t;
    if (p == D_80170880) {
        D_80091E90 = ra;
        D_80091E94 = rb;
    }
    return rb - ra;
}