typedef struct { s16 f0, idx, f4, f6; Vec3f a[2], b[2], c[2]; } TP;
s32 func_800F1604(TP *, Vec3f *, Vec3f *);

static inline f32 dot3(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

s32 func_800F3840(TP * P32 t, Vec3f * P32 p, Vec3f * P32 q, Vec3f * P32 v) {
    s32 r;
    Vec3f *c;

    r = func_800F1604(t, p, q);
    if (t->f4 != -1 && t->f6 != -1) {
        s32 k = t->idx;
        if (dot3(v, &t->c[k]) < 0.0f && 0.0f < dot3(v, &t->c[k ^ 1])) {
            t->idx ^= 1;
        }
    }
    return r;
}