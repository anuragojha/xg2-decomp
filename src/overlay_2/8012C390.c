typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s16 f0; s16 idx; s16 h[2]; V3 p[2]; V3 q[2]; V3 n[2]; V3 t[2]; V3 r0; f32 f74; f32 f78; f32 f7C; s32 f80; s32 f84; } PS;
typedef struct RC { V3 pos; u8 padC[0x2F4 - 0xC]; s32 f2F4; u8 pad2F8[0x554 - 0x2F8]; f32 f554; u8 pad558[0x560 - 0x558]; s32 f560; u8 pad564[0x5B0 - 0x564]; s32 f5B0; u8 pad5B4[0x654 - 0x5B4]; struct RC *P32 f654; } RC;
typedef struct { u8 pad0[0x298]; V3 pos; u8 pad2A4[0x2B0 - 0x2A4]; void *P32 f2B0; u8 pad2B4[0x2B8 - 0x2B4]; s32 f2B8; s32 f2BC; } OB;
typedef struct {
    MT mt[6];
    V3 f180[6];
    V3 f1C8[6];
    V3 f210[6];
    V3 f258;
    V3 f264;
    u8 pad270[4];
    f32 f274;
    s32 f278;
    s32 f27C;
    u16 f280, f282, f284, f286;
    u8 pad288[2];
    s16 f28A;
    s16 f28C;
    s16 f28E;
} WP;
extern s32 D_8017CC58, D_80091E74;
extern RC D_80170880[];
void func_800FFC78(OB *);
void func_8009B7FC(OB *);
s32 func_800F3840(PS *, V3 *, V3 *, V3 *);
f32 func_80058A00(f32, f32, f32);
void func_8005E1B4(V3 *, V3 *, s32, f32, s32, s32 *);
RC *P32 func_800F7FA8(s32);
RC *P32 func_800F7FC8(s32);
void func_800FFAFC(OB *);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
f32 sqrtf(f32);

void func_8012C390(WP * P32 w) {
    PS s;
    MT ms;
    MT ml;
    V3 old;
    V3 t;
    V3 u;
    OB *o;
    V3 *q;
    RC *p;
    s32 i, j, k, a, flag;
    f32 rad, sc;

    o = (OB *)w;
    rad = 0.0f;
    old = o->pos;
    for (j = 0; j < D_8017CC58; j++) {
        if (--w->f28C == 0) {
            o->f2B0 = func_800FFC78;
        }
        if (w->f28C == 16) {
            func_8009B7FC(o);
        }
        s.idx = w->f280;
        s.h[0] = w->f282;
        s.h[1] = w->f284;
        t.x = w->f264.x + w->f258.x;
        t.y = w->f264.y + w->f258.y;
        t.z = w->f264.z + w->f258.z;
        func_800F3840(&s, &t, &u, &w->f258);
        q = &s.p[s.idx];
        w->f264 = s.p[s.idx];
        w->f258 = s.n[s.idx];
        if (w->f28E != 0) {
            w->f258.x = -w->f258.x;
            w->f258.y = -w->f258.y;
            w->f258.z = -w->f258.z;
        }
        w->f280 = s.idx;
        w->f282 = s.h[0];
        w->f284 = s.h[1];
        w->f27C = (u16)s.f80;
        w->f258.x *= 100.0f;
        w->f258.y *= 100.0f;
        w->f258.z *= 100.0f;
        if (++w->f28A >= 12) {
            w->f28A = 0;
        }
        o->pos.x = func_80058A00(o->pos.x, q->x, 512.0f);
        o->pos.y = func_80058A00(o->pos.y, q->y, 512.0f);
        o->pos.z = func_80058A00(o->pos.z, q->z, 512.0f);
        w->f180[w->f28A >> 1] = o->pos;
        w->f1C8[w->f28A >> 1] = s.n[s.idx];
        w->f210[w->f28A >> 1] = s.q[s.idx];
        if (w->f28E != 0) {
            w->f1C8[w->f28A >> 1].x = -w->f1C8[w->f28A >> 1].x;
            w->f1C8[w->f28A >> 1].y = -w->f1C8[w->f28A >> 1].y;
            w->f1C8[w->f28A >> 1].z = -w->f1C8[w->f28A >> 1].z;
        }
        if (s.f78 < s.f7C) rad = s.f78; else rad = s.f7C;
        sc = rad * 0.014285714f;
        if (w->f28C >= 33) {
            w->f274 = func_80058A00(w->f274, sc, 256.0f);
        } else {
            w->f274 = func_80058A00(w->f274, 0.0f, 256.0f);
        }
        w->f286 -= 2;
    }
    if (w->f28C > 0) {
        a = 0x10000;
        if (w->f28C < 32) {
            a = w->f28C << 11;
        }
        old.x = (o->pos.x - old.x) / D_8017CC58;
        old.y = (o->pos.y - old.y) / D_8017CC58;
        old.z = (o->pos.z - old.z) / D_8017CC58;
        func_8005E1B4(&o->pos, &old, 78, 1.0f, a, &o->f2B8);
    }
    flag = 1;
    p = func_800F7FA8(w->f27C);
    if (p == 0) {
        flag = 0;
        p = func_800F7FC8(w->f27C);
        if (p == 0) {
            goto skip;
        }
    }
    while (p != 0) {
        if (D_80170880[0].f560 != w->f278) {
            t.x = p->pos.x - o->pos.x;
            t.z = p->pos.y - o->pos.y;
            t.y = p->pos.z - o->pos.z;
            if (sqrtf(t.x * t.x + t.y * t.y + t.z * t.z) <= rad) {
                p->f554 = 240.0f;
                p->f2F4 = 10;
                p->f5B0 = D_80091E74;
            }
        }
        p = p->f654;
        if (p == 0 && flag != 0) {
            flag--;
            p = func_800F7FC8(w->f27C);
        }
    }
skip:
    func_800FFAFC(o);
    if (o->f2BC == 0) {
        return;
    }
    sc = w->f274;
    k = w->f28A >> 1;
    for (i = 0; i < 6; i++) {
        func_80056E5C(&ms, sc, sc, sc);
        func_80058294(&ml, w->f1C8[k].x, w->f1C8[k].y, w->f1C8[k].z, -w->f210[k].x, -w->f210[k].y, -w->f210[k].z);
        func_80056EA8(&ms, &ml, &w->mt[i]);
        k--;
        if (k < 0) {
            k = 5;
        }
        sc *= 0.75f;
    }
}
