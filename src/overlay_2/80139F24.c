typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s16 f0; s16 idx; s16 f4; s16 f6; V3 p[2]; V3 q[2]; V3 n[2]; V3 t[2]; V3 r[2]; s32 f80; s16 f84[2]; } PS;  /* (f84: 800F0600 writes it) */
typedef struct { u8 pad0[0x18]; s32 f18; u8 pad1C[0x34 - 0x1C]; void *P32 f34; } CL;
typedef struct { V3 f00; V3 f0C; V3 f18; s32 f24, f28, f2C, f30; s32 f34; s32 f38; } SP;
typedef struct { u8 pad0[0x60]; MT f60; MT fA0; MT fE0; } HM;
typedef struct { u8 pad0[0x298]; V3 pos; u8 pad2A4[0x2B0 - 0x2A4]; void *P32 f2B0; u8 pad2B4[0x2BC - 0x2B4]; s32 f2BC; } OB;
typedef struct {
    u8 pad0[0x108];
    MT f108;
    MT f148;
    s32 f188, f18C, f190, f194;
    V3 f198;
    V3 f1A4;
    V3 vel;
    V3 f1BC;
    V3 f1C8;
    V3 f1D4;
    V3 f1E0;
    V3 f1EC;
    V3 f1F8;
    HM *P32 f204;
    f32 f208;
    f32 f20C;
    s32 f210;
    s32 f214;
    s32 f218;
    s32 f21C;
    s32 f220;
} WP;
extern s32 D_8017CC58;
void func_800FFC78(OB *);
void func_800F1604(PS *, V3 *, V3 *);
void func_800FDA98(V3 *, V3 *, s32, CL *);
void func_80057B74(V3 *, V3 *, V3 *);
void func_80056788(f32 *, f32 *, f32 *);
void func_800576FC(MT *, V3 *, V3 *);
void func_8010D09C(SP *, V3 *, s32, s32);
void func_80101474(s32, V3 *, V3 *, V3 *);
void func_800FFAFC(OB *);
void func_80056A90(MT *, f32, f32, f32);
void func_80056E5C(MT *, f32, f32, f32);
void func_80058294(MT *, f32, f32, f32, f32, f32, f32);
void func_80056EA8(MT *, MT *, MT *);
f32 sqrtf(f32);

