typedef struct { u16 f0; u8 f2; u8 f3; u16 f4; u16 f6; union { s8 b[4]; s16 h; } n; } CT;
typedef struct { s16 a, b; } AJ;
typedef struct { s16 x; s16 y; s16 z; } V6;
typedef struct { u32 base; s32 ox; s32 oy; s32 oz; } CG;
typedef struct { Vec3f p; u8 padC[0x18 - 0xC]; s32 f18; u32 f1C; s32 f20; CT *P32 f24; CG *P32 f28; CT *P32 f2C; CG *P32 f30; s32 f34; } CR;
typedef struct {
    Vec3f *P32 from;
    Vec3f *P32 to;
    s32 rad;
    CR *P32 out;
    u8 pad10[0x30 - 0x10];
    CT *P32 tris;
    CG *P32 grps;
    Vec3f *P32 nrm;
    s32 f3C;
    f32 *P32 mtx;
    u16 *P32 nodes;
    u16 *P32 leaves;
    CT *P32 *P32 cur;
    CT *P32 *P32 end;
    u8 pad54[4];
    Vec3f *P32 f58;
    Vec3f *P32 f5C;
    AJ *P32 adj;
    s32 f64;
} CS;
extern CG *P32 D_80163B1C;
extern s32 D_80091FD0;
void func_800576FC(f32 *m, f32 *v, f32 *o);
void func_80056788(f32 *x, f32 *y, f32 *z);

inline float inline_fn(f32 arg0, f32 arg1)
{
  return arg0 - arg1;
}

