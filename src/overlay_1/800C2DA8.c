typedef struct { s16 x, y, z, flag; s16 s, t; u8 r, g, b, a; } Vtx;
typedef struct { f32 m[4][4]; } MT;
typedef struct { s32 type; f32 pos[3]; f32 dir[3]; f32 rad; f32 cone; s32 exp; f32 r, g, b, a; } LT;
typedef struct { u8 pad[0x40]; f32 r, g, b, a; } CS;
extern s32 D_800E1F8C;
extern LT *P32 D_800E49A8[];
extern s32 D_80092B60, D_80092B64;
extern f32 D_800E1F7C;
void func_800C2D14(MT *, f32 *, f32 *);
/* the code reads dir through pos[1] (the N64 stack puts dir right after pos); the PC names it */
#ifdef TARGET_PC
#define POSDIR(k) ((k) ? dir : pos)
#else
#define POSDIR(k) ((f32 (*)[16][3])pos)[k]
#endif
f32 sqrtf(f32);

void func_800C2DA8(Vtx * P32 vtx, f32 (*P32 nrm)[3], s32 n, MT * P32 mtx, MT * P32 rot, CS * P32 cs) {
#ifdef TARGET_PC
    f32 (*acc)[4] = _alloca(n * sizeof(*acc));
#else
    f32 acc[n][4];
#endif
    f32 pos[16][3];
    f32 dir[16][3];
    f32 rad[16];
    f32 d[3];
    f32 cr[16];
    f32 cg[16];
    f32 cb[16];
    f32 ca[16];
    s32 i, j, k;
    f32 f, dist, c, cone, s;
    LT *l;
    LT *l2;
    LT *m;
    Vtx *v;

    for (j = 0; j < n; j++) {
        acc[j][0] = 0;
        acc[j][1] = 0;
        acc[j][2] = 0;
        acc[j][3] = 0;
    }
    for (j = 0; j < D_800E1F8C; j++) {
        l = D_800E49A8[j];
        if (l->type >= 1 && l->type <= 3) {
            func_800C2D14(mtx, l->pos, pos[j]);
            pos[j][0] *= 65536.0f;
            pos[j][1] *= 65536.0f;
            pos[j][2] *= 65536.0f;
        }
        if (D_800E49A8[j]->type == 0 || D_800E49A8[j]->type == 2 || D_800E49A8[j]->type == 3) {
            func_800C2D14(rot, D_800E49A8[j]->dir, dir[j]);
        }
        l2 = D_800E49A8[j];
        if (l2->type == 1 || l2->type == 3) {
            dist = sqrtf(mtx->m[0][0] * mtx->m[0][0] + mtx->m[1][0] * mtx->m[1][0] + mtx->m[2][0] * mtx->m[2][0]);
            if (0.0001f < dist) {
                rad[j] = l2->rad / dist;
            } else {
                rad[j] = l2->rad * 256.0f;
            }
        }
        cr[j] = D_800E49A8[j]->r * cs->r;
        cg[j] = D_800E49A8[j]->g * cs->g;
        cb[j] = D_800E49A8[j]->b * cs->b;
        ca[j] = D_800E49A8[j]->a * cs->a;
    }
    for (i = 0; i < D_800E1F8C; i++) {
        m = D_800E49A8[i];
        switch ((u32)m->type) {
        case 0:
            for (j = 0; j < n; j++) {
                f = -(POSDIR(1)[i][0] * nrm[j][0] + POSDIR(1)[i][1] * nrm[j][1] + POSDIR(1)[i][2] * nrm[j][2]);
                if (f > 0.0f) {
                    for (k = 0; k < m->exp; k++) {
                        f *= f;
                    }
                    acc[j][0] += cr[i] * f;
                    acc[j][1] += cg[i] * f;
                    acc[j][2] += cb[i] * f;
                    acc[j][3] += ca[i] * f;
                }
            }
            break;
        case 1:
            for (j = 0; j < n; j++) {
                d[0] = POSDIR(0)[i][0] - vtx[j].x;
                d[1] = POSDIR(0)[i][1] - vtx[j].y;
                d[2] = POSDIR(0)[i][2] - vtx[j].z;
                f = d[0] * nrm[j][0] + d[1] * nrm[j][1] + d[2] * nrm[j][2];
                if (f > 0.0f) {
                    dist = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
                    if (!(rad[i] <= dist) && !(dist < 0.0001f)) {
                        f = f * (1.0f - dist / rad[i]) / dist;
                        acc[j][0] += cr[i] * f;
                        acc[j][1] += cg[i] * f;
                        acc[j][2] += cb[i] * f;
                        acc[j][3] += ca[i] * f;
                    }
                }
            }
            break;
        case 2:
            for (j = 0; j < n; j++) {
                d[0] = POSDIR(0)[i][0] - vtx[j].x;
                d[1] = POSDIR(0)[i][1] - vtx[j].y;
                d[2] = POSDIR(0)[i][2] - vtx[j].z;
                f = d[0] * nrm[j][0] + d[1] * nrm[j][1] + d[2] * nrm[j][2];
                if (f > 0.0f) {
                    dist = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
                    if (0.0001f < dist) {
                        cone = m->cone;
                        c = -(d[0] * POSDIR(1)[i][0] + d[1] * POSDIR(1)[i][1] + d[2] * POSDIR(1)[i][2]) / dist;
                        f = f / dist;
                        if (1.0f - cone < c) {
                            f *= (c + cone - 1.0f) / cone;
                            acc[j][0] += cr[i] * f;
                            acc[j][1] += cg[i] * f;
                            acc[j][2] += cb[i] * f;
                            acc[j][3] += ca[i] * f;
                        }
                    }
                }
            }
            break;
        case 3:
            for (j = 0; j < n; j++) {
                d[0] = POSDIR(0)[i][0] - vtx[j].x;
                d[1] = POSDIR(0)[i][1] - vtx[j].y;
                d[2] = POSDIR(0)[i][2] - vtx[j].z;
                f = -(d[0] * POSDIR(1)[i][0] + d[1] * POSDIR(1)[i][1] + d[2] * POSDIR(1)[i][2]);
                d[0] = POSDIR(0)[i][0] + dir[i][0] * f - vtx[j].x;
                d[1] = POSDIR(0)[i][1] + dir[i][1] * f - vtx[j].y;
                d[2] = POSDIR(0)[i][2] + dir[i][2] * f - vtx[j].z;
                dist = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
                if (!(rad[i] <= dist)) {
                    dist = 1.0f - dist / rad[i];
                    acc[j][0] += cr[i] * dist;
                    acc[j][1] += cg[i] * dist;
                    acc[j][2] += cb[i] * dist;
                    acc[j][3] += ca[i] * dist;
                }
            }
            break;
        }
    }
    if (D_80092B60 != 0 || D_80092B64 != 0) {
        dist = 255.0f - D_800E1F7C * 1.1f;
        { f32 x = dist * 0.003921569f;
        if (!(x <= 255.0f)) {
            x = 255.0f;
        }
        if (x <= 0.0f) {
            dist = 0.0f;
        } else {
            dist = dist * 0.003921569f;
            if (!(dist <= 255.0f)) {
                dist = 255.0f;
            }
        } }
        for (j = 0; j < n; j++) { v = &vtx[j];
            { u8 *q = &v->r; s = acc[j][0] * dist; if (!(s <= 255.0f)) s = 255.0f; *q = (u32)s; }
            { u8 *q = &v->g; s = acc[j][1] * dist; if (!(s <= 255.0f)) s = 255.0f; *q = (u32)s; }
            { u8 *q = &v->b; s = acc[j][2] * dist; if (!(s <= 255.0f)) s = 255.0f; *q = (u32)s; }
            { u8 *q = &v->a; s = acc[j][3] * dist; if (!(s <= 255.0f)) s = 255.0f; *q = (u32)s; }
        }
    } else {
        for (j = 0; j < n; j++) { v = &vtx[j];
            { u8 *q = &v->r; s = acc[j][0]; if (!(s <= 255.0f)) s = 255.0f; *q = (u32)s; }
            { u8 *q = &v->g; s = acc[j][1]; if (!(s <= 255.0f)) s = 255.0f; *q = (u32)s; }
            { u8 *q = &v->b; s = acc[j][2]; if (!(s <= 255.0f)) s = 255.0f; *q = (u32)s; }
            { u8 *q = &v->a; s = acc[j][3] + D_800E1F7C * 1.1f; if (!(s <= 255.0f)) s = 255.0f; *q = (u32)s; }
        }
    }
}
