/* CC_FLAGS: -fforce-addr */
typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct { u8 pad[24]; s32 f18; u8 pad1C[28]; Vec3f f38; u8 pad44[4]; } HI;
typedef struct {
    f32 m[16];
    Vec3f vel;
    Vec3f up;
    u8 pad58[4];
    Vec3f trail[16];
    s16 rib[3][16][3];
    s32 f23C, f240, f244;
    u8 pad248[16];
    s16 f258, f25A;
    u8 pad25C[2];
    s16 f25E, f260, f262, f264, f266;
    u8 pad268[48];
    Vec3f pos;
    u8 pad2A4[24];
    s32 f2BC;
} PJ;
extern s32 D_8017CC58, D_8017C958, D_80168EAC;
void func_80056788(f32 *x, f32 *y, f32 *z);
void func_80057B74(f32 *a, f32 *b, f32 *o);
void func_800FDA98(Vec3f *, Vec3f *, s32, HI *);
s32 func_800F1604(TP *t, Vec3f *p, Vec3f *out);
void func_80100DD8(s32, Vec3f *, Vec3f *, Vec3f *);
void func_8007AC98(f32 *, f32 *, f32 *);
s16 func_8007B768(PC_DECL_AS(u16, s32));
s16 func_80079F28(PC_DECL_AS(u16, s32));
s16 func_80058940(s32);
void func_800FFAFC(PJ *);
void func_80058294(f32 *, f32, f32, f32, f32, f32, f32);

void func_80125688(PJ * P32 o_A) { PJ *o = o_A;
    HI hi;
    TP tp;
    Vec3f prev;
    Vec3f v;
    Vec3f out;
    Vec3f d;
    Vec3f side;
    PJ *p;
    s32 i, k;
    Vec3f *n;
    s32 ang;
    f32 s, c;

    d = o->vel;
    func_80056788(&d.x, &d.y, &d.z);
    func_80057B74(&o->vel.x, &o->up.x, &side.x);
    func_80056788(&side.x, &side.y, &side.z);
    p = o;
    switch (o->f266) {
    case 0:
        prev = o->pos;
        o->pos.x += o->vel.x * D_8017CC58;
        o->pos.y += o->vel.y * D_8017CC58;
        o->pos.z += o->vel.z * D_8017CC58;
        tp.idx = o->f23C;
        tp.n[0] = o->f240;
        tp.n[1] = o->f244;
        if (o->f262 != 0) {
            o->f262--;
            hi.f18 = -1;
        } else {
            func_800FDA98(&prev, &o->pos, 10, &hi);
        }
        do {
            prev = p->pos;
            func_800F1604(&tp, &prev, &out);
        } while (0);
        n = &out;
        o->f23C = tp.idx;
        o->f240 = tp.n[0];
        o->f244 = tp.n[1];
        if (*(s32 *)tp.n != -1 || D_8017C958 != 0) {
            func_80057B74(&tp.c[tp.idx].x, &tp.d[tp.idx].x, &n->x);
            func_80056788(&n->x, &n->y, &n->z);
            n->x *= 0.7f;
            n->y *= 0.7f;
            n->z *= 0.7f;
            o->vel.x += n->x + n->x;
            o->vel.y += n->y + n->y;
            o->vel.z += n->z + n->z;
            if (hi.f18 != -1) {
                hi.f38.x = n->x;
                hi.f38.y = n->y;
                hi.f38.z = n->z;
                func_80100DD8(0, &p->pos, &o->vel, n);
                o->f264 = 0;
            }
        } else {
            o->f264 = 0;
        }
        if (o->f264 != 0) {
            o->f264--;
        } else {
            o->f266 = 1;
        }
        v = o->vel;
        func_8007AC98(&v.x, &v.y, &v.z);
        func_80057B74(&v.x, &o->up.x, &prev.x);
        func_80057B74(&prev.x, &v.x, &o->up.x);
        break;
    case 1:
        D_80168EAC = 1;
        break;
    }
    if (++o->f260 >= o->f25E) {
        o->f260 = 0;
    }
    k = o->f260;
    o->trail[k].x = 0.0f;
    o->trail[k].y = 0.0f;
    o->trail[k].z = 0.0f;
    d.x *= 70.0f;
    d.y *= 70.0f;
    d.z *= 70.0f;
    ang = o->f258;
    for (i = 0; i < 3; i++) {
        s = func_8007B768(PC_NUM_AS(u16, ang));
        c = func_80079F28(PC_NUM_AS(u16, ang));
        prev.x = (side.x * c + o->up.x * s) * (1.0f / 32768);
        prev.y = (side.y * c + o->up.y * s) * (1.0f / 32768);
        prev.z = (side.z * c + o->up.z * s) * (1.0f / 32768);
        func_80056788(&prev.x, &prev.y, &prev.z);
        o->rib[i][k][0] = prev.x * 4096.0f;
        o->rib[i][k][1] = prev.y * 4096.0f;
        o->rib[i][k][2] = prev.z * 4096.0f;
        ang += 21845;
    }
    o->f258 += o->f25A;
    if (func_80058940(2) & 1) {
        o->f25A = -o->f25A;
    }
    for (i = 0; i < 16; i++) {
        if (i != k) {
            o->trail[i].x -= d.x;
            o->trail[i].y -= d.y;
            o->trail[i].z -= d.z;
        }
    }
    func_800FFAFC(p);
    if (p->f2BC != 0) {
        func_80058294(o->m, o->vel.x, o->vel.y, o->vel.z, o->up.x, o->up.y, o->up.z);
    }
}