void func_800F9C98(CS * P32 s, s32 node, s32 depth) {
    f32 hit[3];
    f32 *h;
    CT *t;
    CG *g2;
    Vec3f *nm;
    V6 *v0;
    V6 *v1;
    V6 *v2;
    u32 base;
    u32 hi;
    s32 fl, k, in, e, ty, a, j, nb;
    s32 fl_c85;
    f32 x0, y0, z0, d1, d2, r;
    f32 u0, u1, u2, w0, w1, w2;

    t = &s->tris[node];
    base = s->grps[t->f4 & 0x7FFF].base;
    hi = base & 0x80000000;
    base |= 0x80000000;
    if (hi) {
        v0 = (V6 *)(base + (t->f0 & 0x1F) * 6);
        v1 = (V6 *)(base + ((t->f0 & 0x3E0) >> 5) * 6);
        v2 = (V6 *)(base + ((t->f0 & 0x7C00) >> 10) * 6);
    } else {
        v0 = (V6 *)(base + (t->f0 & 0x1F) * 16);
        v1 = (V6 *)(base + ((t->f0 & 0x3E0) >> 1));
        v2 = (V6 *)(base + ((t->f0 & 0x7C00) >> 6));
    }
    nm = &s->nrm[t->f6];
    k = t->f4 & 0x7FFF;
    x0 = v0->x + s->grps[k].ox;
    y0 = v0->y + s->grps[k].oy;
    z0 = v0->z + s->grps[k].oz;
    d1 = (s->from->x - x0) * nm->x + (s->from->y - y0) * nm->y + (s->from->z - z0) * nm->z;
    if (d1 < s->rad) {
        d2 = (s->to->x - x0) * nm->x + (s->to->y - y0) * nm->y + (s->to->z - z0) * nm->z;
        if (d2 > 0.0f) {
            if (d1 < 0.0f) {
                r = d1 / (d1 - d2);
                hit[0] = s->from->x - (s->from->x - s->to->x) * r;
                hit[1] = s->from->y - (s->from->y - s->to->y) * r;
                hit[2] = s->from->z - (s->from->z - s->to->z) * r;
            } else {
                hit[0] = s->from->x - nm->x * d1;
                hit[1] = s->from->y - nm->y * d1;
                hit[2] = s->from->z - nm->z * d1;
            }
            h = hit;
            g2 = (CG *)(((t->f4 & 0x7FFF) * 16) + (u32)s->grps);
            fl = t->f3;
            if (fl & 0x80) {
                do {
                    u0 = (v0->y + g2->oy) - hit[1];
                } while (0);
                u1 = (v1->y + g2->oy) - hit[1];
                u2 = (v2->y + g2->oy) - hit[1];
            } else {
                u0 = (v0->x + g2->ox) - hit[0];
                u1 = (v1->x + g2->ox) - hit[0];
                u2 = (v2->x + g2->ox) - hit[0];
            }
            fl_c85 = fl;
            if (fl_c85 & 0x40) {
                w0 = (v0->y + g2->oy) - h[1];
                w1 = (v1->y + g2->oy) - h[1];
                w2 = (v2->y + g2->oy) - h[1];
            } else {
                w0 = (v0->z + g2->oz) - h[2];
                w1 = (v1->z + g2->oz) - h[2];
                w2 = (v2->z + g2->oz) - h[2];
            }
            if (!(fl_c85 & 0x20)) {
                if ((u0 * (w1 - w0)) < ((u1 - u0) * w0)) {
                    in = 0;
                } else if ((u1 * (w2 - w1)) < ((u2 - u1) * w1)) {
                    in = 0;
                } else if ((u2 * (w0 - w2)) < ((u0 - u2) * w2)) {
                    in = 0;
                } else {
                    in = 1;
                }
            } else {
                in = 0;
                if (!((((u0 * (w1 - w0)) > ((u1 - u0) * w0)) || ((u1 * (w2 - w1)) > ((u2 - u1) * w1))) || ((u2 * (w0 - w2)) > ((u0 - u2) * w2)))) {
                    in = 1;
                }
            }
            if (in != 0) {
                ty = t->f3 & 0x1F;
                if (ty != 15 && ty != 13 && ty != 2 && ty != 3) {
                    hit[0] = s->f58->x + s->f5C->x;
                    hit[1] = s->f58->y + s->f5C->y;
                    hit[2] = s->f58->z + s->f5C->z;
                    if (hit[0] * nm->x + hit[1] * nm->y + hit[2] * nm->z < 0.0f) {
                        func_80056788(&hit[0], &hit[1], &hit[2]);
                        r = hit[0] * nm->x + hit[1] * nm->y + hit[2] * nm->z;
                        hit[0] = nm->x - hit[0] * r;
                        hit[1] = nm->y - hit[1] * r;
                        hit[2] = nm->z - hit[2] * r;
                        r = hit[0] * nm->x + hit[1] * nm->y + hit[2] * nm->z;
                        r = (s->rad - d1) / r;
                        s->from->x += hit[0] * r;
                        s->from->y += hit[1] * r;
                        s->from->z += hit[2] * r;
                    } else {
                        s->from->x += nm->x * (s->rad - d1);
                        s->from->y += nm->y * (s->rad - d1);
                        s->from->z += nm->z * (s->rad - d1);
                    }
                    s->out->f20 = node;
                    s->out->f34 = s->f3C;
                }
                switch (ty) {
                case 2:
                    s->out->f24 = t;
                    s->out->f28 = &s->grps[t->f4 & 0x7FFF];
                    break;
                case 3:
                    s->out->f2C = t;
                    s->out->f30 = &s->grps[t->f4 & 0x7FFF];
                    break;
                case 13:
                case 15:
                    break;
                case 0:
                case 1:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                default:
                    s->f5C->x += nm->x * (s->rad - d1);
                    s->f5C->y += nm->y * (s->rad - d1);
                    s->f5C->z += nm->z * (s->rad - d1);
                    break;
                case 14:
                    s->f58->x += nm->x * (s->rad - d1);
                    s->f58->y += nm->y * (s->rad - d1);
                    s->f58->z += nm->z * (s->rad - d1);
                    break;
                }
                if (ty != 15 && ty != 13 && ty != 2 && ty != 3 && d1 < 0.0f && depth > 0) {
                    s32 fl_b;
                    hit[0] = s->from->x - nm->x * s->rad;
                    hit[1] = s->from->y - nm->y * s->rad;
                    hit[2] = s->from->z - nm->z * s->rad;
                    fl_b = t->f3;
                    if (fl_b & 0x80) {
                        u0 = (v0->y + g2->oy) - hit[1];
                        u1 = (v1->y + g2->oy) - hit[1];
                        u2 = (v2->y + g2->oy) - hit[1];
                    } else {
                        u0 = (v0->x + g2->ox) - hit[0];
                        u1 = (v1->x + g2->ox) - hit[0];
                        u2 = (v2->x + g2->ox) - hit[0];
                    }
                    if (fl_b & 0x40) {
                        w0 = (v0->y + g2->oy) - h[1];
                        w1 = (v1->y + g2->oy) - h[1];
                        w2 = (v2->y + g2->oy) - h[1];
                    } else {
                        w0 = (v0->z + g2->oz) - h[2];
                        w1 = (v1->z + g2->oz) - h[2];
                        w2 = (v2->z + g2->oz) - h[2];
                    }
                    if (fl_b & 0x20) {
                        if (((u1 - u0) * w0) < (u0 * (w1 - w0))) {
                            e = 1;
                        } else if (((u2 - u1) * w1) < (u1 * (w2 - w1))) {
                            e = 2;
                        } else if (((u0 - u2) * w2) < (u2 * (w0 - w2))) {
                            e = 3;
                        } else {
                            e = 0;
                        }
                    } else {
                        if ((u0 * (w1 - w0)) < ((u1 - u0) * w0)) {
                            e = 1;
                        } else if ((u1 * (w2 - w1)) < ((u2 - u1) * w1)) {
                            e = 2;
                        } else if ((u2 * (w0 - w2)) >= ((u0 - u2) * w2)) {
                            e = 0;
                        } else {
                            e = 3;
                        }
                    }
                    if (e != 0) {
                        if (t->n.b[3] == 0) {
                            fl_c85 = node + t->n.b[e - 1];
                            if (fl_c85 != node) {
                                func_800F9C98(s, fl_c85, depth - 1);
                            }
                        } else if (e == 1) {
                            if (t->n.h != 0) {
                                func_800F9C98(s, node + t->n.h, depth - 1);
                            }
                        } else {
                            a = ((s16 *)&s->adj[(((u8)t->n.b[3] - 1) << 8) | (u8)t->n.b[2]])[e - 2];
                            if (a != 0) {
                                func_800F9C98(s, node + a, depth - 1);
                            }
                        }
                    }
                }
                s->out->f1C |= 1 << ty;
                if (s->out->f18 < ty) {
                    s->out->f18 = ty;
                }
            }
        }
    }
    if (depth != 0) {
        s32 fl_b;
        hit[0] = s->from->x - nm->x * d1;
        hit[1] = s->from->y - nm->y * d1;
        hit[2] = s->from->z - nm->z * d1;
        fl_b = t->f3;
        g2 = &s->grps[t->f4 & 0x7FFF];
        if (fl_b & 0x80) {
            u0 = (v0->y + g2->oy) - hit[1];
            u1 = (v1->y + g2->oy) - hit[1];
            u2 = (v2->y + g2->oy) - hit[1];
        } else {
            u0 = (v0->x + g2->ox) - hit[0];
            u1 = (v1->x + g2->ox) - hit[0];
            u2 = (v2->x + g2->ox) - hit[0];
        }
        if (fl_b & 0x40) {
            w0 = (v0->y + g2->oy) - hit[1];
            w1 = (v1->y + g2->oy) - hit[1];
            w2 = (v2->y + g2->oy) - hit[1];
        } else {
            w0 = (v0->z + g2->oz) - hit[2];
            w1 = (v1->z + g2->oz) - hit[2];
            w2 = (v2->z + g2->oz) - hit[2];
        }
        if (fl_b & 0x20) {
            if (((u1 - u0) * w0) < (u0 * (w1 - w0))) {
                e = 1;
            } else if (((u2 - u1) * w1) < (u1 * (w2 - w1))) {
                e = 2;
            } else if (((u0 - u2) * w2) < (u2 * (w0 - w2))) {
                e = 3;
            } else {
                e = 0;
            }
        } else {
            if ((u0 * (w1 - w0)) < ((u1 - u0) * w0)) {
                e = 1;
            } else if ((u1 * (w2 - w1)) < ((u2 - u1) * w1)) {
                e = 2;
            } else if ((u2 * (w0 - w2)) >= ((u0 - u2) * w2)) {
                e = 0;
            } else {
                e = 3;
            }
        }
        if (e != 0) {
            if (t->n.b[3] == 0) {
                a = t->n.b[e - 1];
            } else if (e == 1) {
                a = t->n.h;
            } else {
                a = ((s16 *)&s->adj[(((u8)t->n.b[3] - 1) << 8) | (u8)t->n.b[2]])[e - 2];
                if (a != 0) {
                    func_800F9C98(s, node + a, depth - 1);
                }
                return;
            }
        } else if (t->n.b[3] == 0) {
            if (t->n.b[0] != 0) {
                func_800F9C98(s, node + t->n.b[0], depth - 1);
            }
            if (t->n.b[1] != 0) {
                func_800F9C98(s, node + t->n.b[1], depth - 1);
            }
            a = t->n.b[2];
        } else {
            j = (((u8)t->n.b[3] - 1) << 8) | (u8)t->n.b[2];
            if (t->n.h != 0) {
                func_800F9C98(s, node + t->n.h, depth - 1);
            }
            if (s->adj[j].a != 0) {
                func_800F9C98(s, node + s->adj[j].a, depth - 1);
            }
            a = s->adj[j].b;
        }
        if (a != 0) {
            func_800F9C98(s, node + a, depth - 1);
        }
    }
}