void func_80139F24(WP * P32 w) {
    V3 tmp;
    V3 old;
    PS s;
    CL col;
    SP sp;
    MT ms;
    MT ml;
    MT mi;
    V3 d;
    V3 a;
    V3 b;
    V3 u;
    V3 f;
    OB *e;
    MT *m1;
    MT *m2;
    s32 i;

    e = (OB *)w;
    if (w->f21C == 0) {
        s.idx = w->f188;
        s.f4 = w->f18C;
        s.f6 = w->f190;
        old = e->pos;
        e->pos.x += w->vel.x * D_8017CC58;
        e->pos.y += w->vel.y * D_8017CC58;
        e->pos.z += w->vel.z * D_8017CC58;
        func_800F1604(&s, &e->pos, &tmp);
        w->vel.x += tmp.x * D_8017CC58;
        w->vel.y += tmp.y * D_8017CC58;
        w->vel.z += tmp.z * D_8017CC58;
        func_800FDA98(&old, &e->pos, 1, &col);
        if (col.f34 != 0) {
            w->f204 = col.f34;
            switch (col.f18) {
            case 0:
                w->f21C = 1;
                func_80057B74(&s.t[s.idx], &s.n[s.idx], &w->f1BC);
                w->f1C8 = s.n[s.idx];
                func_80056788(&w->f1BC.x, &w->f1BC.y, &w->f1BC.z);
                func_800576FC(&((HM *)col.f34)->f60, &e->pos, &a);
                e->pos = a;
                e->pos.x -= w->f1BC.x * -27.820839f;
                e->pos.y -= w->f1BC.y * -27.820839f;
                e->pos.z -= w->f1BC.z * -27.820839f;
                break;
            case 15:
                e->f2B0 = func_800FFC78;
                break;
            }
        } else {
            d.x = e->pos.x - s.p[s.idx].x;
            d.y = e->pos.y - s.p[s.idx].y;
            d.z = e->pos.z - s.p[s.idx].z;
            if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) > 3072.0f) {
                e->f2B0 = func_800FFC78;
            }
        }
        w->f188 = s.idx;
        w->f18C = s.f4;
        w->f190 = s.f6;
        w->f194 = (u16)s.f80;
    } else {
        for (i = 0; i < D_8017CC58; i++) {
            if (w->f214 != 0) {
                w->f214--;
            }
            w->f1EC.x += w->f1F8.x;
            w->f1EC.y += w->f1F8.y;
            w->f1EC.z += w->f1F8.z;
            w->f20C += 20.0f;
            if (w->f208 <= w->f20C) {
                if (w->f218 == 0) {
                    w->f218 = 1;
                    w->f1EC = w->f1E0;
                } else {
                    w->f218 = 0;
                    w->f1EC = w->f1D4;
                }
                w->f20C = 0;
                w->f1F8.x = -w->f1F8.x;
                w->f1F8.y = -w->f1F8.y;
                w->f1F8.z = -w->f1F8.z;
            }
            if (w->f210 != 0) {
                w->f210--;
                continue;
            }
            w->f210 = 5;
            w->f214 = 3;
            func_800576FC(&w->f204->fA0, &e->pos, &a);
            func_800576FC(&w->f204->fA0, &w->f1EC, &b);
            sp.f18 = a;
            sp.f18.x += w->f1BC.x * 11.914634f;
            sp.f18.y += w->f1BC.y * 11.914634f;
            sp.f18.z += w->f1BC.z * 11.914634f;
            sp.f0C = w->f1BC;
            sp.f00.x = b.x - a.x;
            sp.f00.y = b.y - a.y;
            sp.f00.z = b.z - a.z;
            sp.f24 = w->f188;
            sp.f28 = w->f18C;
            sp.f2C = w->f190;
            sp.f30 = w->f194;
            sp.f38 = 0;
            sp.f34 = -1;
            func_8010D09C(&sp, &a, 5, 0);
        }
    }
    w->f220 -= D_8017CC58;
    if (w->f220 <= 0) {
        e->f2B0 = func_800FFC78;
        func_800576FC(&w->f204->fA0, &e->pos, &a);
        func_80101474(0, &a, &w->f1C8, &w->f1BC);
    }
    func_800FFAFC(e);
    if (e->f2BC == 0) {
        return;
    }
    if (w->f204 == 0) {
        func_80056A90(&mi, 0.0f, 0.0f, 0.0f);
        m1 = &mi;
        m2 = m1;
    } else {
        m1 = &w->f204->fA0;
        m2 = &w->f204->fE0;
    }
    func_800576FC(m2, &w->f1C8, &u);
    func_800576FC(m2, &w->f1BC, &f);
    func_80056E5C(&ms, 1.5f, 1.5f, 1.5f);
    func_80058294(&ml, u.x, u.y, u.z, f.x, f.y, f.z);
    func_80056EA8(&ms, &ml, &w->f108);
    func_800576FC(m1, &e->pos, &a);
    func_800576FC(m1, &w->f1EC, &b);
    d.x = a.x + f.x * 11.914634f;
    d.y = a.y + f.y * 11.914634f;
    d.z = a.z + f.z * 11.914634f;
    d.x -= b.x;
    d.y -= b.y;
    d.z -= b.z;
    func_80058294(&ml, d.x, d.y, d.z, f.x, f.y, f.z);
    func_80056EA8(&ms, &ml, &w->f148);
    if (w->f214 != 0) {
        d.x = -0.002417f;
        d.y = 11.9143295f;
        d.z = 32.293858f;
        func_800576FC(&w->f148, &d, &w->f1A4);
        w->f1A4.x += a.x;
        w->f1A4.y += a.y;
        w->f1A4.z += a.z;
    }
    w->f198 = a;
}
