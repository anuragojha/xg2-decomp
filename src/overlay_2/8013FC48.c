typedef struct { s16 f0, idx, n[2]; Vec3f a[2], b[2], c[2], d[2]; f32 len[2], t[2], f78, f7C; s32 f80; u8 pad84[4]; } TP;
typedef struct { u8 pad[24]; s32 f18; u8 pad1C[24]; s32 f34; } HI;
typedef struct { u8 pad[944]; TP trk; } PL;
typedef struct {
    u8 pad0[456];
    Vec3f f1C8;
    Vec3f f1D4;
    Vec3f f1E0;
    Vec3f f1EC;
    Vec3f f1F8;
    Vec3f f204;
    Vec3f f210;
    Vec3f f21C;
    Vec3f f228;
    Vec3f f234;
    u8 pad240[24];
    s32 f258;
    f32 f25C;
    f32 f260;
    f32 f264;
    f32 f268;
    s32 f26C;
    s32 f270;
    s32 f274;
    s16 f278;
    s16 f27A;
    s16 f27C;
    s16 f27E;
    s16 f280;
    s16 f282;
    s16 f284;
    s16 f286;
    u8 pad288[16];
    Vec3f pos;
    u8 pad2A4[4];
    s16 f2A8;
    u8 pad2AA[6];
    void *P32 f2B0;
    void *P32 f2B4;
} OB;
extern s32 D_80091E70;
OB *P32 func_800FF954(s32);
void func_80140284();
void func_80140C94();
void func_8004E594(OB *);
void func_80056788(f32 *, f32 *, f32 *);
void func_80057B74(f32 *, f32 *, f32 *);
void func_800FDA98(Vec3f *, Vec3f *, s32, HI *);
s32 func_800F1604(TP *, Vec3f *, Vec3f *);
void func_800F1B64(OB *, TP *);
void func_8009B718(PL *, OB *, s32);
void func_8005E004(PL *, s32);

void func_8013FC48(PL * P32 r, Vec3f * P32 a, Vec3f * P32 b) {
    Vec3f v;
    Vec3f dir;
    HI hi;
    TP tp;
    OB *o, *p;
    f32 fa, fb, dot, w, dd;
    s32 k, m;

    o = func_800FF954(29);
    if (o == 0) {
        return;
    }
    o->f2A8 = 3;
    o->f2B0 = func_80140284;
    o->f2B4 = func_80140C94;
    p = o;
    p->f1F8.x = a->x;
    p->f1F8.y = a->y;
    p->f1F8.z = a->z;
    p->f204.x = b->x;
    p->f204.y = b->y;
    p->f204.z = b->z;
    p->f210 = p->f1F8;
    p->f21C = p->f204;
    func_8004E594(o);
    p->pos = r->trk.a[r->trk.idx];
    p->f1D4 = r->trk.c[r->trk.idx];
    p->f1EC = r->trk.b[r->trk.idx];
    p->f1E0 = r->trk.d[r->trk.idx];
    dir = p->f1E0;
    fb = r->trk.f7C;
    fa = r->trk.f78;
    func_80056788(&p->f1EC.x, &p->f1EC.y, &p->f1EC.z);
    p->f1C8.x = p->f1EC.x;
    p->f1C8.y = p->f1EC.y;
    p->f1C8.z = p->f1EC.z;
    p->f1EC.x = -p->f1EC.x;
    p->f1EC.y = -p->f1EC.y;
    p->f1EC.z = -p->f1EC.z;
    k = (s16)(r->trk.idx ^ 1);
    m = r->trk.n[k];
    if (m != -1 && r->trk.n[r->trk.idx] != m) {
        func_800FDA98(&r->trk.a[r->trk.idx], &r->trk.a[k], 1, &hi);
        if (hi.f18 <= 0) {
            tp = r->trk;
            tp.idx ^= 1;
            func_800F1604(&tp, &tp.a[tp.idx], &v);
            v.x = r->trk.a[r->trk.idx].x - tp.a[tp.idx].x;
            v.y = r->trk.a[r->trk.idx].y - tp.a[tp.idx].y;
            v.z = r->trk.a[r->trk.idx].z - tp.a[tp.idx].z;
            dot = v.x * dir.x + v.y * dir.y + v.z * dir.z;
            dd = dot;
            if (dot < 0.0f) {
                fa = tp.f78 - dot;
                dir.x = -v.x;
                dir.y = -v.y;
                dir.z = -v.z;
            } else {
                fb = dd + tp.f7C;
                dir = v;
            }
            func_80056788(&dir.x, &dir.y, &dir.z);
            func_80057B74(&p->f1EC.x, &dir.x, &p->f1D4.x);
            p->f1E0 = dir;
        }
    }
    p->f228.x = o->pos.x + dir.x * -fb;
    p->f228.y = o->pos.y + dir.y * -fb;
    p->f228.z = o->pos.z + dir.z * -fb;
    p->f234.x = o->pos.x + dir.x * fa;
    p->f234.y = o->pos.y + dir.y * fa;
    p->f234.z = o->pos.z + dir.z * fa;
    w = fb + fa;
    p->f286 = 0;
    p->f25C = 1.0f;
    p->f260 = 0.1f;
    p->f282 = 0;
    p->f284 = 0;
    p->f268 = w;
    p->f27E = 0;
    p->f280 = 1000;
    p->f264 = w * 0.0044444446f;
    o->pos.x = (p->f1F8.x - p->f204.x) * 0.5f + p->f204.x;
    o->pos.y = (p->f1F8.y - p->f204.y) * 0.5f + p->f204.y;
    o->pos.z = (p->f1F8.z - p->f204.z) * 0.5f + p->f204.z;
    v.x = o->pos.x + p->f1EC.x * 100.0f;
    v.y = o->pos.y + p->f1EC.y * 100.0f;
    v.z = o->pos.z + p->f1EC.z * 100.0f;
    func_800FDA98(&v, &o->pos, 1, &hi);
    if (hi.f34 != 0) {
        p->f27E = 1;
        p->f258 = hi.f34;
    } else {
        p->f258 = 0;
    }
    func_800F1B64(p, &r->trk);
    D_80091E70 ^= 1;
    func_800F1B64(p, &r->trk);
    p->f278 = r->trk.idx;
    p->f27A = r->trk.n[0];
    p->f27C = r->trk.n[1];
    D_80091E70 ^= 1;
    p->f274 = (u16)r->trk.f80;
    func_8009B718(r, o, 0);
    func_8005E004(r, 51);
    p->f26C = 0;
    p->f270 = 0;
}