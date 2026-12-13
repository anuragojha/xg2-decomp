typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MS;

#define FM(p_, q_) ((s32)(((s64)(p_) * (q_)) >> 12))

void func_800B03B4(MS * P32 a, s32 x, s32 y, s32 z) {
    a->t[0] += FM(a->m[0][0], x) + FM(a->m[0][1], y) + FM(a->m[0][2], z);
    a->t[1] += FM(a->m[1][0], x) + FM(a->m[1][1], y) + FM(a->m[1][2], z);
    a->t[2] += FM(a->m[2][0], x) + FM(a->m[2][1], y) + FM(a->m[2][2], z);
}
