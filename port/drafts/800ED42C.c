typedef struct {
    u8 col[3];
    u8 p3;
    u8 colc[3];
    u8 p7;
    s8 dir[3];
    u8 pB;
    u8 pC[4];
}
LT;
typedef struct {
    s32 amb[2];
    LT l[7];
}
LB;
typedef struct LS_ {
    struct LS_ *P32 next;
    u8 pad4[4];
    u8 col[3];
    u8 padB;
    f32 x, y, z, r2;
    f32 ddx, ddy, ddz, cone;
    s32 type;
}
LS;
extern LS *P32 D_8017C93C;
extern s32 D_80091E70;
void func_80056788(f32 *x, f32 *y, f32 *z);
s32 func_800ED42C(s32 n, LB * P32 buf, f32 x, f32 y, f32 z, s32 * P32 w) {
    s32 k38_1;
    f32 d[3];
    LB *lb;
    LS *l;
    f32 r, d2, f, c, cr;
    s32 cg, cb, ccr, sum, i, mi, mn;

    lb = &buf[D_80091E70];
    l = D_8017C93C;
    if (l == 0) return n;
    k38_1 = 256;
    do {
        r = l->r2;
        d[0] = x - l->x;
        d[1] = y - l->y;
        d[2] = z - l->z;
        d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        if (d2 < r && d2 > 0.0f) {
            switch (l->type) {
                case 2: f = (r - d2) / r;
                c = (d[0] * l->ddx + d[1] * l->ddy + d[2] * l->ddz) / sqrtf(d2);
                goto spot;
                default: case 0: cr = l->col[0];
                f = (r - d2) / r;
                goto apply;
                case 1: c = ((d[0] * l->ddx + d[1] * l->ddy + d[2] * l->ddz) / sqrtf(d2) - 1.0f) * (d2 / r) + 1.0f;
                f = (r - d2) / r;
                spot: if (!(l->cone < c)) break;
                do {
                    f = f * ((c - l->cone) / (1.0f - l->cone));
                } while (0);
                cr = l->col[0];
                apply: ccr = cr * f;
                cg = l->col[1] * f;
                cb = l->col[2] * f;
                if (ccr >= k38_1) ccr = 255;
                if (cg >= k38_1) cg = 255;
                if (cb >= k38_1) cb = 255;
                sum = ccr + cg + cb;
                if (n < 7) {
                    func_80056788(&d[0], &d[1], &d[2]);
                    lb->l[n].col[0] = ccr;
                    lb->l[n].colc[0] = ccr;
                    do {
                        lb->l[n].col[1] = cg;
                    } while (0);
                    lb->l[n].colc[1] = cg;
                    lb->l[n].col[2] = cb;
                    lb->l[n].colc[2] = cb;
                    lb->l[n].dir[0] = d[0] * 128.0f;
                    lb->l[n].dir[1] = d[1] * 128.0f;
                    lb->l[n].dir[2] = d[2] * 128.0f;
                    w[n] = sum;
                    n++;
                }
                else {
                    mi = 0;
                    mn = w[0];
                    for (i = 0; i < 7; i++) {
                        if (w[i] < mn) {
                            mn = w[i];
                            mi = i;
                        }
                    }
                    if (mn < sum) {
                        func_80056788(&d[0], &d[1], &d[2]);
                        lb->l[mi].colc[2] = cb;
                        lb->l[mi].col[0] = ccr;
                        lb->l[mi].colc[0] = ccr;
                        lb->l[mi].col[1] = cg;
                        lb->l[mi].colc[1] = cg;
                        lb->l[mi].col[2] = cb;
                        lb->l[mi].dir[0] = d[0] * 128.0f;
                        lb->l[mi].dir[1] = d[1] * 128.0f;
                        lb->l[mi].dir[2] = d[2] * 128.0f;
                        w[mi] = ccr + cg + cb;
                    }
                }
                break;
            }
        }
        l = l->next;
    }
    while (l != 0);
    return n;
}
