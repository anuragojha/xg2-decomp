/* CC_FLAGS: -fforce-addr */
typedef struct { u8 col[3]; u8 p3; u8 colc[3]; u8 p7; s8 dir[3]; u8 pB; u8 pC[4]; } LT;
typedef struct { s32 amb[2]; LT l[7]; } LB;
typedef struct { LB buf[2]; s32 padF0[2]; s32 count[2]; s32 frame[2]; } LS;
typedef struct { s32 x, y, z; s16 r1, r0; u8 r, g, b; } EN;
typedef struct { EN *P32 *P32 list; s16 flags; u8 ymax, ymin; } GR;
typedef struct { s32 f0, cell, nx, nz, ox, oy, oz; GR *P32 *P32 cells; u8 pad[0x168 - 0x20]; s32 f168; } TR;
typedef struct { u8 pad[8]; TR *P32 tr; } TW;
typedef struct { f32 x, y, z; } V3;
extern s32 D_80091E70, D_80091E74, D_8014D64C;
extern f32 D_80174728;
extern TW *P32 D_8017CCB8;
s32 func_800ED42C(s32, LS *, f32, f32, f32, void *);
void func_800EE000(LS *ls, f32 x, f32 y, f32 z);
void func_80056788(f32 *, f32 *, f32 *);
f32 sqrtf(f32);

#define SETL(lt, e, f, d) (lt).col[0] = (e)->r * (f); (lt).colc[0] = (e)->r * (f); (lt).col[1] = (e)->g * (f); (lt).colc[1] = (e)->g * (f); (lt).col[2] = (e)->b * (f); (lt).colc[2] = (e)->b * (f); (lt).dir[0] = dx * 128.0f; (lt).dir[1] = dy * 128.0f; (lt).dir[2] = dz * 128.0f;

void func_800EE224(LS * P32 ls, f32 px, f32 py, f32 pz) {
    s32 w[7];
    f32 dx, dy, dz;
    s32 old;
    TW *tw;
    TR *tr;
    LB *lb;
    GR *gr;
    GR *g;
    EN *P32 *pl;
    EN *e;
    s16 x, y, z;
    s32 j, k, i, mi, min;
    s32 nx, nz;
    GR *P32 *cells;
    f32 len, f;

    if (D_8017CCB8->tr->f168 != 0) {
        func_800EE000(ls, px, py, pz);
        return;
    }
    if (ls->frame[D_80091E70] == D_80091E74) {
        return;
    }
    ls->frame[D_80091E70] = D_80091E74;
    if (D_8017CCB8->tr->cells == 0) {
        if (D_80174728 != 0.0f) {
            return;
        }
        return;
    }
    lb = &ls->buf[D_80091E70];
    lb->l[0].col[0] = 0;
    lb->l[0].col[1] = 0;
    lb->l[0].col[2] = 0;
    lb->l[0].colc[0] = 0;
    lb->l[0].colc[1] = 0;
    lb->l[0].colc[2] = 0;
    tr = D_8017CCB8->tr;
    x = (s32)(px - tr->ox) / tr->cell;
    y = (s32)(py - tr->oy) / tr->cell;
    z = (s32)(pz - tr->oz) / tr->cell;
    nx = tr->nx;
    cells = tr->cells;
    nz = tr->nz;
    if (x >= nx || x < 0 || z >= nz || z < 0) {
        return;
    }
    old = ls->count[D_80091E70];
    gr = (cells + x)[z * nx];
    D_8014D64C = 0;
    if (gr != 0) {
        for (g = gr; g->list != 0; g++) {
            if (!(g->flags & 0x8000) || y < g->ymin || g->ymax < y) {
                continue;
            }
            pl = g->list;
            for (j = 0; j < (g->flags & 0x7FFF); pl++, j++) {
                e = *pl;
                dx = px - e->x;
                dy = py - e->y;
                dz = pz - e->z;
                len = sqrtf(dx * dx + dy * dy + dz * dz);
                if (len < e->r1) {
                    if (len < e->r0 || e->r0 == e->r1) {
                        f = 1.0f;
                    } else {
                        f = (e->r1 - len) / (e->r1 - e->r0);
                    }
                    if (D_80174728 < 1.0f) {
                        f *= D_80174728;
                    }
                    func_80056788(&dx, &dy, &dz);
                    k = (e->r + e->g + e->b) * f;
                    if (k == 0) {
                        continue;
                    }
                    if (D_8014D64C < 7) {
                        SETL(lb->l[D_8014D64C], e, f, d);
                        w[D_8014D64C] = k;
                        D_8014D64C++;
                    } else {
                        min = w[0];
                        mi = 0;
                        for (i = 0; i < 7; i++) {
                            if (w[i] < min) {
                                min = w[i];
                                mi = i;
                            }
                        }
                        if (min < k) {
                            SETL(lb->l[mi], e, f, d);
                            w[mi] = k;
                        }
                    }
                }
            }
        }
    }
    j = func_800ED42C(D_8014D64C, ls, px, py, pz, w);
    D_8014D64C = j;
    for (; j < old; j++) {
        lb->l[j].col[0] = 0;
        lb->l[j].col[1] = 0;
        lb->l[j].col[2] = 0;
        lb->l[j].colc[0] = 0;
        lb->l[j].colc[1] = 0;
        lb->l[j].colc[2] = 0;
    }
    ls->count[D_80091E70] = D_8014D64C;
}
