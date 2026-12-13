typedef struct { u16 f0; u8 f2; u8 f3; u16 f4; u16 f6; u8 pad8[4]; } CT;
typedef struct { s16 x; s16 y; s16 z; } V6;
typedef struct { u32 base; s32 ox; s32 oy; s32 oz; } CG;
typedef struct { Vec3f p; u8 padC[0x18 - 0xC]; s32 f18; u32 f1C; s32 f20; u8 pad24[0x34 - 0x24]; s32 f34; } CR;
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
} CS;
extern CG *P32 D_80163B1C;
extern s32 D_80091FD0;
void func_800576FC(f32 *, Vec3f *, Vec3f *);
static inline float inline_fn(f32 arg0, f32 arg1)
{
  return arg0 - arg1;
}

s32 func_800FBACC(CS * P32 s, u16 * P32 n) {
    f32 hit[3];
    f32 *h;
    Vec3f pin;
    Vec3f push;
    CT *t;
    CG *g2;
    Vec3f *nm;
    V6 *v0;
    V6 *v1;
    V6 *v2;
    u32 base;
    u32 hi;
    u32 b;
    s32 ty;
    s32 fl;
    s32 ret;
    s32 count;
    s32 leaf;
    s32 k;
    s32 vis;
    s32 in;
    f32 x0, y0, z0, d1, d2, r;
    f32 u0, u1, u2, w0, w1, w2;

    ret = 0;
    if (n[0] > 0xFDFF) {
        count = n[0] - 0xFE00;
        if (count == 0) {
            return ret;
        }
        leaf = 1;
        n = (u16 *)((u8 *)s->leaves + (n[2] << leaf));
    } else {
        count = 1;
        leaf = 0;
        n = (u16 *)((u8 *)s->nodes + (n[0] << count));
    }
    for (;;) {
        t = &s->tris[*n];
        k = t->f4;
        vis = k & 0x8000;
        if (leaf == 0 || vis == 0) {
            k &= 0x7FFF;
            base = s->grps[k].base;
            hi = base & 0x80000000;
            base |= 0x80000000;
            b = base;
            if (hi) {
                v0 = (V6 *)(base + (t->f0 & 0x1F) * 6);
            } else {
                v0 = (V6 *)(base + (t->f0 & 0x1F) * 16);
            }
            nm = &s->nrm[t->f6];
            x0 = v0->x + s->grps[k].ox;
            y0 = v0->y + s->grps[k].oy;
            z0 = v0->z + s->grps[k].oz;
            d1 = (s->from->x - x0) * nm->x + (s->from->y - y0) * nm->y + (s->from->z - z0) * nm->z;
            d2 = (s->to->x - x0) * nm->x + (s->to->y - y0) * nm->y + (s->to->z - z0) * nm->z;
            if ((D_80091FD0 & t->f2) && vis == 0) {
                if (s->cur != s->end) {
                    t->f4 |= 0x8000;
                    *s->cur = t;
                    s->cur++;
                }
                if (d1 < s->rad && d2 > 0.0f) {
                    if (hi) {
                        v1 = (V6 *)(b + ((t->f0 & 0x3E0) >> 5) * 6);
                        v2 = (V6 *)(b + ((t->f0 & 0x7C00) >> 10) * 6);
                    } else {
                        v1 = (V6 *)(base + ((t->f0 & 0x3E0) >> 1));
                        v2 = (V6 *)(base + ((t->f0 & 0x7C00) >> 6));
                    }
                    if (d1 - d2 != 0.0f) {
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
                        g2 = (CG *)((k * 16) + (u32)D_80163B1C);
                        fl = t->f3;
                        if (fl & 0x80) {
                            u0 = (v0->y + g2->oy) - hit[1];
                            u1 = (v1->y + g2->oy) - hit[1];
                            u2 = (v2->y + g2->oy) - hit[1];
                        } else {
                            u0 = (v0->x + g2->ox) - hit[0];
                            u1 = (v1->x + g2->ox) - hit[0];
                            u2 = (v2->x + g2->ox) - hit[0];
                        }
                        if (fl & 0x40) {
                            w0 = (v0->y + g2->oy) - h[1];
                            w1 = (v1->y + g2->oy) - h[1];
                            w2 = (v2->y + g2->oy) - h[1];
                        } else {
                            w0 = (v0->z + g2->oz) - h[2];
                            w1 = (v1->z + g2->oz) - h[2];
                            w2 = (v2->z + g2->oz) - h[2];
                        }
                        if (!(fl & 0x20)) {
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
                            switch (ty) {
                            case 2:
                            case 3:
                            case 13:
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
                            case 14:
                            case 15:
                            default:
                                pin.x = nm->x * (s->rad - d1);
                                pin.y = nm->y * (s->rad - d1);
                                pin.z = nm->z * (s->rad - d1);
                                func_800576FC(s->mtx, &pin, &push);
                                s->out->p.x += push.x;
                                s->out->p.y += push.y;
                                s->out->p.z += push.z;
                                break;
                            }
                            if (ty != 13 && ty != 2 && ty != 3) {
                                if (s->rad < d2) {
                                    r = (d1 - s->rad) / (d1 - d2);
                                    s->from->x = s->from->x - (s->from->x - s->to->x) * r;
                                    s->from->y = s->from->y - (s->from->y - s->to->y) * r;
                                    s->from->z = s->from->z - (s->from->z - s->to->z) * r;
                                } else {
                                    s->from->x = s->to->x;
                                    s->from->y = s->to->y;
                                    s->from->z = s->to->z;
                                }
                                s->out->f20 = *n;
                                ret = 1;
                                s->out->f34 = s->f3C;
                            }
                            s->out->f1C |= 1 << ty;
                            if (s->out->f18 < ty) {
                                s->out->f18 = ty;
                            }
                        }
                    }
                }
            }
        }
        if (--count == 0) {
            break;
        }
        n++;
    }
    if (leaf == 0) {
        if (d2 < s->rad) {
            ret |= func_800FBACC(s, n + 2);
            if (ret) {
                d1 = (((s->from->x - (v0->x + s->grps[k].ox)) * nm->x) + (inline_fn(s->from->y, v0->y + s->grps[k].oy) * nm->y)) + (inline_fn(s->from->z, v0->z + s->grps[k].oz) * nm->z);
            }
            if (-s->rad < d1) {
                ret |= func_800FBACC(s, n + 1);
            }
        } else {
            ret |= func_800FBACC(s, n + 1);
            if (ret) {
                d1 = ((inline_fn(s->from->x, v0->x + s->grps[k].ox) * nm->x) + (inline_fn(s->from->y, v0->y + s->grps[k].oy) * nm->y)) + (inline_fn(s->from->z, v0->z + s->grps[k].oz) * nm->z);
            }
            if (d1 < s->rad) {
                ret |= func_800FBACC(s, n + 2);
            }
        }
    }
    return ret;
}
