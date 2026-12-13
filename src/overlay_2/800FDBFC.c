typedef struct { f32 m[16]; } MT;
typedef struct { u8 pad[96]; MT m96, m160, m224, m288; } MD;
typedef struct { Vec3f p, n; s32 f18, f1C, f20, f24; u8 pad28[4]; s32 f2C; u8 pad30[4]; MD *P32 m; } HR;
void func_800576FC(MT *, Vec3f *, Vec3f *);
void func_800FC670(MD *, Vec3f *, Vec3f *, s32, HR *, MT *, s32);
void func_800FDA98(Vec3f *, Vec3f *, s32, HR *);

s32 func_800FDBFC(Vec3f * P32 a, Vec3f * P32 b, s32 c, HR * P32 h) {
    Vec3f la;
    Vec3f lb;
    MD *m;
    s32 prev;

    prev = h->f20;
    h->f20 = -1;
    if (prev == -1) {
        func_800FDA98(a, b, c, h);
        return 1;
    }
    {
        m = h->m;
        h->p.x = 0.0f;
        h->p.y = 0.0f;
        h->p.z = 0.0f;
        h->n.x = 0.0f;
        h->n.y = 0.0f;
        h->n.z = 0.0f;
        h->f18 = -1;
        h->f1C = 0;
        h->f24 = 0;
        h->f2C = 0;
        func_800576FC(&m->m288, a, &la);
        func_800576FC(&m->m96, b, &lb);
        func_800FC670(h->m, &la, &lb, c, h, &m->m224, prev);
        func_800576FC(&m->m160, &lb, b);
        if (h->f20 == -1) {
            func_800FDA98(a, b, c, h);
            return 1;
        }
        h->p.x += h->n.x;
        h->p.y += h->n.y;
        h->p.z += h->n.z;
        return 0;
    }
}